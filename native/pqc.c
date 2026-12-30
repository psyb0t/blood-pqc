#include <stddef.h>
#include <stdint.h>

#include <openssl/core_names.h>
#include <openssl/crypto.h>
#include <openssl/evp.h>
#include <openssl/opensslv.h>
#include <openssl/params.h>

#if OPENSSL_VERSION_MAJOR < 3 ||                                               \
    (OPENSSL_VERSION_MAJOR == 3 && OPENSSL_VERSION_MINOR < 5)
#error "blood_pqc requires OpenSSL 3.5 or later"
#endif

enum status {
  OK = 0,
  INVALID_LENGTH = 1,
  INVALID_KEY = 2,
  BACKEND_ERROR = 3,
  INVALID_SIGNATURE = 4,
};

enum {
  SHARED_SECRET_BYTES = 32,
  MAX_CONTEXT_BYTES = 255,
  EVP_OK = 1,
};

struct algorithm {
  const char *name;
  size_t public_bytes;
  size_t private_bytes;
  size_t output_bytes;
  size_t seed_bytes;
  const char *seed_parameter;
};

enum algorithm_id {
  ML_KEM_512 = 512,
  ML_KEM_768 = 768,
  ML_KEM_1024 = 1024,
  ML_DSA_44 = 44,
  ML_DSA_65 = 65,
  ML_DSA_87 = 87,
};

static const struct algorithm kem512 = {
    "ML-KEM-512", 800, 1632, 768, 64, OSSL_PKEY_PARAM_ML_KEM_SEED};
static const struct algorithm kem768 = {
    "ML-KEM-768", 1184, 2400, 1088, 64, OSSL_PKEY_PARAM_ML_KEM_SEED};
static const struct algorithm kem1024 = {
    "ML-KEM-1024", 1568, 3168, 1568, 64, OSSL_PKEY_PARAM_ML_KEM_SEED};
static const struct algorithm dsa44 = {
    "ML-DSA-44", 1312, 2560, 2420, 32, OSSL_PKEY_PARAM_ML_DSA_SEED};
static const struct algorithm dsa65 = {
    "ML-DSA-65", 1952, 4032, 3309, 32, OSSL_PKEY_PARAM_ML_DSA_SEED};
static const struct algorithm dsa87 = {
    "ML-DSA-87", 2592, 4896, 4627, 32, OSSL_PKEY_PARAM_ML_DSA_SEED};

static const struct algorithm *kem_algorithm(uint32_t set) {
  switch (set) {
  case ML_KEM_512:
    return &kem512;
  case ML_KEM_768:
    return &kem768;
  case ML_KEM_1024:
    return &kem1024;
  default:
    return NULL;
  }
}

static const struct algorithm *dsa_algorithm(uint32_t set) {
  switch (set) {
  case ML_DSA_44:
    return &dsa44;
  case ML_DSA_65:
    return &dsa65;
  case ML_DSA_87:
    return &dsa87;
  default:
    return NULL;
  }
}

static int import_key(const struct algorithm *algorithm, const char *parameter,
                      int selection, const uint8_t *bytes, size_t length,
                      EVP_PKEY **key) {
  /* EVP_PKEY_fromdata reads the input buffer without taking ownership. */
  OSSL_PARAM params[] = {
      OSSL_PARAM_construct_octet_string(parameter, (void *)bytes, length),
      OSSL_PARAM_construct_end(),
  };
  EVP_PKEY_CTX *context =
      EVP_PKEY_CTX_new_from_name(NULL, algorithm->name, NULL);
  int status = BACKEND_ERROR;
  if (context != NULL && EVP_PKEY_fromdata_init(context) == EVP_OK) {
    status = EVP_PKEY_fromdata(context, key, selection, params) == EVP_OK
                 ? OK
                 : INVALID_KEY;
  }
  EVP_PKEY_CTX_free(context);
  return status;
}

static int generate_key(const struct algorithm *algorithm, EVP_PKEY **key) {
  EVP_PKEY_CTX *context =
      EVP_PKEY_CTX_new_from_name(NULL, algorithm->name, NULL);
  int status = BACKEND_ERROR;
  if (context != NULL && EVP_PKEY_keygen_init(context) == EVP_OK &&
      EVP_PKEY_generate(context, key) == EVP_OK) {
    status = OK;
  }
  EVP_PKEY_CTX_free(context);
  return status;
}

int32_t blood_pqc_keypair(uint32_t set, const uint8_t *seed, size_t seed_len,
                          uint8_t *public_key, size_t public_len,
                          uint8_t *private_key, size_t private_len) {
  const struct algorithm *algorithm = kem_algorithm(set);
  if (algorithm == NULL) {
    algorithm = dsa_algorithm(set);
  }
  if (algorithm == NULL || public_len != algorithm->public_bytes ||
      private_len != algorithm->private_bytes ||
      (seed_len != 0 && seed_len != algorithm->seed_bytes)) {
    return INVALID_LENGTH;
  }

  EVP_PKEY *key = NULL;
  int status = seed_len == 0
                   ? generate_key(algorithm, &key)
                   : import_key(algorithm, algorithm->seed_parameter,
                                EVP_PKEY_KEYPAIR, seed, seed_len, &key);
  size_t actual_public = public_len;
  size_t actual_private = private_len;
  if (status == OK &&
      (EVP_PKEY_get_octet_string_param(key, OSSL_PKEY_PARAM_PUB_KEY, public_key,
                                       public_len, &actual_public) != EVP_OK ||
       EVP_PKEY_get_octet_string_param(key, OSSL_PKEY_PARAM_PRIV_KEY,
                                       private_key, private_len,
                                       &actual_private) != EVP_OK ||
       actual_public != public_len || actual_private != private_len)) {
    status = BACKEND_ERROR;
  }
  EVP_PKEY_free(key);
  if (status != OK) {
    OPENSSL_cleanse(private_key, private_len);
  }
  return status;
}

int32_t blood_pqc_encapsulate(uint32_t set, const uint8_t *public_key,
                              size_t public_len, uint8_t *ciphertext,
                              size_t ciphertext_len, uint8_t *secret,
                              size_t secret_len) {
  const struct algorithm *algorithm = kem_algorithm(set);
  if (algorithm == NULL || public_len != algorithm->public_bytes ||
      ciphertext_len != algorithm->output_bytes ||
      secret_len != SHARED_SECRET_BYTES) {
    return INVALID_LENGTH;
  }

  EVP_PKEY *key = NULL;
  int status = import_key(algorithm, OSSL_PKEY_PARAM_PUB_KEY,
                          EVP_PKEY_PUBLIC_KEY, public_key, public_len, &key);
  if (status == OK) {
    EVP_PKEY_CTX *context = EVP_PKEY_CTX_new_from_pkey(NULL, key, NULL);
    size_t actual_ciphertext = ciphertext_len;
    size_t actual_secret = secret_len;
    if (context == NULL || EVP_PKEY_encapsulate_init(context, NULL) != EVP_OK ||
        EVP_PKEY_encapsulate(context, ciphertext, &actual_ciphertext, secret,
                             &actual_secret) != EVP_OK ||
        actual_ciphertext != ciphertext_len || actual_secret != secret_len) {
      status = BACKEND_ERROR;
    }
    EVP_PKEY_CTX_free(context);
  }
  EVP_PKEY_free(key);
  if (status != OK) {
    OPENSSL_cleanse(secret, secret_len);
  }
  return status;
}

int32_t blood_pqc_decapsulate(uint32_t set, const uint8_t *private_key,
                              size_t private_len, const uint8_t *ciphertext,
                              size_t ciphertext_len, uint8_t *secret,
                              size_t secret_len) {
  const struct algorithm *algorithm = kem_algorithm(set);
  if (algorithm == NULL || private_len != algorithm->private_bytes ||
      ciphertext_len != algorithm->output_bytes ||
      secret_len != SHARED_SECRET_BYTES) {
    return INVALID_LENGTH;
  }

  EVP_PKEY *key = NULL;
  int status = import_key(algorithm, OSSL_PKEY_PARAM_PRIV_KEY, EVP_PKEY_KEYPAIR,
                          private_key, private_len, &key);
  if (status == OK) {
    EVP_PKEY_CTX *context = EVP_PKEY_CTX_new_from_pkey(NULL, key, NULL);
    size_t actual_secret = secret_len;
    if (context == NULL || EVP_PKEY_decapsulate_init(context, NULL) != EVP_OK ||
        EVP_PKEY_decapsulate(context, secret, &actual_secret, ciphertext,
                             ciphertext_len) != EVP_OK ||
        actual_secret != secret_len) {
      status = BACKEND_ERROR;
    }
    EVP_PKEY_CTX_free(context);
  }
  EVP_PKEY_free(key);
  if (status != OK) {
    OPENSSL_cleanse(secret, secret_len);
  }
  return status;
}

int32_t blood_pqc_sign(uint32_t set, const uint8_t *private_key,
                       size_t private_len, const uint8_t *message,
                       size_t message_len, const uint8_t *context_string,
                       size_t context_len, uint8_t deterministic,
                       uint8_t *signature, size_t signature_len) {
  const struct algorithm *algorithm = dsa_algorithm(set);
  if (algorithm == NULL || private_len != algorithm->private_bytes ||
      signature_len != algorithm->output_bytes ||
      context_len > MAX_CONTEXT_BYTES) {
    return INVALID_LENGTH;
  }

  EVP_PKEY *key = NULL;
  int status = import_key(algorithm, OSSL_PKEY_PARAM_PRIV_KEY, EVP_PKEY_KEYPAIR,
                          private_key, private_len, &key);
  if (status == OK) {
    int use_deterministic = deterministic != 0;
    OSSL_PARAM params[] = {
        OSSL_PARAM_construct_octet_string(OSSL_SIGNATURE_PARAM_CONTEXT_STRING,
                                          (void *)context_string, context_len),
        OSSL_PARAM_construct_int(OSSL_SIGNATURE_PARAM_DETERMINISTIC,
                                 &use_deterministic),
        OSSL_PARAM_construct_end(),
    };
    EVP_MD_CTX *context = EVP_MD_CTX_new();
    size_t actual_signature = signature_len;
    if (context == NULL ||
        EVP_DigestSignInit_ex(context, NULL, NULL, NULL, NULL, key, params) !=
            EVP_OK ||
        EVP_DigestSign(context, signature, &actual_signature, message,
                       message_len) != EVP_OK ||
        actual_signature != signature_len) {
      status = BACKEND_ERROR;
    }
    EVP_MD_CTX_free(context);
  }
  EVP_PKEY_free(key);
  return status;
}

int32_t blood_pqc_verify(uint32_t set, const uint8_t *public_key,
                         size_t public_len, const uint8_t *message,
                         size_t message_len, const uint8_t *context_string,
                         size_t context_len, const uint8_t *signature,
                         size_t signature_len) {
  const struct algorithm *algorithm = dsa_algorithm(set);
  if (algorithm == NULL || public_len != algorithm->public_bytes ||
      context_len > MAX_CONTEXT_BYTES) {
    return INVALID_LENGTH;
  }
  if (signature_len != algorithm->output_bytes) {
    return INVALID_SIGNATURE;
  }

  EVP_PKEY *key = NULL;
  int status = import_key(algorithm, OSSL_PKEY_PARAM_PUB_KEY,
                          EVP_PKEY_PUBLIC_KEY, public_key, public_len, &key);
  if (status == OK) {
    OSSL_PARAM params[] = {
        OSSL_PARAM_construct_octet_string(OSSL_SIGNATURE_PARAM_CONTEXT_STRING,
                                          (void *)context_string, context_len),
        OSSL_PARAM_construct_end(),
    };
    EVP_MD_CTX *context = EVP_MD_CTX_new();
    status = BACKEND_ERROR;
    if (context != NULL &&
        EVP_DigestVerifyInit_ex(context, NULL, NULL, NULL, NULL, key, params) ==
            EVP_OK) {
      int result = EVP_DigestVerify(context, signature, signature_len, message,
                                    message_len);
      if (result >= 0) {
        status = result == EVP_OK ? OK : INVALID_SIGNATURE;
      }
    }
    EVP_MD_CTX_free(context);
  }
  EVP_PKEY_free(key);
  return status;
}
