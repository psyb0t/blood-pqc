# blood-pqc

[![CI](https://github.com/psyb0t/blood-pqc/actions/workflows/pipeline.yml/badge.svg?branch=main)](https://github.com/psyb0t/blood-pqc/actions/workflows/pipeline.yml)
[![Version](https://raw.githubusercontent.com/psyb0t/blood-pqc/badges/version.svg)](https://github.com/psyb0t/blood-pqc/releases)
[![License](https://raw.githubusercontent.com/psyb0t/blood-pqc/badges/license.svg)](LICENSE)

Post-quantum key encapsulation and signatures for Blood using OpenSSL. Agree on a shared secret with ML-KEM or sign and verify a message with ML-DSA. Both algorithms support all three NIST parameter sets and use raw standard encodings.

[Documentation](https://psyb0t.github.io/blood-pqc/) · [Agent index](https://psyb0t.github.io/blood-pqc/llms.txt) · [Full agent docs](https://psyb0t.github.io/blood-pqc/llms-full.txt) · [Buy me a coffee](https://buymeacoffee.com/psyb0t)

## Contents

- [Install](#install)
- [Choose an API](#choose-an-api)
- [Verify a checkout](#verify-a-checkout)
- [Security and license](#security-and-license)

## Install

Use [Blood 0.0.28](https://github.com/anomalyco/blood/releases/tag/v0.0.28), Clang, and OpenSSL 3.5 or later with headers and `libcrypto`. From your Blood application directory:

```sh
blood pkg add github:psyb0t/blood-pqc@RELEASE_TAG --allow-ffi
```

Replace `RELEASE_TAG` with a [published GitHub tag](https://github.com/psyb0t/blood-pqc/releases), including its leading `v`. The manifest name is `blood_pqc`, the namespace is `pqc`, and the service to provide is `pqc.OpenSsl`. The package needs FFI approval to call OpenSSL in the host process. The [quick start](https://psyb0t.github.io/blood-pqc/getting-started/) shows the complete setup and a local workspace alternative.

## Choose an API

| Use case | Blood API | Parameter sets |
| --- | --- | --- |
| Agree on a shared secret | `pqc.Kem` | 512, 768, 1024 |
| Sign and verify a message | `pqc.Dsa` | 44, 65, 87 |

Each set's `sizes()` method returns its exact buffer lengths. For an application, start with the [consumer example](examples/kem.blood) and the [API reference](https://psyb0t.github.io/blood-pqc/api/). Agents can read [the skill](.agents/skills/blood-pqc/SKILL.md) before integrating the library.

## Verify a checkout

Docker and Make run the same targets as CI:

```sh
make build lint test sec
make docs-build
```

`make build` compiles and runs the example as a separate consumer package. `make test` exercises both native build modes against NIST vectors and independent reference outputs. See [development](https://psyb0t.github.io/blood-pqc/development/) for the Make targets and release flow.

## Security and license

Read [security and interoperability](https://psyb0t.github.io/blood-pqc/security/) for the OpenSSL trust boundary, test coverage, and secret handling requirements. Use [the repository security policy](SECURITY.md) to report a vulnerability privately. The source is available under the [MIT license](LICENSE).
