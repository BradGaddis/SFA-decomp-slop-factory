#!/usr/bin/env python3
"""Locate shipped SDK source files inside the retail image by function-size fingerprinting.

The professional inventory step before any reconstruction: compile every file under
`src/sdk`, take the ordered list of function sizes it produces, and slide that list
over the retail function sequence. A run of matching sizes is an address range that
almost certainly came from that source file - which turns "identify this cluster"
from an hour of grepping into a table row, and every hit is a whole-file
reconstruction target with reference text available.

    python3 tools/sdk_scan.py --compiler GC/1.2.5n --min-functions 4
"""
from __future__ import annotations

import argparse
import json
import re
import sqlite3
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402


def func_sizes(obj: Path) -> list[int]:
    txt = M.run([str(M.BIN / "powerpc-eabi-readelf"), "-sW", str(obj)]).stdout
    rows = []
    for line in txt.splitlines():
        parts = line.split()
        if len(parts) < 8 or parts[3] != "FUNC":
            continue
        try:
            size = int(parts[2], 16)
            offset = int(parts[1], 16)
        except ValueError:
            continue
        if size:
            rows.append((offset, size))
    rows.sort()
    return [s for _o, s in rows]


def retail_sequence() -> list[tuple[int, int]]:
    conn = sqlite3.connect(ROOT / "scratch" / "data" / "project.db")
    rows = conn.execute(
        "select address, size from function where module='main' order by address").fetchall()
    return [r for r in rows if r[1]]


def find_runs(needle: list[int], hay: list[tuple[int, int]]) -> list[tuple[int, int, int]]:
    """Return (start_index, length, bytes) for exact size runs that are also
    contiguous in memory - a real object file is laid out back to back."""
    out = []
    h = [s for _a, s in hay]
    for i in range(len(h) - len(needle) + 1):
        if h[i:i + len(needle)] != needle:
            continue
        window = hay[i:i + len(needle)]
        if any(window[k][0] + window[k][1] != window[k + 1][0] for k in range(len(window) - 1)):
            continue
        if len(set(needle)) < 2:
            continue
        out.append((i, len(needle), sum(needle)))
    return out


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--compiler", default="GC/1.2.5n")
    ap.add_argument("--min-functions", type=int, default=4)
    ap.add_argument("--limit", type=int, default=40)
    ap.add_argument("--out", default=str(ROOT / "scratch" / "data" / "sdk_scan.json"))
    args = ap.parse_args(argv)
    hay = retail_sequence()
    results = []
    built = 0
    out_dir = ROOT / "build" / "scratch" / "sdk_scan"
    out_dir.mkdir(parents=True, exist_ok=True)
    for src in sorted((ROOT / "src" / "sdk").rglob("*.c")):
        obj = out_dir / (src.stem + ".o")
        family = src.parent.name
        flags = ["-Iinclude", "-Iinclude/libc", "-Isrc", "-i", f"src/sdk/{family}",
                 "-D__GEKKO__", "-i", "src/sdk"]
        ok, _log = M.build(src, obj, args.compiler, flags)
        if not ok:
            continue
        sizes = func_sizes(obj)
        if len(sizes) < args.min_functions:
            continue
        built += 1
        for start, length, nbytes in find_runs(sizes, hay):
            results.append({"file": str(src.relative_to(ROOT)), "address": hay[start][0],
                            "functions": length, "bytes": nbytes})
    results.sort(key=lambda r: -r["bytes"])
    Path(args.out).write_text(json.dumps(results, indent=1) + "\n")
    print(f"{built} SDK files compiled, {len(results)} candidate placements -> {args.out}")
    for r in results[:args.limit]:
        print(f"0x{r['address']:08X} {r['bytes']:6d}B {r['functions']:3d} fns  {r['file']}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
