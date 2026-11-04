#!/usr/bin/env python3
"""Record w_slice10x measurements in scratch/data/project.db.

A wave that measures 90 bodies and leaves the numbers in a shell transcript makes the
next wave pay for them again. One row per unit: best percentage, the words that differ,
the class of the remaining difference, and where the source lives.

    python3 tools/w_s10x_record.py /var/tmp/w_s10x/results.json
"""
from __future__ import annotations

import json
import sqlite3
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DB = ROOT / "scratch" / "data" / "project.db"

SCHEMA = """
create table if not exists w_s10x_measure (
  unit text, ts real, pct real, words_off int, size_match int, reloc_ok int,
  compiler text, flags text, cls text, note text, src text,
  primary key (unit, pct, words_off, ts));
"""


def main() -> int:
    rows = json.loads(Path(sys.argv[1]).read_text())
    conn = sqlite3.connect(DB)
    conn.executescript(SCHEMA)
    ts = time.time()
    for r in rows:
        conn.execute("insert or replace into w_s10x_measure values (?,?,?,?,?,?,?,?,?,?,?)",
                     (r["unit"], ts, r.get("pct"), r.get("words_off"),
                      int(bool(r.get("size_match"))), int(bool(r.get("reloc_ok"))),
                      r.get("compiler"), r.get("flags"), r.get("cls"), r.get("note"),
                      r.get("src")))
    conn.commit()
    n = conn.execute("select count(*) from w_s10x_measure").fetchone()[0]
    print(f"recorded {len(rows)} rows, table now {n}")
    for u, p, w, c in conn.execute(
            "select unit, pct, words_off, cls from w_s10x_measure order by pct desc limit 12"):
        print(f"  {u:<28}{p:>7.2f}% off={w}  {c}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
