SHELL := /bin/bash
.DEFAULT_GOAL := help

DEV_IMAGE := blood-pqc-dev
TOOLS_IMAGE := blood-pqc-tools
UID := $(shell id -u)
GID := $(shell id -g)
DEV_ARGS := --rm --init --user $(UID):$(GID) --cap-drop ALL \
	--security-opt no-new-privileges -e HOME=/tmp -v "$(CURDIR):/work" -w /work
DEV_RUN := docker run $(DEV_ARGS) $(DEV_IMAGE)
TOOLS_RUN := docker run $(DEV_ARGS) $(TOOLS_IMAGE)
export V RELEASE_TAG PKG

.PHONY: help dev-tools dev-image shell dep format lint test test-dev test-release build docs-build docs-serve sec audit version check-release-tag pkg-lock pkg-add pkg-update pkg-upgrade pkg-remove clean

help: ## List supported operations
	@awk 'BEGIN {FS = ":.*## "}; /^[a-zA-Z0-9_.-]+:.*## / {printf "%-22s %s\n", $$1, $$2}' $(MAKEFILE_LIST)

dev-tools: ## Build the tools needed to update the docs dependency lockfile
	docker build --target tools --file Dockerfile.dev --tag $(TOOLS_IMAGE) .

dev-image: ## Build the pinned development toolchain
	docker build --file Dockerfile.dev --tag $(DEV_IMAGE) .

shell: dev-image ## Open the development shell
	docker run -it $(DEV_ARGS) $(DEV_IMAGE) bash

dep: dev-image ## Install the pinned toolchain and frozen site dependencies

format: dev-image ## Format the C shim and shell scripts
	$(DEV_RUN) bash -ec 'clang-format -i blood_pqc/native/pqc.c; shfmt -w scripts/*.sh'

lint: dev-image ## Check Blood, C, shell scripts, and GitHub Actions
	$(DEV_RUN) bash -ec 'cmp LICENSE blood_pqc/LICENSE; blood check; blood lint; clang-format --dry-run --Werror blood_pqc/native/pqc.c; "$$BLOOD_CC" -std=c11 -Wall -Wextra -Wpedantic -Werror -fsyntax-only blood_pqc/native/pqc.c; shellcheck scripts/*.sh; shfmt -d scripts/*.sh; actionlint .github/workflows/*.yml'

test: dev-image ## Run the native dev and release suites
	$(DEV_RUN) bash -ec 'blood test --engine native; blood test --release --engine native'

test-dev: dev-image ## Run the native dev suite
	$(DEV_RUN) blood test --engine native

test-release: dev-image ## Run the native release suite
	$(DEV_RUN) blood test --release --engine native

build: dev-image ## Build and run the external-consumer example
	$(DEV_RUN) python3 scripts/consumer.py

docs-build: dev-image ## Build the docs and both agent text indexes into website/build
	$(DEV_RUN) python3 scripts/build-docs.py

docs-serve: docs-build ## Serve the built docs at http://127.0.0.1:8000/blood-pqc/
	docker run $(DEV_ARGS) -p 127.0.0.1:8000:8000 $(DEV_IMAGE) python3 scripts/serve-docs.py

sec: dev-image ## Scan for secrets, analyze the C shim, and audit site dependencies
	$(DEV_RUN) python3 scripts/security.py

audit: dev-image ## Audit the frozen site dependency graph
	$(DEV_RUN) bash -ec 'cd /opt/docs-deps; pnpm audit --audit-level high'

version: ## Read or update the package version with V=X.Y.Z
	@bash scripts/version.sh

check-release-tag: ## Verify RELEASE_TAG matches the package manifest
	@bash scripts/version.sh --check-tag

pkg-lock: dev-tools ## Regenerate the docs lockfile from the current pins
	$(TOOLS_RUN) bash -ec 'cd website; pnpm install --lockfile-only --ignore-scripts'

pkg-add: dev-tools ## Add an exact docs dependency with PKG=name@version
	docker run $(DEV_ARGS) -e PKG $(TOOLS_IMAGE) python3 scripts/docs-deps.py add

pkg-update: pkg-add ## Replace one docs dependency pin with PKG=name@version

pkg-upgrade: dev-tools ## Refresh compatible docs transitive dependencies under the age gate
	$(TOOLS_RUN) bash -ec 'cd website; pnpm update --lockfile-only --ignore-scripts'

pkg-remove: dev-tools ## Remove one docs dependency with PKG=name
	docker run $(DEV_ARGS) -e PKG $(TOOLS_IMAGE) python3 scripts/docs-deps.py remove

clean: ## Remove generated docs and local reports
	rm -rf -- .build website/build website/.docusaurus
	rm -f -- sec.sarif
