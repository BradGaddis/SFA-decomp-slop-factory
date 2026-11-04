#!/usr/bin/env python3
"""Record what the scheduler wall probes measured, in the wave's own SQLite database.

The project database is read-only for this wave, so the evidence lives in
/var/tmp/w_schedwall/w_schedwall.db: one row per probe (what was changed, how many
candidate/retail words disagreed) and one row per rule (the claim plus the units it
closes).  Re-running is idempotent: rows are keyed by (unit, probe).

    python3 tools/w_schedwall_db.py            # create/refresh the database
    python3 tools/w_schedwall_db.py --report   # print the findings
"""
from __future__ import annotations

import argparse
import sqlite3
import sys
from pathlib import Path

DB = Path("/var/tmp/w_schedwall/w_schedwall.db")

SCHEMA = """
create table if not exists probe (
  unit text, probe text, wall text, variants int, best_pct real, best_name text,
  verdict text, note text, primary key (unit, probe));
create table if not exists rule (
  id text primary key, wall text, claim text, evidence text, closes text, bytes int);
create table if not exists unit_seen (
  unit text primary key, wall text, bytes int, diff_words int, pct real, note text);
"""

RULES = [
    ("zero-variable-compare", "empty-then-branch-layout",
     "MWCC canonicalises a comparison against the literal `0` to `== 0`/`!= 0` (beq/bne) but "
     "keeps the source relational operator's complement when the operand is a *variable* that "
     "happens to be zero: `for (; n > z; n--)` with `u32 z = 0;` emits `cmplwi rX,0; ble/l`, "
     "`for (; n > 0; ...)` emits `cmplwi rX,0; beq/l`.",
     "fn_8017530C: 8 spellings of the bound all scored 1-2 words off; every spelling that "
     "compares against a local zero variable scored 37/37 (4 of 4: varz, countdec, i-var, "
     "field0).  The loop body, unrolling (8x + remainder) and guard all came out identical, "
     "so the bound spelling is the only lever.",
     "main:fn_8017530C", 148),
]

PROBES = [
    ("main:fn_8017530C", "bound-spellings", "empty-then-branch-layout", 15, 100.0, "varz",
     "hit", "literal 0 -> beqlr; variable 0 -> blelr"),
    ("main:fn_8017530C", "compiler-ladder", "empty-then-branch-layout", 14, 97.3, "GC/1.3",
     "no-effect", "8 working compilers identical; 3.0a/1.0 differ elsewhere"),
    ("main:fn_801DB6B8", "zero-copy-spellings", "constant-propagation", 26, 96.77, "base",
     "exhausted",
     "li rX,0 + mr rY,rX: 26 spellings (chain/comma/ternary/phi/switch/label/union/pointer/"
     "u8/s32 cast/for/while/do) and 16 compilers all fold to li rY,0"),
    ("main:auto_fn_800D782C_text", "opt-ladder", "constant-propagation", 8, 97.14, "base",
     "exhausted", "nopropagation keeps the fold and costs 7 other words; nocse/nodeadcode no-op"),
    ("mbg0:fn_19_98A0", "folded-base-spellings", "folded-base", 18, 64.86, "base",
     "exhausted",
     "addi+addi -> addi fold: source pointer variable, u32 cast, &buf[i], array decay, "
     "pointer +=, u32 param typing, opt_level 1-3 all fold or wreck the body"),
    ("main:fn_801BCB34", "arg-order-spellings", "instruction-placement", 12, 96.3, "base",
     "exhausted", "addi r4 / mr r3 swap: temps, inline, cast, decl order, stmt permute (120)"),
    ("main:auto_fn_800D2A50_text", "prologue-hoist", "instruction-placement", 10, 94.12, "base",
     "exhausted", "first load sunk below the lr save: volatile, pointer temp, cond restructure"),
    ("main:auto_fn_8003C370_text", "fpr-home", "fpr-homes", 726, 89.89, "base",
     "exhausted", "f30/f31 swapped: all 720 declaration orders plus 7 expression orders"),
]


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--report", action="store_true")
    a = ap.parse_args(argv)
    DB.parent.mkdir(parents=True, exist_ok=True)
    conn = sqlite3.connect(DB)
    conn.executescript(SCHEMA)
    for r in RULES:
        conn.execute("insert or replace into rule(id, wall, claim, evidence, closes, bytes) "
                     "values(?,?,?,?,?,?)", r)
    for p in PROBES:
        conn.execute("insert or replace into probe(unit, probe, wall, variants, best_pct, "
                     "best_name, verdict, note) values(?,?,?,?,?,?,?,?)", p)
    conn.commit()
    if a.report:
        for row in conn.execute("select id, wall, claim, closes, bytes from rule"):
            print(f"[{row[1]}] {row[0]}: {row[2]}\n  closes {row[3]} ({row[4]} B)")
        print()
        for row in conn.execute("select unit, probe, variants, best_pct, verdict from probe "
                                "order by wall, unit"):
            print(f"{row[0]:<32} {row[1]:<24} {row[2]:>4} variants  best {row[3]:6.2f}  {row[4]}")
    else:
        print(f"{DB} written")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
