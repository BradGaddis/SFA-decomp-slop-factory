#!/usr/bin/env python3
"""w_part2_shape: fill per-unit shape stats so the queue can be ordered by cost.

For each unit in the slice: instruction count, call count, branch count, whether
the retail object owns extab, and the number of distinct relocations. Written to
w_part2_unit; `--list` prints the cheapest pending units (fewest calls, smallest).

    python3 tools/w_part2_shape.py
    python3 tools/w_part2_shape.py --list 40 --max-insn 40 --max-calls 1
"""
from __future__ import annotations

import argparse
import re
import sqlite3
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

import match as M  # noqa: E402

DB = ROOT / "scratch" / "data" / "project.db"
INSN = re.compile(r"^/\* [0-9A-Fa-f]+ [0-9A-Fa-f]+ +[0-9A-Fa-f ]+\*/\t(\S+)")


def shape(module: str, stem: str) -> dict:
    try:
        paths = M.unit_paths(module, stem)
    except Exception:
        return {}
    asm = Path(paths["asm"])
    if not asm.is_file():
        return {}
    ninsn = ncalls = nbranch = nloads = 0
    for line in asm.read_text(errors="replace").splitlines():
        m = INSN.match(line)
        if not m:
            continue
        op = m.group(1)
        ninsn += 1
        if op == "bl":
            ncalls += 1
        elif op in ("b", "beq", "bne", "bge", "ble", "bgt", "blt", "bso", "bns",
                    "bne-", "beq-", "bdnz", "bdnz+", "bne+", "bdnzt", "bdnzf"):
            nbranch += 1
        elif op.startswith(("lwz", "lbz", "lhz", "lfs", "lfd", "lha", "lmw")):
            nloads += 1
    retail = Path(paths["retail"])
    secs = M.section_bytes(retail) if retail.is_file() else {}
    extab = int(any(k.startswith((".extab", "extab")) and v for k, v in secs.items()))
    nreloc = len(M.reloc_list(retail)) if retail.is_file() else 0
    return {"ninsn": ninsn, "ncalls": ncalls, "nbranch": nbranch,
            "nloads": nloads, "extab": extab, "nreloc": nreloc}


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--list", type=int, default=0)
    ap.add_argument("--max-insn", type=int, default=0)
    ap.add_argument("--max-calls", type=int, default=-1)
    ap.add_argument("--max-reloc", type=int, default=-1)
    args = ap.parse_args(argv)
    conn = sqlite3.connect(DB)
    for col, ty in (("ninsn", "INTEGER"), ("ncalls", "INTEGER"), ("nbranch", "INTEGER"),
                    ("nloads", "INTEGER"), ("extab", "INTEGER"), ("nreloc", "INTEGER")):
        have = [r[1] for r in conn.execute("pragma table_info(w_part2_unit)")]
        if col not in have:
            conn.execute(f"ALTER TABLE w_part2_unit ADD COLUMN {col} {ty}")
    conn.commit()
    rows = conn.execute("SELECT unit, module, stem FROM w_part2_unit").fetchall()
    for unit, module, stem in rows:
        s = shape(module, stem)
        if not s:
            continue
        conn.execute("UPDATE w_part2_unit SET ninsn=?, ncalls=?, nbranch=?, nloads=?,"
                     " extab=?, nreloc=? WHERE unit=?",
                     (s["ninsn"], s["ncalls"], s["nbranch"], s["nloads"],
                      s["extab"], s["nreloc"], unit))
    conn.commit()
    if args.list:
        q = ("SELECT unit, text_size, ninsn, ncalls, nreloc FROM w_part2_unit"
             " WHERE status!='exact'")
        if args.max_insn:
            q += f" AND ninsn<={args.max_insn}"
        if args.max_calls >= 0:
            q += f" AND ncalls<={args.max_calls}"
        if args.max_reloc >= 0:
            q += f" AND nreloc<={args.max_reloc}"
        q += " ORDER BY text_size ASC, ninsn ASC"
        for unit, size, ninsn, ncalls, nreloc in conn.execute(q).fetchmany(args.list):
            print(f"{size:6d}B {ninsn:4d}i {ncalls:2d}c {nreloc:2d}r  {unit}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
