#!/usr/bin/env python3
"""Record a tool defect, the reproducer that fails on it, and what was established after.

AGENTS.md keeps no ledger outside git and no markdown inventory, so a fix belongs in the
project database. One row per defect:

    python3 tools/toolfix.py add --defect "tu_decls --score printed EXACT ..." \
        --reproducer scratch/tests/test_tu_decls_verdict.py \
        --before "joined TU: EXACT on 100 B of a 1,816 B cluster" \
        --after "INCOMPLETE, names the unmeasured member and its bytes" \
        --tool tools/tu_decls.py

    python3 tools/toolfix.py list
"""
from __future__ import annotations

import argparse
import sqlite3
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DB = ROOT / "scratch" / "data" / "project.db"

SCHEMA = """create table if not exists toolfix(
    id integer primary key autoincrement,
    defect text not null,
    reproducer text not null,
    before_state text not null,
    after_state text not null,
    tool text not null,
    ts real not null)"""


def conn() -> sqlite3.Connection:
    c = sqlite3.connect(DB)
    c.execute(SCHEMA)
    c.commit()
    return c


def add(defect: str, reproducer: str, before: str, after: str, tool: str) -> int:
    c = conn()
    cur = c.execute(
        "insert into toolfix(defect, reproducer, before_state, after_state, tool, ts) "
        "values (?,?,?,?,?,?)", (defect, reproducer, before, after, tool, time.time()))
    c.commit()
    return int(cur.lastrowid)


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    sub = ap.add_subparsers(dest="cmd", required=True)
    a = sub.add_parser("add")
    a.add_argument("--defect", required=True)
    a.add_argument("--reproducer", required=True)
    a.add_argument("--before", required=True)
    a.add_argument("--after", required=True)
    a.add_argument("--tool", required=True)
    sub.add_parser("list")
    args = ap.parse_args(argv)
    if args.cmd == "add":
        rid = add(args.defect, args.reproducer, args.before, args.after, args.tool)
        print(f"toolfix {rid}")
        return 0
    c = conn()
    for row in c.execute("select id, tool, defect, reproducer from toolfix order by id"):
        print(f"{row[0]:3d}  {row[1]:30s} {row[2][:70]:70s} {row[3]}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
