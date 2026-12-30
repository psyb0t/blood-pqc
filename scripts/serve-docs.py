"""Serve the built site under the same prefix as GitHub Pages."""

from functools import partial
from http.server import SimpleHTTPRequestHandler, ThreadingHTTPServer
from pathlib import Path
from tempfile import TemporaryDirectory

SITE = Path(__file__).resolve().parents[1] / "website/build"
HOST = "0.0.0.0"
PORT = 8000
SITE_DIRECTORY = "blood-pqc"

if __name__ == "__main__":
    with TemporaryDirectory(prefix="blood-pqc-docs-") as work:
        (Path(work) / SITE_DIRECTORY).symlink_to(SITE, target_is_directory=True)
        handler = partial(SimpleHTTPRequestHandler, directory=work)
        with ThreadingHTTPServer((HOST, PORT), handler) as server:
            server.serve_forever()
