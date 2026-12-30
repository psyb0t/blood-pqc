# Security policy

Report suspected vulnerabilities through [GitHub private vulnerability reporting](https://github.com/psyb0t/blood-pqc/security/advisories/new). Include the Blood and OpenSSL versions, operating system, affected operation, and steps to reproduce using disposable test keys. Keep real keys, seeds, and shared secrets out of reports.

The latest release is the supported line. The Blood binding delegates cryptographic operations and randomness to the linked OpenSSL library. Keep OpenSSL on a supported security patch release and rebuild applications that link it statically.

This project has interoperability tests. The binding itself has no independent audit or FIPS module validation. See the [security and interoperability guide](https://psyb0t.github.io/blood-pqc/security/) for the native trust boundary and key handling.
