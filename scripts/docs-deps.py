"""Restrict single-dependency mutations to registry package names and exact versions."""

import os
import re
import subprocess
import sys

PACKAGE_NAME = r"(?:@[a-z0-9][a-z0-9._-]*/)?[a-z0-9][a-z0-9._-]*"
EXACT_VERSION = r"[0-9]+\.[0-9]+\.[0-9]+(?:-[a-zA-Z0-9.-]+)?"

if __name__ == "__main__":
    action = sys.argv[1]
    package = os.environ.get("PKG", "")
    if action == "add" and re.fullmatch(PACKAGE_NAME + "@" + EXACT_VERSION, package):
        flags = ["--save-exact"]
    elif action == "remove" and re.fullmatch(PACKAGE_NAME, package):
        flags = []
    else:
        sys.exit("Set PKG to a package name for removal or name@version for addition.")
    subprocess.run(
        ["pnpm", action, "--lockfile-only", "--ignore-scripts", *flags, package],
        cwd="website",
        check=True,
    )
