#!/usr/bin/env python3
"""Fingerprint the imported SDK sources against the shipped binary.

The Dolphin SDK region of this game was built from the same sources that now
live under `src/sdk`. Compiling those sources and hashing each function's
instructions (with relocation fields masked) yields a signature index; every
retail function whose signature is in the index can be identified by name
without any manual analysis.

    python3 tools/sdk_fingerprint.py index          # compile src/sdk, write index
    python3 tools/sdk_fingerprint.py match          # report identified retail units
    python3 tools/sdk_fingerprint.py match --unit X # identify one unit

The index is written to scratch/data/sdk_fingerprint.json (derived data, not a
ledger). Compilation uses the measured SDK recipe: GC/1.2.5n plus
-I- -Iinclude -Iinclude/libc -Isrc -ir src -cwd source -D__GEKKO__.
"""
from __future__ import annotations

import argparse
import hashlib
import json
import re
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402

SDK_DIR = ROOT / "src" / "sdk"
OBJ_DIR = ROOT / "build" / "scratch" / "sdk_fp"
INDEX = ROOT / "scratch" / "data" / "sdk_fingerprint.json"
BUILD = ROOT / "build" / "GF7E01"

SDK_CFLAGS = [
    "-nodefaults", "-proc", "gekko", "-align", "powerpc", "-enum", "int",
    "-fp", "hardware", "-Cpp_exceptions", "off", "-maxerrors", "1",
    "-nosyspath", "-fp_contract", "on", "-str", "reuse", "-multibyte",
    "-O4,p", "-inline", "auto", "-D__GEKKO__", "-DSDK_REVISION=1",
    "-I-", "-Iinclude", "-Iinclude/libc", "-Isrc", "-ir", "src",
    "-cwd", "source", "-lang=c",
]


def sections(obj: Path) -> dict[int, str]:
    out: dict[int, str] = {}
    for line in M.run([str(M.BIN / "powerpc-eabi-readelf"), "-SW", str(obj)]).stdout.splitlines():
        m = re.match(r"\s*\[\s*(\d+)\]\s+(\S+)", line)
        if m:
            out[int(m.group(1))] = m.group(2).lstrip(".")
    return out


def text_bytes(obj: Path) -> bytes:
    return M.section_bytes(obj).get(".text", b"")


def funcs(obj: Path) -> list[tuple[str, int, int]]:
    """(name, address, size) for defined FUNC symbols."""
    out = []
    for line in M.run([str(M.BIN / "powerpc-eabi-readelf"), "-sW", str(obj)]).stdout.splitlines():
        p = line.split()
        if len(p) >= 8 and p[3] == "FUNC" and p[6].isdigit():
            out.append((p[7], int(p[1], 16), int(p[2], 16)))
    return out


def reloc_offsets(obj: Path) -> list[int]:
    out = []
    for line in M.run([str(M.BIN / "powerpc-eabi-readelf"), "-rW", str(obj)]).stdout.splitlines():
        m = re.match(r"([0-9A-Fa-f]{8})\s+[0-9A-Fa-f]{8}\s+\S+", line.strip())
        if m:
            off = int(m.group(1), 16)
            if off % 4 == 0:
                out.append(off)
    return out


def signature(code: bytes, offsets: list[int], start: int) -> str:
    buf = bytearray(code)
    for off in offsets:
        rel = off - start
        if 0 <= rel and rel + 4 <= len(buf):
            buf[rel:rel + 4] = b"\0\0\0\0"
    return hashlib.sha1(bytes(buf)).hexdigest()[:16]


def index_one(src: Path) -> dict | None:
    rel = src.relative_to(SDK_DIR)
    obj = OBJ_DIR / (str(rel).replace("/", "__") + ".o")
    obj.parent.mkdir(parents=True, exist_ok=True)
    exe = M.COMPILERS / "GC/1.2.5n" / "mwcceppc.exe"
    cmd = [str(M.WIBO), str(exe), *SDK_CFLAGS, "-c", "-o", str(obj), str(src)]
    try:
        p = subprocess.run(cmd, cwd=str(ROOT), capture_output=True, timeout=120)
    except subprocess.TimeoutExpired:
        return None
    if p.returncode != 0 or not obj.is_file():
        return None
    code = text_bytes(obj)
    offs = reloc_offsets(obj)
    out = {}
    sec = sections(obj)
    for name, addr, fsize in funcs(obj):
        if not code or fsize <= 0:
            continue
        nxt = addr + fsize
        if nxt > len(code):
            continue
        sig = signature(code[addr:nxt], offs, addr)
        out[sig] = {
            "symbol": name, "source": str(rel), "size": nxt - addr, "_sig": sig,
        }
    return out


def build_index(workers: int) -> dict:
    files = sorted(SDK_DIR.rglob("*.c"))
    index: dict[str, dict] = {}
    counts: dict[str, int] = {}
    with ThreadPoolExecutor(max_workers=workers) as pool:
        for i, res in enumerate(pool.map(index_one, files), 1):
            if res:
                index.update(res)
            if i % 25 == 0:
                print(f"[{i}/{len(files)}] signatures={len(index)}", flush=True)
    INDEX.parent.mkdir(parents=True, exist_ok=True)
    INDEX.write_text(json.dumps(index, indent=1, sort_keys=True) + "\n")
    print(f"{len(index)} function signatures from {len(files)} files -> {INDEX.relative_to(ROOT)}")
    return index


def match_units(index: dict, unit: str | None) -> int:
    if unit:
        objs = [BUILD / "obj" / f"{unit}.o"]
    else:
        objs = sorted((BUILD / "obj").glob("*.o"))
    counts: dict[str, int] = {}
    for entry in index.values():
        counts[entry["_sig"]] = counts.get(entry["_sig"], 0) + 1
    found = 0
    for obj in objs:
        if not obj.is_file():
            continue
        code = text_bytes(obj)
        if not code:
            continue
        offs = reloc_offsets(obj)
        for name, addr, fsize in funcs(obj):
            if fsize <= 0:
                continue
            nxt = addr + fsize
            if nxt > len(code):
                continue
            sig = signature(code[addr:nxt], offs, addr)
            hit = index.get(sig)
            # Short or duplicated signatures collide across unrelated
            # functions; only unique matches of non-trivial size are trusted.
            if hit and hit.get("size", 0) >= 16 and counts.get(sig) == 1:
                found += 1
                print(f"{obj.stem:32s} {name:24s} -> {hit['source']} {hit['symbol']}")
    print(f"{found} identified")
    return found


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("command", choices=["index", "match"])
    ap.add_argument("--unit")
    ap.add_argument("--workers", type=int, default=8)
    args = ap.parse_args(argv)
    if args.command == "index":
        build_index(args.workers)
        return 0
    if not INDEX.is_file():
        sys.exit(f"missing {INDEX}; run the index command first")
    index = json.loads(INDEX.read_text())
    match_units(index, args.unit)
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
