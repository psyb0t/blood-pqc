# blood-pqc

A Blood library with an OpenSSL C shim. Start with [the API reference](docs/api.md) and [the verification results](docs/security.md). The manifest at `blood_pqc/package.blood` is the source of the package version.

Run `make help` for operations. Before changing the API or C shim, run `make build lint test sec`. `make build` checks the consumer boundary by compiling and executing the example through a separate Blood package. For docs edits, run `make docs-build`; it generates both agent indexes from the same source pages.

Preserve the raw FIPS key encodings, exact buffer sizes, and the distinction between ML-KEM implicit rejection and ML-DSA verification. Add a known-answer or peer interoperability test when changing what crosses the FFI boundary. Keep secret data and build dependencies out of the source tree.
