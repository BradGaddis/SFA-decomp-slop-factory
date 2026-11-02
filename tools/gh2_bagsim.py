#!/usr/bin/env python3
"""How much of a candidate is *the same instructions* as retail, in any order?

`match.score` compares `.text` word by word, so one extra instruction near the
top of a function zeroes every instruction after it.  That is the right measure
for "can this unit be installed", but it is the wrong measure for "is this body
semantically the retail function": a body can be semantically exact and score
5 % because mwcc scheduled two independent loads in the other order.

This computes the bag overlap: the multiset intersection of the candidate's
instructions with retail's, divided by retail's instruction count.  A high bag
score with a low positional score means the reconstruction is right and only the
scheduling differs -- which is a compiler/recipe question, not a body question.
"""
from __future__ import annotations

import argparse
import collections
import re
import sqlite3
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
import match as M  # noqa: E402

DB = ROOT / "scratch" / "data" / "project.db"
OBJDUMP = ROOT / "build" / "tools" / "binutils" / "powerpc-eabi-objdump"
LINE = re.compile(r"^\s*[0-9a-f]+:\s+(?:[0-9a-f]{2}\s+)+(\S.*)$")


def insns(obj: Path) -> list[str]:
    out = subprocess.run([str(OBJDUMP), "-d", "-j", ".text", str(obj)],
                         capture_output=True, text=True).stdout
    got = []
    for line in out.splitlines():
        m = LINE.match(line)
        if not m:
            continue
        text = m.group(1)
        if text.startswith("<") or ":" in text.split()[0]:
            continue
        got.append(" ".join(text.split()))
    return got


def one(row) -> dict:
    unit, module, cand, retail = row
    try:
        a, b = insns(Path(cand)), insns(Path(retail))
    except Exception:  # noqa: BLE001
        return {"unit": unit, "bag": None, "n": 0}
    if not b:
        return {"unit": unit, "bag": None, "n": 0}
    ca, cb = collections.Counter(a), collections.Counter(b)
    # opcode-only bag too: operands differ whenever register allocation does.
    oa = collections.Counter(x.split()[0] for x in a)
    ob = collections.Counter(x.split()[0] for x in b)
    return {"unit": unit, "module": module,
            "bag": 100.0 * sum((ca & cb).values()) / len(b),
            "obag": 100.0 * sum((oa & ob).values()) / len(b),
            "n": len(b)}


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--obj-dir", default="/var/tmp/w_gh2/atlas/obj")
    ap.add_argument("--jobs", type=int, default=6)
    a = ap.parse_args(argv)
    conn = sqlite3.connect(DB, timeout=60)
    conn.execute("create table if not exists gh2_bag ("
                 "module text, unit text, bag real, obag real, n int, "
                 "primary key (module, unit))")
    rows = []
    for unit, module, src in conn.execute(
            "SELECT unit, module, src FROM gh2_atlas WHERE built=1"):
        variant = "src_nofold" if "nofold" in src else "src"
        cand = Path(a.obj_dir) / f"{unit}.{variant}.o"
        retail = M.unit_paths(module, unit)["retail"]
        if cand.is_file() and retail.is_file():
            rows.append((unit, module, str(cand), str(retail)))
    with ThreadPoolExecutor(a.jobs) as pool:
        out = [r for r in pool.map(one, rows) if r["bag"] is not None]
    conn.executemany("insert or replace into gh2_bag values "
                     "(:module,:unit,:bag,:obag,:n)", out)
    conn.commit()
    print(f"gh2_bag: {len(out)} units")
    bands = [(95, 101), (80, 95), (60, 80), (40, 60), (0, 40)]
    for lo, hi in bands:
        sel = [r for r in out if lo <= r["bag"] < hi]
        if sel:
            print(f"  bag {lo:3d}-{hi:3d}: {len(sel):4d} units")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
