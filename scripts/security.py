"""Scan the source distribution without reading local credentials or research."""

import shutil
import subprocess
from pathlib import Path
from tempfile import TemporaryDirectory

ROOT = Path(__file__).resolve().parents[1]
IGNORED = shutil.ignore_patterns(
    ".git", ".build", ".blood", ".research_files", ".testing", ".docusaurus", "build",
    ".pnpm-store",
    "node_modules", ".env", ".env.*", "git-update.sh*", "sec.sarif", "__pycache__",
)

if __name__ == "__main__":
    with TemporaryDirectory(prefix="blood-pqc-scan-") as work:
        source = Path(work) / "source"
        shutil.copytree(ROOT, source, ignore=IGNORED, symlinks=True)
        subprocess.run(
            [
                "gitleaks", "dir", "--redact", "--config", ".gitleaks.toml",
                "--report-format", "sarif", "--report-path", str(ROOT / "sec.sarif"), ".",
            ],
            cwd=source,
            check=True,
        )
    subprocess.run(
        [
            "/opt/blood-pqc/bin/clang", "--analyze", "-Werror",
            "-Xanalyzer", "-analyzer-output=text", "blood_pqc/native/pqc.c",
        ],
        cwd=ROOT,
        check=True,
    )
    subprocess.run(
        ["pnpm", "audit", "--audit-level", "high"], cwd="/opt/docs-deps", check=True
    )
