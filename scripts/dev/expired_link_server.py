#!/usr/bin/env python3
# SPDX-FileCopyrightText: 2026 KDownloadManager Contributors
# SPDX-License-Identifier: GPL-3.0-or-later

"""Minimal HTTP test server for simulating expired download links and Range resume."""

import argparse
import hashlib
import http.server
import os
import sys
import threading


def build_payload(size_bytes: int, seed: int = 42) -> bytes:
    """Generate deterministic pseudo-random bytes for repeatable SHA-256 checks."""
    chunk = hashlib.sha256(f"kdm-seed-{seed}".encode()).digest()
    repeats = (size_bytes // len(chunk)) + 1
    return (chunk * repeats)[:size_bytes]


class TestLinkHandler(http.server.BaseHTTPRequestHandler):
    """Serves /expired, /fresh, /no-range, /different-name, and /different-size."""

    server_version = "KDMTestServer/1.0"

    def log_message(self, fmt: str, *args) -> None:
        if self.server.verbose:
            sys.stderr.write(f"[test-server] {fmt % args}\n")

    def _send_common_headers(self, total_len: int, filename: str, accept_ranges: bool = True) -> None:
        self.send_header("Content-Type", "application/octet-stream")
        self.send_header("Content-Disposition", f'attachment; filename="{filename}"')
        if accept_ranges:
            self.send_header("Accept-Ranges", "bytes")

    def _parse_range(self, total_len: int) -> tuple[int, int] | None:
        rng = self.headers.get("Range")
        if not rng or not rng.startswith("bytes="):
            return None
        spec = rng.split("=", 1)[1].split(",", 1)[0].strip()
        start_s, end_s = spec.split("-", 1)
        start = int(start_s) if start_s else 0
        end = int(end_s) if end_s else total_len - 1
        end = min(end, total_len - 1)
        return (start, end)

    def do_HEAD(self) -> None:
        path = self.path.split("?", 1)[0]
        if path == "/expired" and self.server.expired_always:
            self.send_response(self.server.expire_code)
            self.end_headers()
            return
        if path == "/different-name":
            self.send_response(200)
            self._send_common_headers(len(self.server.payload), "other-file.bin")
            self.send_header("Content-Length", str(len(self.server.payload)))
            self.end_headers()
            return
        if path == "/different-size":
            alt_len = len(self.server.payload) + 4096
            self.send_response(200)
            self._send_common_headers(alt_len, self.server.filename)
            self.send_header("Content-Length", str(alt_len))
            self.end_headers()
            return
        if path == "/no-range":
            self.send_response(200)
            self._send_common_headers(len(self.server.payload), self.server.filename, accept_ranges=False)
            self.send_header("Content-Length", str(len(self.server.payload)))
            self.end_headers()
            return

        self.send_response(200)
        self._send_common_headers(len(self.server.payload), self.server.filename)
        self.send_header("Content-Length", str(len(self.server.payload)))
        self.end_headers()

    def do_GET(self) -> None:
        path = self.path.split("?", 1)[0]
        data = self.server.payload
        filename = self.server.filename

        if path == "/different-name":
            filename = "other-file.bin"
        elif path == "/different-size":
            data = data + b"\x00" * 4096

        if path == "/no-range":
            self.send_response(200)
            self._send_common_headers(len(data), filename, accept_ranges=False)
            self.send_header("Content-Length", str(len(data)))
            self.end_headers()
            self.wfile.write(data)
            return

        rng = self._parse_range(len(data))
        start = rng[0] if rng else 0
        end = rng[1] if rng else len(data) - 1

        if path == "/expired":
            if self.server.expired_always or start >= self.server.expire_after_bytes:
                self.send_response(self.server.expire_code)
                self.end_headers()
                return
            # Serve up to expire_after_bytes then close/truncate to trigger error on resume.
            limit = min(end, self.server.expire_after_bytes - 1)
            if rng:
                self.send_response(206)
                self.send_header("Content-Range", f"bytes {start}-{limit}/{len(data)}")
            else:
                self.send_response(200)
            self._send_common_headers(len(data), filename)
            self.send_header("Content-Length", str(len(data) - start))
            self.end_headers()
            self.wfile.write(data[start : limit + 1])
            self.wfile.flush()
            return

        if rng:
            self.send_response(206)
            self.send_header("Content-Range", f"bytes {start}-{end}/{len(data)}")
            self.send_header("Content-Length", str(end - start + 1))
        else:
            self.send_response(200)
            self.send_header("Content-Length", str(len(data)))
        self._send_common_headers(len(data), filename)
        self.end_headers()
        self.wfile.write(data[start : end + 1])


class TestLinkServer(http.server.ThreadingHTTPServer):
    def __init__(
        self,
        addr: tuple[str, int],
        size_bytes: int,
        expire_after_bytes: int,
        expire_code: int,
        filename: str,
        expired_always: bool,
        verbose: bool,
    ) -> None:
        super().__init__(addr, TestLinkHandler)
        self.payload = build_payload(size_bytes)
        self.sha256 = hashlib.sha256(self.payload).hexdigest()
        self.expire_after_bytes = expire_after_bytes
        self.expire_code = expire_code
        self.filename = filename
        self.expired_always = expired_always
        self.verbose = verbose


def main() -> int:
    parser = argparse.ArgumentParser(description="Expired-link HTTP test server")
    parser.add_argument("--port", type=int, default=0, help="Port to listen on (0 = auto)")
    parser.add_argument("--size", type=int, default=2 * 1024 * 1024, help="Payload size in bytes")
    parser.add_argument("--expire-after-bytes", type=int, default=512 * 1024, help="Bytes before /expired fails")
    parser.add_argument("--expire-code", type=int, default=403, choices=[401, 403, 404, 410], help="HTTP status on expire")
    parser.add_argument("--filename", default="test-download.bin", help="Default filename")
    parser.add_argument("--expired-always", action="store_true", help="Always fail /expired immediately")
    parser.add_argument("--verbose", action="store_true", help="Log HTTP requests")
    args = parser.parse_args()

    srv = TestLinkServer(
        ("127.0.0.1", args.port),
        args.size,
        args.expire_after_bytes,
        args.expire_code,
        args.filename,
        args.expired_always,
        args.verbose,
    )
    port = srv.server_address[1]
    print(f"Listening on http://127.0.0.1:{port}", flush=True)
    print(f"SHA256: {srv.sha256}", flush=True)
    print(f"Expired URL: http://127.0.0.1:{port}/expired", flush=True)
    print(f"Fresh URL:   http://127.0.0.1:{port}/fresh", flush=True)
    try:
        srv.serve_forever()
    except KeyboardInterrupt:
        pass
    finally:
        srv.server_close()
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
