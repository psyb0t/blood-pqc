---
title: API reference
description: Exact ML-KEM and ML-DSA byte sizes, Blood signatures, failure variants, and buffer ownership.
---

The [Blood declarations](https://github.com/psyb0t/blood-pqc/blob/main/blood_pqc/src/pqc.blood) use the namespace `blood_pqc`. The application provides `blood_pqc.OpenSsl`. Calls that use it declare `needs { blood_pqc.OpenSsl }` and propagate `blood_pqc.Error` with `?`.

## ML-KEM

ML-KEM follows [FIPS 203](https://csrc.nist.gov/pubs/fips/203/final). All keys and ciphertexts use the raw standard encodings. `Kem.sizes()` returns a `KemSizes` with the public key, private key, and ciphertext lengths in bytes.

| Blood set | Public key | Expanded private key | Ciphertext |
| --- | ---: | ---: | ---: |
| `blood_pqc.Kem.Level512` | 800 | 1632 | 768 |
| `blood_pqc.Kem.Level768` | 1184 | 2400 | 1088 |
| `blood_pqc.Kem.Level1024` | 1568 | 3168 | 1568 |

| Method | Inputs and outputs |
| --- | --- |
| `set.keypair(mut public_key, mut private_key)` | Fills both buffers using OpenSSL's random generator. |
| `set.keypair_from_seed(seed, mut public_key, mut private_key)` | Re-creates both keys from the secret 64-byte `d || z` seed. Use `blood_pqc.KEM_SEED_BYTES`. |
| `set.encapsulate(public_key, mut ciphertext, mut secret)` | Fills the ciphertext and a fresh shared secret using OpenSSL's random generator. |
| `set.decapsulate(private_key, ciphertext, mut secret)` | Fills a shared secret from the private key and ciphertext. |

The secret buffer is always `blood_pqc.SHARED_SECRET_BYTES` (32 bytes). A correctly sized ciphertext that fails the cryptographic check yields the alternate secret prescribed by FIPS 203. Invalid ciphertext length fails before decapsulation. Authenticate the exchange at the protocol layer.

## ML-DSA

ML-DSA follows pure ML-DSA in [FIPS 204](https://csrc.nist.gov/pubs/fips/204/final). `Dsa.sizes()` returns a `DsaSizes` with the public key, private key, and signature lengths in bytes.

| Blood set | Public key | Expanded private key | Signature |
| --- | ---: | ---: | ---: |
| `blood_pqc.Dsa.Level44` | 1312 | 2560 | 2420 |
| `blood_pqc.Dsa.Level65` | 1952 | 4032 | 3309 |
| `blood_pqc.Dsa.Level87` | 2592 | 4896 | 4627 |

| Method | Inputs and outputs |
| --- | --- |
| `set.keypair(mut public_key, mut private_key)` | Fills both buffers using OpenSSL's random generator. |
| `set.keypair_from_seed(seed, mut public_key, mut private_key)` | Re-creates both keys from the secret 32-byte seed. Use `blood_pqc.DSA_SEED_BYTES`. |
| `set.sign(private_key, message, context, mode, mut signature)` | Signs the raw message and binary application context. `blood_pqc.Signing.Hedged` uses random signing input and `blood_pqc.Signing.Deterministic` reproduces the signature for identical inputs. |
| `set.verify(public_key, message, context, signature)` | Returns `true` for a valid signature and `false` for a rejected signature, including the wrong signature length. |

An empty message and an empty context are valid. The binary context can contain up to `blood_pqc.MAX_CONTEXT_BYTES` (255 bytes). Use the same context at both ends. This API uses raw bytes and pure ML-DSA. HashML-DSA, external message representatives, certificate formats, and TLS belong outside this interface.

## Errors and ownership

| Result | Meaning |
| --- | --- |
| `blood_pqc.Error.InvalidLength` | A fixed-size key, output, ciphertext, or seed buffer has the wrong length, or the context exceeds its limit. |
| `blood_pqc.Error.InvalidKey` | The provider failed to import the supplied key material. |
| `blood_pqc.Error.Backend` | OpenSSL could not set up or complete the operation. |
| `false` from `verify` | The supplied signature failed verification. |

Check the return or failure before consuming any output. Callers own the buffers and their lifetimes. Keep private keys, seed bytes, and shared secrets in dedicated buffers, avoid copies, and wipe them when finished. Use [the consumer example](./getting-started.md#run-the-example) for the cleanup pattern.

The `OpenSsl` service contains the low-level native operations that implement these methods. Provide it at a trusted boundary and call the typed `Kem` and `Dsa` APIs from application code.
