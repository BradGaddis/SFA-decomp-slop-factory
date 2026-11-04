#!/usr/bin/env python3
"""Rank this wave's units by how tractable their retail body looks.

Counts instructions, calls, branches and distinct mnemonics straight from the split
assembly, so a lane can pick the units whose body is short and straight-line instead of
walking the size list into an allocator wall.

    python3 tools/w_r2p1_triage.py --part /tmp/opencode/r2_part1.json --max-insns 20
"""
from __future__ import annotations

import argparse
import json
import re
import sqlite3
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
INST = re.compile(r"/\* [0-9A-F]{8} [0-9A-F]{8} +[0-9A-F ]+\*/\s*(\S+)")
CALL = re.compile(r"/\*[^*]*\*/\s*bl\s")
BRANCH = re.compile(r"/\*[^*]*\*/\s*b[a-z]{0,3}\s")


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--part", default="/tmp/opencode/r2_part1.json")
    ap.add_argument("--max-insns", type=int, default=20)
    ap.add_argument("--json", action="store_true")
    a = ap.parse_args(argv)
    units = json.loads(Path(a.part).read_text())["units"]
    con = sqlite3.connect(ROOT / "scratch" / "data" / "project.db", timeout=120)
    rows = []
    for u in units:
        m, _, n = u.rpartition(":")
        r = con.execute("select text_size, functions, status from unit where module=? and name=?",
                        (m, n)).fetchone()
        if not r:
            continue
        p = (ROOT / "build" / "GF7E01" / "asm" / f"{n}.s") if m == "main" else \
            (ROOT / "build" / "GF7E01" / m / "asm" / f"{n}.s")
        if not p.is_file():
            continue
        t = p.read_text()
        mn = INST.findall(t)
        if not mn:
            continue
        calls = len(CALL.findall(t))
        br = len(BRANCH.findall(t))
        rows.append({"unit": u, "bytes": r[0], "insns": len(mn), "calls": calls,
                     "branches": br, "distinct": len(set(mn)), "funcs": r[1]})
    rows.sort(key=lambda r: (r["calls"] + r["branches"], r["insns"], r["bytes"]))
    sel = [r for r in rows if r["insns"] <= a.max_insns]
    if a.json:
        print(json.dumps(sel, indent=1))
        return 0
    print(f"{len(sel)} units with <= {a.max_insns} instructions, "
          f"{sum(r['bytes'] for r in sel)} bytes")
    for r in sel[:60]:
        print(f"{r['bytes']:5d}B {r['insns']:3d}i c={r['calls']:2d} b={r['branches']:2d} "
              f"d={r['distinct']:2d} {r['unit']}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main(__import__("sys").argv[1:]))
