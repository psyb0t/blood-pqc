# Changelog

## [0.1.1] - 2026-12-30

- Isolate the Blood package in `blood_pqc/` so Git installs can select a tree without repository-level symlinks. Use `--path blood_pqc` and the matching `blood_pqc` namespace. Use v0.1.1 for Git installs.
- Document the system OpenSSL header locations accepted by Blood for Git dependencies.

## [0.1.0] - 2026-12-30

- Add Blood bindings for all ML-KEM and ML-DSA parameter sets in OpenSSL.
- Add native parity tests, a consumer example, Docusaurus documentation, and a ClawHub skill.

[0.1.1]: https://github.com/psyb0t/blood-pqc/releases/tag/v0.1.1
[0.1.0]: https://github.com/psyb0t/blood-pqc/tree/v0.1.0
