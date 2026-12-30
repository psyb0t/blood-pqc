---
title: Get started
description: Install blood-pqc from a GitHub tag, grant its native OpenSSL binding, and run a Blood consumer example.
---

Install [Blood 0.0.28](https://github.com/anomalyco/blood/releases/tag/v0.0.28), Clang 16 or newer, and [OpenSSL 3.5 or later](https://www.openssl-library.org/source/) with development headers and `libcrypto`. The maintained verification target is Linux x86-64. Use a native build. For Git dependencies on Linux, Blood accepts OpenSSL headers under system include directories such as `/usr/include` or `/usr/local/include`. Install the development package or build OpenSSL with a system prefix.

## Add a tagged dependency

Install the [v0.1.1 release](https://github.com/psyb0t/blood-pqc/releases/tag/v0.1.1) from a new application directory. In an existing project, run only the dependency command from the directory containing its manifest.

```sh
blood new demo
cd demo
blood pkg add github:psyb0t/blood-pqc@v0.1.1 --path blood_pqc --allow-ffi
```

The `--path blood_pqc` option selects the library directory and its manifest name. Keep the resolved `package.lock` with the consumer's manifest. Review the dependency and the linked OpenSSL library before applying the foreign function interface (FFI) grant.

## Run the example

Replace the generated `main.blood` with [the consumer example](https://github.com/psyb0t/blood-pqc/blob/main/examples/kem.blood). The example returns exit status zero after encapsulating a shared secret, recovering it with the private key, and comparing the bytes.

<!-- EXAMPLE: kem.blood -->

```sh
blood check
blood build demo.main -o ./pqc-demo
./pqc-demo
```

The example provides `blood_pqc.OpenSsl` at the application boundary. Helpers deeper in your code declare `needs { blood_pqc.OpenSsl }` and receive the service through that boundary.

## Use a checkout in a workspace

List the library directory `blood_pqc/` and the consumer as members in `workspace.blood`. Add this dependency to the consumer's `deps` array:

```blood
Dep { name: "blood_pqc", allow_ffi: true }
```

The repository's `make build` creates a clean workspace using this arrangement, then compiles and runs the example. See [development](./development.md) for the full check suite.

## Resolve build errors

| Symptom | Check |
| --- | --- |
| OpenSSL headers are missing or the compiler says it requires OpenSSL 3.5 | Verify the Clang driver resolves development headers from your intended OpenSSL installation. Check that the headers resolve to a system include directory recognized by Blood. |
| Blood reports that an OpenSSL header is outside the package root | Install the headers in a system include directory. A symlink pointing to headers under a custom prefix still resolves outside the allowed directory. |
| Undefined EVP symbols or an older library loads at runtime | Check the linker's `libcrypto` search path and the runtime loader. Headers and linked library must come from the intended installation. `LIBRARY_PATH` can set the build-time library directory on Linux. |
| The compiler refuses FFI | Verify the dependency grant and that the consumer provides `blood_pqc.OpenSsl` at an authorized boundary. |
| A package fails after a Blood upgrade | Confirm the compiler version listed by that package release and rerun the native consumer example. |
