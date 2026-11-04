#!/usr/bin/env python3
"""w_rel10_twins.py - cluster the w_rel10 slice by normalised instruction skeleton.

The project-wide clone index (clone_index.py) compares unmatched units against
*matching templates* and reports zero targets: no open unit has a closed twin.
That is a different question from "do two OPEN units share one body", which is
what a wave with a large slice actually wants - one written source closes both.

Skeletons use sib_census.normalise (immediates, branch displacements and symbol
names masked; opcodes and registers kept).  Registers are kept on purpose: the
allocator is deterministic for the same written routine, so a group that agrees
on register homes is evidence of one source rather than a coincidence.

usage:
    python3 tools/w_rel10_twins.py --build     # fill w_rel10.db tables
    python3 tools/w_rel10_twins.py --report
"""
from __future__ import annotations

import argparse
import hashlib
import sqlite3
import sys
from collections import defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402
import sib_census as S  # noqa: E402

DB = ROOT / "scratch" / "data" / "w_rel10.db"


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--build", action="store_true")
    ap.add_argument("--report", action="store_true")
    ap.add_argument("--level", default="regs", choices=["regs", "shape"])
    ap.add_argument("--min-members", type=int, default=2)
    ap.add_argument("--min-bytes", type=int, default=0)
    ap.add_argument("--show", default="")
    a = ap.parse_args()

    con = sqlite3.connect(DB)
    con.execute("CREATE TABLE IF NOT EXISTS twin (skel TEXT, unit TEXT, module TEXT, "
                "name TEXT, instrs INTEGER, bytes INTEGER, status TEXT, "
                "PRIMARY KEY (skel, unit))")
    con.execute("CREATE TABLE IF NOT EXISTS twin_group (skel TEXT PRIMARY KEY, instrs INTEGER, "
                "n INTEGER, n_open INTEGER, open_bytes INTEGER, members TEXT)")

    rows = con.execute("SELECT unit, module, name, bytes FROM q").fetchall()
    if a.build:
        streams = S.disassemble_all()
        groups: dict[str, list] = defaultdict(list)
        for unit, module, name, nbytes in rows:
            insns = streams.get((module, name))
            if not insns:
                continue
            if a.level == "shape":
                skel = "\n".join(S.normalise(i).split(" ")[0] for i in insns)
            else:
                skel = "\n".join(S.normalise(i) for i in insns)
            key = hashlib.sha1(skel.encode()).hexdigest()[:16]
            groups[key].append((unit, module, name, len(insns), nbytes))
        con.execute("DELETE FROM twin")
        con.execute("DELETE FROM twin_group")
        for key, mem in groups.items():
            con.executemany("INSERT OR REPLACE INTO twin VALUES (?,?,?,?,?,?,?)",
                            [(key, u, mo, n, i, b, "open") for u, mo, n, i, b in mem])
            con.execute("INSERT OR REPLACE INTO twin_group VALUES (?,?,?,?,?,?)",
                        (key, mem[0][3], len(mem), len(mem),
                         sum(m[4] for m in mem),
                         ",".join(m[0] for m in mem)))
        con.commit()

    if a.show:
        for unit, module, name, insns, nbytes in con.execute(
                "SELECT unit,module,name,instrs,bytes FROM twin WHERE skel=? "
                "ORDER BY unit", (a.show,)):
            print(unit, module, name, insns, nbytes)
        return 0

    if a.report:
        total = 0
        n = 0
        for skel, instrs, k, nopen, ob, mem in con.execute(
                "SELECT skel,instrs,n,n_open,open_bytes,members FROM twin_group "
                "WHERE n>=? AND open_bytes>=? ORDER BY open_bytes DESC", (a.min_members, a.min_bytes)):
            total += ob
            n += 1
            print(f"{skel} instrs={instrs} members={k} open_bytes={ob} {mem}")
        print(f"groups={n} bytes_if_one_body_each={total}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
