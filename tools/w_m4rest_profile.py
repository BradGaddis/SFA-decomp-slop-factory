#!/usr/bin/env python3
"""w_m4rest_profile.py - shape census for the m4-rest slice.

Counts, per unit, the instruction classes that decide which reconstruction lane
can close it: total instructions, calls, conditional branches, loops (bdnz/bc
backward), vector/FPR traffic, and whether the body is a straight-line store
forest (no branches at all, the `store_body` lane).

    python3 tools/w_m4rest_profile.py --json /var/tmp/w_m4rest/inv.json \
        --db /var/tmp/w_m4rest/profile.db
"""
from __future__ import annotations

import argparse
import json
import re
import sqlite3
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]

INSN = re.compile(r"/\*\s*([0-9A-Fa-f]{8})\s+([0-9A-Fa-f]{8})\s+([0-9A-Fa-f ]+?)\s*\*/\s*(\S+)")

UNCOND = {"b", "ba", "blr", "bl", "bla", "bctr", "bctrl", "bclr"}

SCHEMA = """
create table if not exists shape (
  unit text primary key, bytes int, insns int, calls int, conds int, loops int,
  fp int, vec int, loads int, stores int, cls text, callees text);
"""


def profile(path: Path) -> dict:
    insns = 0
    calls = conds = loops = fp = vec = loads = stores = 0
    callees: list[str] = []
    for line in path.read_text(errors="replace").splitlines():
        m = INSN.match(line)
        if not m:
            continue
        insns += 1
        op = m.group(4)
        rest = line[m.end():]
        if op in ("bl", "bla"):
            calls += 1
            c = rest.strip().split()[0] if rest.strip() else "?"
            callees.append(c)
        elif op.startswith("bdnz") or op.startswith("bdz"):
            loops += 1
            conds += 1
        elif op.startswith("b") and op not in UNCOND:
            conds += 1
        if op.startswith("lwz") or op.startswith("lbz") or op.startswith("lha") or \
           op.startswith("lhz") or op.startswith("lfs") or op.startswith("lfd") or \
           op.startswith("lmw") or op.startswith("lwzu"):
            loads += 1
        if op.startswith("stw") or op.startswith("stb") or op.startswith("sth") or \
           op.startswith("stfs") or op.startswith("stfd") or op.startswith("stmw"):
            stores += 1
        if op.startswith(("f", "ps_")) and op not in ("fmr",):
            fp += 1
        if op.startswith(("ps_", "lv", "stv")):
            vec += 1
    if conds == 0:
        cls = "straight"
    elif loops and calls <= 1:
        cls = "loop"
    elif calls == 0:
        cls = "branchy-nocall"
    else:
        cls = "calls"
    return {"insns": insns, "calls": calls, "conds": conds, "loops": loops,
            "fp": fp, "vec": vec, "loads": loads, "stores": stores, "cls": cls,
            "callees": " ".join(sorted(set(callees))[:8])}


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--json", required=True)
    ap.add_argument("--db", required=True)
    a = ap.parse_args(argv)
    inv = json.loads(Path(a.json).read_text())
    con = sqlite3.connect(a.db)
    con.executescript(SCHEMA)
    rows = []
    for o in inv:
        if o["pending"]:
            continue
        p = ROOT / "build" / "GF7E01" / "m4" / "asm" / f"{o['unit']}.s"
        if not p.is_file():
            continue
        d = profile(p)
        rows.append((o["unit"], o["bytes"], d["insns"], d["calls"], d["conds"],
                     d["loops"], d["fp"], d["vec"], d["loads"], d["stores"],
                     d["cls"], d["callees"]))
    con.executemany("insert or replace into shape values (?,?,?,?,?,?,?,?,?,?,?,?)", rows)
    con.commit()
    import collections
    c = collections.Counter(r[10] for r in rows)
    print(f"{len(rows)} units")
    for k, v in c.most_common():
        b = sum(r[1] for r in rows if r[10] == k)
        print(f"  {k:16s} {v:4d} units {b:7d} B")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
