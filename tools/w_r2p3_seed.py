#!/usr/bin/env python3
"""Seed the w_r2p3 work table from the assigned slice.

Reads /tmp/opencode/r2_part3.json, joins sizes and prior measurements from the shared
project database, and writes one row per unit to `w_r2p3_unit` so that every later step
can be ordered by size without re-reading the slice file.

    python3 tools/w_r2p3_seed.py            # (re)build the table
    python3 tools/w_r2p3_seed.py --list 20  # smallest 20 rows
"""
from __future__ import annotations

import argparse
import json
import sqlite3
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]


def _bt(conn):
    """A shared project database has several writers; a busy writer must wait, not fail."""
    conn.execute("PRAGMA busy_timeout=600000")
    return conn
DB = ROOT / "scratch" / "data" / "project.db"
SLICE = Path("/tmp/opencode/r2_part3.json")

SCHEMA = """
CREATE TABLE IF NOT EXISTS w_r2p3_unit (
    unit TEXT PRIMARY KEY,
    module TEXT NOT NULL,
    stem TEXT NOT NULL,
    bytes INTEGER NOT NULL,
    ord INTEGER,
    status TEXT DEFAULT 'todo',
    family TEXT,
    prior_src TEXT,
    prior_pct REAL,
    prior_compiler TEXT,
    prior_flags TEXT,
    best_pct REAL,
    best_src TEXT,
    best_compiler TEXT,
    best_flags TEXT,
    note TEXT,
    ts REAL
)
"""


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--list", type=int, default=0)
    a = ap.parse_args(argv)
    units = json.loads(SLICE.read_text())["units"]
    conn = sqlite3.connect(DB, timeout=600)
    _bt(conn)
    conn.execute(SCHEMA)
    sizes = {f"{m}:{u}": b for m, u, b in
             conn.execute("SELECT module, unit, bytes FROM wall_atlas_unit")}
    prior = {}
    for m, u, p, src, comp, fl in conn.execute(
            "SELECT module, unit, best_pct, best_src, best_compiler, best_flags "
            "FROM wall_atlas_unit"):
        prior[f"{m}:{u}"] = (p, src, comp, fl)
    now = time.time()
    conn.execute("DELETE FROM w_r2p3_unit")
    rows = []
    for unit in units:
        module, _, stem = unit.partition(":")
        b = sizes.get(unit)
        if b is None:
            b = 0
        p, src, comp, fl = prior.get(unit, (None, None, None, None))
        rows.append((unit, module, stem, b, p, src, comp, fl, now))
    conn.executemany(
        "INSERT OR REPLACE INTO w_r2p3_unit"
        "(unit,module,stem,bytes,prior_pct,prior_src,prior_compiler,prior_flags,ts)"
        " VALUES (?,?,?,?,?,?,?,?,?)", rows)
    # size-ascending ordinal; unknown sizes last
    order = sorted(rows, key=lambda r: (r[3] == 0, r[3], r[0]))
    conn.executemany("UPDATE w_r2p3_unit SET ord=? WHERE unit=?",
                     [(i, r[0]) for i, r in enumerate(order)])
    conn.commit()
    total = conn.execute("SELECT sum(bytes) FROM w_r2p3_unit").fetchone()[0]
    print(f"seeded {len(rows)} units, {total} B")
    if a.list:
        for r in conn.execute(
                "SELECT ord, unit, bytes, prior_pct FROM w_r2p3_unit "
                "ORDER BY ord LIMIT ?", (a.list,)):
            print(r)
    conn.close()
    return 0


if __name__ == "__main__":
    raise SystemExit(main(__import__("sys").argv[1:]))
