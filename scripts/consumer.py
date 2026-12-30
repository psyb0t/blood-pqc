"""Compile the example in a separate package so CI exercises dependency FFI."""

import shutil
import subprocess
from pathlib import Path
from tempfile import TemporaryDirectory

ROOT = Path(__file__).resolve().parents[1]
OUT = ROOT / ".build"


def main() -> None:
    OUT.mkdir(exist_ok=True)
    with TemporaryDirectory(prefix="blood-pqc-demo-") as work:
        workspace = Path(work)
        library = workspace / "library"
        consumer = workspace / "consumer"
        library.mkdir()
        consumer.mkdir()
        for directory in ("src", "native"):
            shutil.copytree(ROOT / "blood_pqc" / directory, library / directory)
        shutil.copyfile(ROOT / "blood_pqc/package.blood", library / "package.blood")
        shutil.copyfile(ROOT / "examples/kem.blood", consumer / "main.blood")
        (workspace / "workspace.blood").write_text(
            'Workspace { members: ["consumer", "library"] }\n'
        )
        (consumer / "package.blood").write_text(
            'Package { name: "demo", entry: "demo.main",\n'
            '    deps: [Dep { name: "blood_pqc", allow_ffi: true }]\n'
            '}\n'
        )
        executable = OUT / "kem-demo"
        subprocess.run(["blood", "check"], cwd=consumer, check=True)
        subprocess.run(["blood", "build", "demo.main", "-o", executable], cwd=consumer, check=True)
        subprocess.run([executable], check=True)


if __name__ == "__main__":
    main()
