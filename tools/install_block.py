#!/usr/bin/env python3
"""Units that must not be submitted for install until a LINK-level cause is fixed.

WHY THIS EXISTS
---------------
The install gate's last step is the real link (`mwldeppc.exe ... -o build/GF7E01/main.elf`).
A unit can pass every object-level check - .text equal, sections equal, relocations equal,
symbols equal - and still make the LINK fail, because equality to retail's object is not the
same as being linkable next to the rest of the tree:

  * multiply-defined: `main:OS` defines `__OSVersion`, which `auto_09_80385120_sdata.o`
    already owns, and defines `__OSDBINTEND` twice inside itself;
  * undefined compiler-private symbol: `main:OSContext` is referenced as `@74_80262EC4` by
    `__OSContextInit` in `OSContext.o`, but the pool/jumptable label the compiler emitted for
    it is numbered differently, so the link cannot resolve it.

Each such unit used to be resubmitted every wave: the batch verified, the link segfaulted or
errored, the whole batch rolled back, and the wave spent its budget on a unit that cannot land.
That is a check in the wrong place - the failure belongs at the SUBMIT, where it costs one
lookup, not at the link, where it costs a full rebuild.

WHAT THIS IS
------------
A ledger row per blocked unit, with the cause. `blocked()` is what a wave script consults
before submitting, exactly like the provenance filter.

    python3 tools/install_block.py add main:OS --reason "multiply-defined __OSVersion (owned by auto_09_80385120_sdata.o) and __OSDBINTEND twice in OS.o"
    python3 tools/install_block.py list
    python3 tools/install_block.py clear main:OS        # after the cause is fixed

The table lives in scratch/data/project.db (`install_block`), which is the same database the
unit/lane/claim tools use, so a unit cannot be blocked in one place and submitted from another.
"""
from __future__ import annotations

import argparse
import sqlite3
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
DB = ROOT / "scratch" / "data" / "project.db"

SCHEMA = """
CREATE TABLE IF NOT EXISTS install_block (
    unit   TEXT PRIMARY KEY,
    reason TEXT NOT NULL,
    ts     REAL NOT NULL
)
"""


def connect() -> sqlite3.Connection:
    con = sqlite3.connect(DB)
    con.execute(SCHEMA)
    return con


def blocked() -> dict[str, str]:
    """{unit: reason} for every unit that must not be submitted for install."""
    if not DB.exists():
        return {}
    con = sqlite3.connect(f"file:{DB}?mode=ro", uri=True)
    try:
        return {u: r for u, r in con.execute("SELECT unit, reason FROM install_block")}
    except sqlite3.OperationalError:
        return {}
    finally:
        con.close()


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser(description=__doc__)
    sub = ap.add_subparsers(dest="cmd", required=True)
    add = sub.add_parser("add", help="block a unit from install")
    add.add_argument("unit")
    add.add_argument("--reason", required=True)
    sub.add_parser("list", help="show the blocked units")
    clr = sub.add_parser("clear", help="unblock a unit once its cause is fixed")
    clr.add_argument("unit")
    args = ap.parse_args(argv)

    if args.cmd == "add":
        con = connect()
        con.execute("INSERT OR REPLACE INTO install_block(unit, reason, ts) VALUES(?,?,?)",
                    (args.unit, args.reason, time.time()))
        con.commit()
        con.close()
        print(f"install_block: {args.unit} blocked - {args.reason}")
        return 0
    if args.cmd == "list":
        rows = blocked()
        for unit, reason in sorted(rows.items()):
            print(f"{unit}: {reason}")
        print(f"\n{len(rows)} unit(s) blocked from install")
        return 0
    con = connect()
    cur = con.execute("DELETE FROM install_block WHERE unit = ?", (args.unit,))
    con.commit()
    con.close()
    print(f"install_block: {args.unit} " + ("cleared" if cur.rowcount else "was not blocked"))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
