"""Build the site and derive its agent indexes from the authored Markdown."""

import json
import re
import shutil
import subprocess
from pathlib import Path
from tempfile import TemporaryDirectory

ROOT = Path(__file__).resolve().parents[1]
SITE = "https://psyb0t.github.io/blood-pqc/"
DOCS = ("index", "getting-started", "api", "security", "development")
OPTS = ("docusaurus.config.mjs", "sidebars.mjs", "package.json", "src")
EXAMPLE_MARKER = "<!-- EXAMPLE: kem.blood -->"
DOC_LINK = re.compile(r"\]\(\./([a-z0-9-]+)\.md(#[a-z0-9-]+)?\)")


def frontmatter(text: str) -> tuple[dict[str, str], str]:
    _, metadata, body = text.split("---\n", 2)
    return dict(line.split(": ", 1) for line in metadata.splitlines()), body.strip()


def doc_url(name: str) -> str:
    return SITE if name == "index" else f"{SITE}{name}/"


def build() -> None:
    with TemporaryDirectory(prefix="blood-pqc-site-") as work:
        staging = Path(work)
        site = staging / "website"
        inputs = staging / "docs"
        site.mkdir()
        inputs.mkdir()
        for name in OPTS:
            source = ROOT / "website" / name
            if source.is_dir():
                shutil.copytree(source, site / name)
            else:
                shutil.copyfile(source, site / name)
        (site / "node_modules").symlink_to("/opt/docs-deps/node_modules", target_is_directory=True)
        example = (ROOT / "examples/kem.blood").read_text().rstrip()
        index = [
            "# blood-pqc",
            "",
            "> OpenSSL-backed ML-KEM key encapsulation and ML-DSA signatures for Blood.",
            "",
            "## Documentation",
            "",
        ]
        full = ["# blood-pqc documentation", ""]
        searchable = []
        for name in DOCS:
            filename = f"{name}.md"
            source = (ROOT / "docs" / filename).read_text()
            source = source.replace(EXAMPLE_MARKER, f"```blood\n{example}\n```")
            (inputs / filename).write_text(source)
            metadata, body = frontmatter(source)
            title = metadata["title"]
            url = doc_url(name)
            index.append(f"- [{title}]({url}): {metadata['description']}")
            body = DOC_LINK.sub(lambda match: f"]({doc_url(match[1])}{match[2] or ''})", body)
            full.extend((f"## {title}", "", f"Source: {url}", "", body, ""))
            searchable.append({
                "title": title,
                "description": metadata["description"],
                "path": "/" if name == "index" else f"/{name}/",
                "text": body,
            })

        index.extend(("", "## Optional", "", f"- [Full documentation]({SITE}llms-full.txt)"))
        static = site / "static"
        static.mkdir()
        (static / "search-data.json").write_text(json.dumps(searchable))
        (static / "llms.txt").write_text("\n".join(index) + "\n")
        (static / "llms-full.txt").write_text("\n".join(full))
        subprocess.run(
            ["node", "node_modules/@docusaurus/core/bin/docusaurus.mjs", "build"],
            cwd=site,
            check=True,
        )

        destination = ROOT / "website/build"
        if destination.exists():
            shutil.rmtree(destination)
        shutil.copytree(site / "build", destination)


if __name__ == "__main__":
    build()
