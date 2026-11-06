#!/usr/bin/env python3
"""Find the units that carry a hand-unrolled / compiler-unrolled struct copy.

A "copy block" in this tree is a contiguous run of `lwz`/`stw` (allowing at most
`gap` non-memory instructions inside the run) at least `--min` long.  That is the
signature of the 72-byte struct-assignment family: retail emits 18 loads and 18
stores, MWCC's struct-assignment spelling emits a `bdnz` loop, and only the
18-explicit-word spelling reproduces it.  The tool prints one line per unit plus
the groups of units that share an identical `.text`, because those groups are
worked once and land several units.

    python3 tools/copyblock_scan.py                 # whole tree, >=20
    python3 tools/copyblock_scan.py --min 27        # only the big copies
    python3 tools/copyblock_scan.py --measured      # restrict to open units
"""
from __future__ import annotations

import argparse
import hashlib
import os
import sqlite3
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

import match as M  # noqa: E402

OD = ROOT / "build" / "tools" / "binutils" / "powerpc-eabi-objdump"
DB = ROOT / "scratch" / "data" / "project.db"


def insns(path) -> list[str]:
    out = subprocess.run([str(OD), "-d", str(path)], capture_output=True, text=True).stdout
    r = []
    for line in out.splitlines():
        if ":\t" in line:
            q = line.split("\t")
            if len(q) >= 3:
                r.append(" ".join(q[2].split()))
    return r


def longest_block(ins: list[str], gap: int) -> tuple[int, int]:
    """(run length, number of non-memory instructions tolerated inside)."""
    best = (0, -1)
    i = 0
    n = len(ins)
    while i < n:
        if not (ins[i].startswith("lwz ") or ins[i].startswith("stw ")):
            i += 1
            continue
        j = i
        seen = 0
        skipped = 0
        while j < n:
            x = ins[j]
            if x.startswith("lwz ") or x.startswith("stw "):
                seen += 1
                j += 1
                continue
            if skipped < gap and ": " not in x:
                skipped += 1
                j += 1
                continue
            break
        if seen > best[0]:
            best = (seen, skipped)
        i = j if j > i else i + 1
    return best


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--min", type=int, default=20)
    ap.add_argument("--gap", type=int, default=2,
                    help="non-memory instructions allowed inside a block (default 2)")
    ap.add_argument("--measured", action="store_true",
                    help="only units with a row in the unit table that are still unmatched")
    args = ap.parse_args(argv)

    open_units = None
    if args.measured:
        con = sqlite3.connect(DB, timeout=60)
        open_units = {f"{m}:{s}" for m, s in
                      con.execute("SELECT module, name FROM unit WHERE status!='matched'")}
        con.close()

    objs = sorted(ROOT.glob("build/GF7E01/*/obj/*.o"))
    rows = []
    for p in objs:
        unit = f"{p.parent.parent.name}:{p.stem}"
        if open_units is not None and unit not in open_units:
            continue
        ins = insns(p)
        run, skipped = longest_block(ins, args.gap)
        if run < args.min:
            continue
        txt = M.section_bytes(p).get(".text", b"")
        rows.append((unit, run, skipped, len(ins),
                     hashlib.sha1(txt).hexdigest() if txt else ""))
    rows.sort(key=lambda r: (-r[1], r[0]))

    groups: dict[str, list[str]] = {}
    for unit, run, skipped, n, h in rows:
        print(f"{unit:22s} block {run:3d} (+{skipped} gap)  {n:4d} insn")
        if h:
            groups.setdefault(h, []).append(unit)
    twins = [v for v in groups.values() if len(v) > 1]
    print(f"\n{len(rows)} unit(s); {len(twins)} group(s) of identical .text "
          f"covering {sum(len(v) for v in twins)} unit(s)")
    for v in sorted(twins, key=lambda x: -len(x)):
        print(f"  {len(v)}x {' '.join(v)}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
