---
title: blood-pqc
description: Blood bindings for FIPS 203 ML-KEM key encapsulation and FIPS 204 ML-DSA signatures through OpenSSL.
slug: /
---

Use blood-pqc to agree on a shared secret or sign a message in a native Blood program. The Blood API exchanges raw byte buffers with OpenSSL's EVP interface.

| Task | Guide |
| --- | --- |
| Install the package and run a complete key exchange | [Get started](./getting-started.md) |
| Look up a function, error, or exact buffer size | [API reference](./api.md) |
| Check what the library trusts and how parity was measured | [Security and interoperability](./security.md) |
| Build, lint, test, or work on a release | [Development](./development.md) |

Use ML-KEM to send a shared secret to the holder of a private key. Use ML-DSA to sign and verify a message with an application context. The package delegates the underlying cryptography to OpenSSL 3.5 or later. Each primitive is available in all three NIST parameter sets.

Coding agents can start with the [plain-text guide index](https://psyb0t.github.io/blood-pqc/llms.txt) or read the [complete text documentation](https://psyb0t.github.io/blood-pqc/llms-full.txt). The [ClawHub skill source](https://github.com/psyb0t/blood-pqc/tree/main/.agents/skills/blood-pqc) describes when to use the package and what to verify.
