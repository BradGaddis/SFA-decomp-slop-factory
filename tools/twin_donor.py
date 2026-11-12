#!/usr/bin/env python3
"""Find a MATCHED donor whose retail .text is the same instruction stream as an open unit.

`near_body` masks registers but keeps branch displacements, so two functions that differ
only in where their blocks sit (every case of a copied implementation) score as a huge
distance.  This compares the *normalised* stream: mnemonic + operands with registers and
branch targets replaced, so a donor that differs by a handful of instructions is visible.
That is the move that closed main:fn_801DDC3C from main:fn_801DE194 (ONE differing
instruction: `cmplwi 0xc0` vs `0xe0`).

    python3 tools/twin_donor.py --units main:fn_801DD158,m8:fn_11_BA98 --max 6
    python3 tools/twin_donor.py --lane lane313 --max 4 --json
"""
from __future__ import annotations

import argparse
import glob
import json
import re
import sqlite3
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DB = ROOT / "scratch/data/project.db"
TOK = re.compile(r"^([a-z.0-9]+)\s*(.*)$")


def stream(path: Path) -> list[str]:
    out = []
    for line in path.read_text(errors="replace").splitlines():
        if "*/" not in line:
            continue
        ins = line.split("*/")[-1].strip()
        if not ins or ins.startswith("."):
            continue
        m = TOK.match(ins)
        if not m:
            continue
        op, rest = m.group(1), m.group(2)
        parts = []
        for a in rest.split(","):
            t = a.strip()
            if re.fullmatch(r"r\d+", t):
                t = "r#"
            elif re.fullmatch(r"f\d+", t):
                t = "f#"
            elif re.fullmatch(r"cr\d+", t):
                t = "cr#"
            elif t.startswith(".L_"):
                t = "L#"
            parts.append(t)
        out.append(op + (" " + ",".join(parts) if parts else ""))
    return out


def main(argv=None) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--units", default="")
    ap.add_argument("--lane", default="")
    ap.add_argument("--max", type=int, default=4)
    ap.add_argument("--top", type=int, default=3)
    ap.add_argument("--json", action="store_true")
    a = ap.parse_args(argv)
    con = sqlite3.connect(DB)
    status = {(m, n): s for m, n, s in
              con.execute("select module,name,status from unit")}
    units = [u for u in a.units.split(",") if u]
    if a.lane:
        units += [u for (u,) in con.execute(
            "select unit from lane_claim where lane=?", (a.lane,))]
    con.close()
    asm = {}
    for p in glob.glob(str(ROOT / "build/GF7E01/*/asm/*.s")):
        parts = p.split("/")
        asm[(parts[-3], parts[-1][:-2])] = stream(Path(p))
    donors = [(k, v) for k, v in asm.items() if status.get(k) == "matched"]
    rows = []
    for u in units:
        mod, _, name = u.partition(":")
        mine = asm.get((mod, name), [])
        if not mine:
            continue
        hits = []
        import difflib
        for k, v in donors:
            if abs(len(v) - len(mine)) > a.max:
                continue
            sm = difflib.SequenceMatcher(None, mine, v, autojunk=False)
            diff = sum(b.size for b in sm.get_matching_blocks())
            diff = max(len(mine), len(v)) - diff
            if diff <= a.max:
                hits.append({"donor": f"{k[0]}:{k[1]}", "diff": diff,
                             "same": len(mine) - diff})
        hits.sort(key=lambda h: h["diff"])
        rows.append({"unit": u, "insns": len(mine), "donors": hits[:a.top]})
    if a.json:
        print(json.dumps(rows, indent=1))
    else:
        for r in rows:
            print(f'{r["unit"]} ({r["insns"]} insns) ->',
                  ", ".join(f'{h["donor"]}[{h["diff"]}]' for h in r["donors"]) or "-")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
