---
title: Security and interoperability
description: OpenSSL trust boundary, secret buffer handling, standards, and the project's native conformance tests.
---

blood-pqc maps Blood buffers and errors to OpenSSL's implementation of FIPS 203 and FIPS 204. The linked provider performs key generation, signing, verification, encapsulation, decapsulation, and random generation. FFI runs inside the host process. Only approve the binding and provider you intend to run.

## Key handling

- Keep private keys, private seeds, and shared secrets out of logs, error messages, and test fixtures. Use disposable synthetic keys in examples.
- Choose fresh random key generation for new keys. Use seeded key generation to restore a key from a secret seed or to reproduce a known-answer test.
- Prefer hedged signing for normal use. Use an application-specific context where your protocol defines one.
- Use protocol-defined peer authentication and key derivation with ML-KEM. A raw shared secret is an input to a protocol, and implicit rejection does not supply a validity bit.
- Track OpenSSL security updates and rebuild applications linked to a static copy.

The Blood binding has no independent audit or FIPS module validation. The tests below check byte-level behavior and interoperability. FIPS module validation applies to the actual cryptographic module and configuration.

## Evidence

`make test` runs the same native suite in dev and optimized release mode. The cases cover all six parameter sets:

- NIST seeded key generation and decapsulation vectors, and valid and invalid NIST signature verification vectors.
- Go-generated ML-KEM ciphertexts and Go deterministic ML-DSA signatures, matched by SHA-256 digest of the complete signature.
- Verification of signatures made by OpenSSL through Python's cryptography binding.
- Random key generation, encapsulation, hedged signing, invalid lengths, modified ciphertexts, invalid encapsulation keys, and mismatched messages and contexts.

The [fixture source](https://github.com/psyb0t/blood-pqc/blob/main/blood_pqc/src/parity_tests.blood) identifies each selected ACVP test case by its ID. NIST inputs came from [ACVP Server at revision c719d09](https://github.com/usnistgov/ACVP-Server/tree/c719d09ba78c58c8a2083f0967c23fafb2e088bc/gen-val/json-files), using FIPS203 key generation, FIPS203-tr1 decapsulation, and FIPS204 key generation and external pure signature verification. The OpenSSL and Go inputs were drawn from the [MQL5 PostQuantumCrypto example](https://www.mql5.com/en/code/80561). The deterministic signatures were independently regenerated using Go 1.27.2.

## Report a security issue

Use [private vulnerability reporting](https://github.com/psyb0t/blood-pqc/security/advisories/new). Include versions and a small reproduction that uses disposable keys. The [repository security policy](https://github.com/psyb0t/blood-pqc/blob/main/SECURITY.md) explains the supported release line.
