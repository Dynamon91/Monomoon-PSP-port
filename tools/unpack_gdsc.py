#!/usr/bin/env python3
"""Extract the zstd-compressed payload from Godot 4 GDSC script resources.

This is a lossless container unpacker, not a GDScript decompiler. It preserves
all bytes after decompression and records the resource header fields.
"""
from __future__ import annotations
import argparse
import hashlib
import json
import shutil
import struct
import subprocess
import sys
from pathlib import Path

MAGIC = b"GDSC"
HEADER_SIZE = 12


def unpack_one(source: Path, root: Path, output_root: Path, zstd: str) -> dict:
    data = source.read_bytes()
    if len(data) < HEADER_SIZE or data[:4] != MAGIC:
        raise ValueError("invalid or truncated GDSC header")
    bytecode_version, expected_size = struct.unpack_from("<II", data, 4)
    proc = subprocess.run(
        [zstd, "-d", "-q", "-c"], input=data[HEADER_SIZE:],
        stdout=subprocess.PIPE, stderr=subprocess.PIPE, check=False,
    )
    if proc.returncode:
        raise RuntimeError(proc.stderr.decode("utf-8", "replace").strip())
    payload = proc.stdout
    if len(payload) != expected_size:
        raise ValueError(f"decompressed size mismatch: expected {expected_size}, got {len(payload)}")
    relative = source.relative_to(root)
    destination = (output_root / relative).with_suffix(relative.suffix + ".raw")
    destination.parent.mkdir(parents=True, exist_ok=True)
    destination.write_bytes(payload)
    return {
        "source": relative.as_posix(),
        "output": destination.relative_to(output_root).as_posix(),
        "container_bytes": len(data),
        "payload_bytes": len(payload),
        "bytecode_version": bytecode_version,
        "container_sha256": hashlib.sha256(data).hexdigest(),
        "payload_sha256": hashlib.sha256(payload).hexdigest(),
    }


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("source_root", type=Path)
    parser.add_argument("output_root", type=Path)
    parser.add_argument("--zstd", default="zstd")
    args = parser.parse_args()
    if not shutil.which(args.zstd):
        parser.error(f"zstd executable not found: {args.zstd}")
    scripts = sorted(args.source_root.rglob("*.gdc"))
    results, failures = [], []
    for script in scripts:
        try:
            results.append(unpack_one(script, args.source_root, args.output_root, args.zstd))
        except Exception as exc:
            failures.append({"source": str(script), "error": str(exc)})
    args.output_root.mkdir(parents=True, exist_ok=True)
    report = {
        "format": "Godot GDSC compressed script container",
        "operation": "zstd payload extraction only; no decompilation or semantic decoding",
        "source_root": str(args.source_root),
        "script_count": len(scripts),
        "success_count": len(results),
        "failure_count": len(failures),
        "results": results,
        "failures": failures,
    }
    (args.output_root / "gdsc_unpack_manifest.json").write_text(json.dumps(report, indent=2) + "\n")
    print(f"GDSC files: {len(scripts)} | unpacked: {len(results)} | failed: {len(failures)}")
    if failures:
        for failure in failures[:20]:
            print(f"FAIL {failure['source']}: {failure['error']}", file=sys.stderr)
    return 1 if failures else 0


if __name__ == "__main__":
    raise SystemExit(main())
