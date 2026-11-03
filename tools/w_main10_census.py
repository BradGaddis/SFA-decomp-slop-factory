#!/usr/bin/env python3
"""Shape census over the unmatched units of one module.

The wave needs to know *which* mechanical body shapes are left before it writes a
generator, so this reads every split `.s` (cheap: no compiler) and records a
shape row per unit:

  * instruction counts by class (load, store, fp, branch, call, arith),
  * the number of branch instructions and how far into the body they first appear,
  * the registers used as store bases and load bases,
  * whether the body is `linear` (no branch before the last 5 % of words),
  * whether every store writes a distinct constant offset from one base
    (the field-copy / initializer shape),
  * the size of the largest constant displacement.

Rows go to a sqlite database so the numbers can be queried, never a text file.

    python3 tools/w_main10_census.py --module main --db /var/tmp/w_main10/census.db
"""
from __future__ import annotations

import argparse
import re
import sqlite3
import sys
import time
from collections import Counter
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

DB = ROOT / "scratch" / "data" / "project.db"

INSN = re.compile(r"^/\* [0-9A-Fa-f]{8} [0-9A-Fa-f]{8}\s+([0-9A-Fa-f ]+?)\s*\*/\t(.*)$")
OFF = re.compile(r"(-?0x[0-9A-Fa-f]+|-?\d+)\(r(\d+)\)")

SCHEMA = """
create table if not exists census(
  module text, unit text, text_size int, insn int,
  loads int, stores int, fpops int, calls int, branches int, conds int,
  first_branch int, branch_pos real,
  store_bases text, load_bases text, distinct_store_off int, one_store_base int,
  max_disp int, stmw int, jump_table int, blr int, pcntl int,
  shape text, primary key(module, unit));
"""


def classify(path: Path) -> dict | None:
    try:
        text = path.read_text(errors="replace")
    except OSError:
        return None
    rows = []
    for line in text.splitlines():
        m = INSN.match(line)
        if m:
            rows.append(m.group(2).strip())
    if not rows:
        return None
    loads = stores = fpops = calls = branches = conds = 0
    store_bases: Counter = Counter()
    load_bases: Counter = Counter()
    store_offs: Counter = Counter()
    first_branch = -1
    max_disp = 0
    stmw = jump_table = 0
    blr = pcntl = 0
    for i, ins in enumerate(rows):
        op = ins.split()[0] if ins else ""
        if op.startswith("st") and op not in ("stwu", "stmw"):
            stores += 1
        if op == "stmw":
            stmw += 1
            stores += 1
        if op.startswith("l"):
            loads += 1
        if op.startswith("f") and op not in ("fmr",):
            fpops += 1
        if op in ("bl", "bctrl", "blrl"):
            calls += 1
        if op == "blr":
            blr += 1
        if op in ("b", "bc", "bcl", "blt", "bgt", "beq", "bne", "bge", "ble",
                  "bso", "bns", "bun", "bnu", "bdnz", "bdz"):
            branches += 1
            if first_branch < 0:
                first_branch = i
            if op in ("b", "bc", "bcl") and not ins.endswith("+") and op != "bl ":
                conds += 1
        if op == "bctr" or op == "bctrl":
            jump_table += 1
        if op in ("lwzx", "lbzx", "lhzx"):
            pcntl += 1
        m = OFF.search(ins)
        if m:
            d = int(m.group(1), 0)
            if abs(d) > max_disp:
                max_disp = abs(d)
            if op.startswith("st") and op not in ("stwu", "stmw"):
                store_bases[m.group(2)] += 1
                store_offs[d] += 1
            elif op.startswith("l") and op not in ("lmw",):
                load_bases[m.group(2)] += 1
    n = len(rows)
    pos = (first_branch / n) if first_branch >= 0 and n else 1.0
    linear = first_branch < 0 or first_branch >= n - max(2, n // 12) or (
        first_branch >= n // 2 and branches <= 2)
    shape = []
    shape.append("lin" if linear else "br")
    shape.append(f"c{calls}" if calls else "c0")
    if jump_table:
        shape.append("jt")
    if stores and len(store_offs) >= max(3, stores // 2) and len(store_bases) == 1:
        shape.append("fill")
    if pcntl:
        shape.append("pt")
    return {
        "insn": n, "loads": loads, "stores": stores, "fpops": fpops,
        "calls": calls, "branches": branches, "conds": conds,
        "first_branch": first_branch, "branch_pos": pos,
        "store_bases": ",".join(sorted(store_bases)), "load_bases": ",".join(sorted(load_bases)),
        "distinct_store_off": len(store_offs), "one_store_base": 1 if len(store_bases) == 1 else 0,
        "max_disp": max_disp, "stmw": stmw, "jump_table": jump_table,
        "blr": blr, "pcntl": pcntl, "shape": "+".join(shape),
    }


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--module", default="main")
    ap.add_argument("--db", default="/var/tmp/w_main10/census.db")
    a = ap.parse_args(argv)
    conn = sqlite3.connect(DB)
    units = conn.execute(
        "select name, text_size from unit where module=? and status!='matched'",
        (a.module,)).fetchall()
    conn.close()
    conn = sqlite3.connect(a.db)
    conn.executescript(SCHEMA)
    now = time.time()
    got = 0
    for name, size in units:
        p = ROOT / "build" / "GF7E01" / "asm" / f"{name}.s"
        if not p.is_file():
            continue
        c = classify(p)
        if not c:
            continue
        conn.execute(
            "insert or replace into census values (?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)",
            (a.module, name, size, c["insn"], c["loads"], c["stores"], c["fpops"],
             c["calls"], c["branches"], c["conds"], c["first_branch"], c["branch_pos"],
             c["store_bases"], c["load_bases"], c["distinct_store_off"],
             c["one_store_base"], c["max_disp"], c["stmw"], c["jump_table"],
             c["blr"], c["pcntl"], c["shape"]))
        got += 1
    conn.commit()
    print(f"{got} units censused in {time.time()-now:.1f}s -> {a.db}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
