#!/usr/bin/env python3
"""Find candidate translation units: contiguous runs of unmatched split units.

Retail was compiled by TU, not by function, and the split is per function. A run
of adjacent units usually is one original TU, which means its `.sdata2` pool,
jump tables and string blob can be recreated in one C file instead of being
forever out of reach. This tool lists those runs, largest first, and reports
whether a shipped SDK source in `src/sdk/` mentions the function names in the run.

    python3 tools/tu_clusters.py --min-units 4 --limit 30
"""
from __future__ import annotations

import argparse
import re
import sqlite3
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
SPLITS = ROOT / "config" / "GF7E01" / "splits.txt"
DB = ROOT / "scratch" / "data" / "project.db"


def blocks() -> list[tuple[str, int, int]]:
    out: list[tuple[str, int, int]] = []
    cur = None
    for line in SPLITS.read_text().splitlines():
        m = re.match(r"^(\S+):$", line)
        if m:
            cur = m.group(1)
            continue
        m = re.match(r"^\t\.text\s+start:0x([0-9A-Fa-f]+)\s+end:0x([0-9A-Fa-f]+)", line)
        if m and cur:
            out.append((cur, int(m.group(1), 16), int(m.group(2), 16)))
    out.sort(key=lambda b: b[1])
    return out


def sdk_index() -> dict[str, Path]:
    """function name -> shipped SDK source that defines it."""
    idx: dict[str, Path] = {}
    for path in (ROOT / "src" / "sdk").rglob("*.c"):
        text = path.read_text(errors="replace")
        for m in re.finditer(r"^[A-Za-z_][\w \t\*]*?\b([A-Za-z_]\w*)\s*\(", text, re.M):
            idx.setdefault(m.group(1), path)
    return idx


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--min-units", type=int, default=4)
    ap.add_argument("--limit", type=int, default=30)
    ap.add_argument("--min-bytes", type=int, default=2048)
    args = ap.parse_args(argv)
    conn = sqlite3.connect(DB)
    status = {r[0]: r[1] for r in conn.execute("select name, status from unit where module='main'")}
    matched = {r[0] for r in conn.execute("select name from unit where module='main' and status='matched'")}
    sdk = sdk_index()
    runs: list[list[tuple[str, int, int]]] = []
    cur: list[tuple[str, int, int]] = []
    for name, start, end in blocks():
        if name in matched:
            if cur:
                runs.append(cur)
            cur = []
            continue
        if cur and cur[-1][2] != start:
            runs.append(cur)
            cur = []
        cur.append((name, start, end))
    if cur:
        runs.append(cur)
    rows = []
    for run in runs:
        size = run[-1][2] - run[0][1]
        if len(run) < args.min_units or size < args.min_bytes:
            continue
        named = [n for n, _, _ in run if not n.startswith(("auto_fn_", "auto_"))]
        hits = sorted({sdk[n].name for n in named if n in sdk})
        rows.append((size, run, hits))
    rows.sort(reverse=True, key=lambda r: r[0])
    print(f"{len(rows)} candidate TUs (>= {args.min_units} units, >= {args.min_bytes} bytes)")
    for size, run, hits in rows[:args.limit]:
        print(f"0x{run[0][1]:08X} {size:6d}B {len(run):3d} units  sdk={','.join(hits[:3]) or '-'}  "
              f"{run[0][0]}..{run[-1][0]}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
