#!/usr/bin/env python3
"""Find twin units: open units whose retail .text is the same opcode skeleton.

The band has no exact duplicates left (`open_text_family` covers those), but a family of
functions that differ only in immediates and symbol targets still shares ONE body: the
shipped source is the same function with different constants. Authoring one body and
re-instantiating it per member is the only lever in this slice that pays more than 1 unit
per body, so it is measured first.

Three skeleton levels, weakest last:

    op     opcode sequence only (mnemonics) - bodies differ only in operands
    imm    opcode + register fields, immediates masked - bodies differ only in constants
    word   exact words (same as open_text_family)

    python3 tools/w_bulk_mid_twin.py            # build tables + print largest groups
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

# opcode -> (name, rD bit, rA bit, imm-mask) is overkill; dtk objects disassemble cleanly and
# the mnemonic alone plus the operand *shape* is enough to cluster.
LINE = re.compile(r"^\s*([0-9a-f]+):\s+([0-9a-f ]+)\t(\S+)\s*(.*)$")


def disasm(unit: str, module: str) -> list[tuple[str, str]]:
    obj = OBJ / module / "obj" / f"{unit}.o"
    if not obj.is_file():
        obj = OBJ / "obj" / f"{unit}.o"
    if not obj.is_file():
        return []
    out = subprocess.run([str(OD), "-d", "--section=.text", str(obj)],
                         capture_output=True, text=True).stdout
    rows = []
    for line in out.splitlines():
        m = LINE.match(line)
        if not m:
            continue
        rows.append((m.group(3), m.group(4)))
    return rows


def op_key(rows):
    return " ".join(r[0] for r in rows)


def imm_key(rows):
    # keep mnemonic and the top-level operand *shape*: number of operands and which are
    # registers vs memory operands with a displacement.
    parts = []
    for op, rest in rows:
        shape = []
        for a in rest.split(","):
            a = a.strip()
            if not a:
                continue
            if re.fullmatch(r"[rf]\d+|cr\d", a):
                shape.append("R")
            elif re.fullmatch(r"-?0x[0-9a-f]+|-?\d+", a):
                shape.append("I")
            elif re.match(r"^-?(0x[0-9a-f]+|\d+)\(", a):
                shape.append("M")
            else:
                shape.append("S")
        parts.append(op + ":" + ",".join(shape))
    return " ".join(parts)


def main() -> int:
    conn = sqlite3.connect(DB)
    conn.execute("drop table if exists twin")
    conn.execute("create table twin(skel text, level text, module text, unit text)")
    conn.execute("drop table if exists twin_group")
    conn.execute("""create table twin_group(level text, skel text, units int, bytes int,
        modules text, members text)""")
    rows = conn.execute("select module,unit,bytes from slice").fetchall()
    seen = 0
    for module, unit, nbytes in rows:
        d = disasm(unit, module)
        if not d:
            continue
        seen += 1
        conn.execute("insert into twin values(?,?,?,?)", (op_key(d), "op", module, unit))
        conn.execute("insert into twin values(?,?,?,?)", (imm_key(d), "imm", module, unit))
    for lvl in ("op", "imm"):
        conn.execute("""insert into twin_group
            select level, skel, count(*), 0, group_concat(distinct module),
                   group_concat(module||':'||unit)
            from twin where level=? group by skel having count(*)>1""", (lvl,))
    # attach byte totals
    conn.execute("""update twin_group set bytes=(select sum(bytes) from twin t
        join slice s on s.module=t.module and s.unit=t.unit
        where t.level=twin_group.level and t.skel=twin_group.skel)""")
    conn.commit()
    print(f"{seen}/{len(rows)} units disassembled")
    for lvl in ("op", "imm"):
        n, g, u = conn.execute(
            "select count(*), count(distinct skel), sum(units) from twin_group where level=?",
            (lvl,)).fetchone()
        print(f"{lvl:4s}: {n} groups covering {u} units")
    print("\nlargest imm groups:")
    for r in conn.execute("""select units, bytes, modules, substr(members,1,110)
        from twin_group where level='imm' order by units desc limit 15"""):
        print(f"  {r[0]:3d} {r[1]:6d} {r[2][:22]:22s} {r[3]}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
