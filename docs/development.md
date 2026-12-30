---
title: Development
description: Containerized Make targets, CI release gates, documentation builds, and agent text exports for blood-pqc.
---

Use Docker and Make from the source directory. The [development image](https://github.com/psyb0t/blood-pqc/blob/main/Dockerfile.dev) pins Blood and OpenSSL, verifies their download checksums, and installs the documentation dependencies from a frozen pnpm lockfile. Make runs the tools as the host user without mounting the Docker socket inside the development container.

```sh
make build lint test sec
make docs-build
```

| Target | Result |
| --- | --- |
| `make build` | Builds the example from a separate consumer package and runs it. |
| `make lint` | Checks Blood, compiles the C shim in diagnostic mode, verifies formatting and shell scripts, and checks Actions YAML. |
| `make test` | Runs the native suite with both compiler modes. |
| `make test-dev`, `make test-release` | Run one native compiler mode. |
| `make sec` | Scans source for leaked credentials, writes Gitleaks SARIF, analyzes the C shim, and runs a dependency audit. |
| `make docs-build` | Generates the site and plain-text agent docs under `website/build`. Broken internal links fail the build. |
| `make docs-serve` | Serves the built site on local port 8000 under `/blood-pqc/`. |
| `make help` | Lists all targets, including the documentation lockfile operations. |

## Documentation

Keep API descriptions with the authored pages. The [Blood implementation](https://github.com/psyb0t/blood-pqc/blob/main/blood_pqc/src/pqc.blood) defines the public interface. Update the [example](https://github.com/psyb0t/blood-pqc/blob/main/examples/kem.blood) when behavior changes. The docs builder includes that example in the browser page and full text export. It generates `llms.txt` as a short index and `llms-full.txt` as the complete documentation from the same pages.

## Releases

`blood_pqc/package.blood` holds the package version. `make version` prints it and `make version V=X.Y.Z` changes it. Before 1.0, compatible fixes increment the patch number and incompatible changes increment the minor number. Record compatibility changes in the [changelog](https://github.com/psyb0t/blood-pqc/blob/main/CHANGELOG.md).

The [pipeline](https://github.com/psyb0t/blood-pqc/blob/main/.github/workflows/pipeline.yml) runs the Make checks on branch pushes, pull requests, scheduled runs, and manual runs. A release tag checks its version and waits for a successful push pipeline for the same commit on the default branch. The tag then creates the GitHub release and publishes the ClawHub skill. The tag does not rebuild or retest. The [documentation workflow](https://github.com/psyb0t/blood-pqc/blob/main/.github/workflows/docs.yml) builds on pull requests and publishes GitHub Pages from the default branch.

## Site dependency audit

The Docusaurus 3.10.2 dependency graph includes `html-minifier-terser` 8.0.0. [GHSA-8hjf-fpv2-qp3w](https://github.com/advisories/GHSA-8hjf-fpv2-qp3w) and [GHSA-fqqw-8w82-9whr](https://github.com/advisories/GHSA-fqqw-8w82-9whr) have no patched release in that graph. The Docusaurus build selects `swcHtmlMinimizer`, and the site builds from versioned documentation. The audit exceptions apply to those two advisories. Remove them when Docusaurus can drop or replace the affected dependency.
