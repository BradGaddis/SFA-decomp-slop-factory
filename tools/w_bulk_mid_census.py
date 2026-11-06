#!/usr/bin/env python3
"""Difficulty census of the 257-512 B slice, from the retail disassembly.

The band's bodies are not authored one at a time; a wave has to know which *classes* are
mechanically derivable and how big each is. This records, per unit, the facts that decide
which generator applies:

    insn      instruction count (text bytes / 4)
    branches  any branch/call
    calls     bl count
    floats    lfs/stfs/lfd/f* count
    vec       psq_/xsmadd/xxsel/... count
    stores    stw/stb/sth count (a store forest is derivable from the asm alone)
    loads     lwz/lbz/... count
    blocks    number of branch targets (fan-in)

    python3 tools/w_bulk_mid_census.py            # build + print the class table
"""
from __future__ import annotations

import re
import sqlite3
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DB = ROOT / "scratch" / "work" / "w_bulk_mid" / "slice.db"
OBJ = ROOT / "build" / "GF7E01"
OD = ROOT / "build" / "tools" / "binutils" / "powerpc-eabi-objdump"

LINE = re.compile(r"^\s*([0-9a-f]+):\s+([0-9a-f ]+)\t(\S+)\s*(.*)$")
BR = set("""b ba bl bla bc bca bcl bcla beq bne blt bge bgt ble bso bns bun bnu
bdnz bdz bdnzt bdnzf bdzt bdzf beq- bne- bgt- blt- bge- ble- bdnz+ bdz+ bctrl blrl
blr bctr rfi""".split())
CALL = {"bl", "bla", "bctrl", "blrl"}
LOADS = set("""lwz lbz lhz lha lfs lfd lwzu lbzu lhzu lhau lfsu lfdu lmw lwzx lbzx lhzx
lhax lfsx lfdx lwarx lwbrx lwzux lbzux psq_l psq_lu""".split())
STORES = set("""stw stb sth stfs stfd stwu stbu sthu stfsu stfdu stmw stwx stbx sthx
stfsx stfdx stwcx. stwux stbux psq_st psq_stu""".split())


def census(unit: str, module: str):
    obj = OBJ / module / "obj" / f"{unit}.o"
    if not obj.is_file():
        obj = OBJ / "obj" / f"{unit}.o"
    if not obj.is_file():
        return None
    out = subprocess.run([str(OD), "-d", "--section=.text", str(obj)],
                         capture_output=True, text=True).stdout
    insn = br = call = flt = vec = ld = st = 0
    targets = set()
    for line in out.splitlines():
        m = LINE.match(line)
        if not m:
            continue
        op = m.group(3)
        if op.startswith("."):
            continue
        insn += 1
        if op in BR:
            br += 1
        if op in CALL:
            call += 1
        if op.startswith("f") or op.startswith("ps_") or op in LOADS | STORES and op[0] in "lf":
            flt += 1
        if op.startswith(("psq_", "xsm", "xxs", "xsc", "lq", "stq", "ps_")):
            vec += 1
        if op in LOADS:
            ld += 1
        if op in STORES:
            st += 1
        rest = m.group(4)
        if "R_PPC" in rest or rest.split()[0:1] and rest.split()[0].startswith("R_"):
            pass
        t = re.match(r"^([0-9a-f]+)", rest.split(",")[0].strip()) if rest else None
        if t:
            targets.add(t.group(1))
    return insn, br, call, flt, vec, ld, st, len(targets)


def main() -> int:
    conn = sqlite3.connect(DB)
    conn.execute("drop table if exists census")
    conn.execute("""create table census(module text, unit text, bytes int, insn int,
        branches int, calls int, floats int, vec int, loads int, stores int,
        targets int, cls text)""")
    rows = conn.execute("select module,unit,bytes from slice").fetchall()
    for module, unit, nbytes in rows:
        c = census(unit, module)
        if c is None:
            conn.execute("insert into census values(?,?,?,0,0,0,0,0,0,0,0,'no-obj')",
                         (module, unit, nbytes))
            continue
        insn, br, call, flt, vec, ld, st, tg = c
        if br == 0:
            cls = "straight-line"
        elif br == 1 and call == 0:
            cls = "one-branch"
        elif call == 0:
            cls = "no-call"
        elif vec:
            cls = "vec"
        elif flt:
            cls = "float"
        else:
            cls = "call"
        conn.execute("insert into census values(?,?,?,?,?,?,?,?,?,?,?,?)",
                     (module, unit, nbytes, insn, br, call, flt, vec, ld, st, tg, cls))
    conn.commit()
    print(f"{len(rows)} units")
    for r in conn.execute("""select cls, count(*), sum(bytes), round(avg(branches),1),
        round(avg(calls),1), round(avg(loads)), round(avg(stores)), round(avg(targets),1)
        from census group by cls order by 2 desc"""):
        print(f"{r[0]:14s} {r[1]:4d} {r[2]:7d} br={r[3]:5.1f} call={r[4]:5.1f} "
              f"ld={r[5]:5.1f} st={r[6]:5.1f} tg={r[7]:5.1f}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
