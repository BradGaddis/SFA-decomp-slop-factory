#!/usr/bin/env python3
"""Roll every attempt in `w_small2_recipe` into the one row per unit the ledger asks for.

The wave contract is `w_small2_ledger (unit, bytes, compiler, flags, verdict, residual, ts)`
for every attempt. The sweep writes one row per *recipe* (that is what makes a hit
interpretable), so the ledger is derived from it: best attempt per unit, with the residual a
reader needs to know why it is not closed.

    python3 tools/w_small2_ledger.py
    python3 tools/w_small2_ledger.py --show
"""
from __future__ import annotations

import argparse
import sqlite3
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DB = ROOT / "scratch" / "data" / "project.db"


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--show", action="store_true")
    a = ap.parse_args(argv)
    c = sqlite3.connect(DB, timeout=60)
    rows = c.execute(
        "SELECT unit, compiler, flags, pct, verdict FROM w_small2_recipe "
        "ORDER BY unit, pct DESC, length(flags)").fetchall()
    best: dict[str, tuple] = {}
    for unit, compiler, flags, pct, verdict in rows:
        if unit not in best:
            best[unit] = (compiler, flags, pct, verdict)
    now = time.time()
    landed = 0
    for unit, (compiler, flags, pct, verdict) in best.items():
        module, _, stem = unit.rpartition(":")
        obj = ROOT / "build" / "GF7E01" / ("" if module == "main" else module) / "obj" / f"{stem}.o"
        size = obj.stat().st_size if obj.is_file() else 0
        residual = "" if verdict == "exact" else (
            {"near": "text differs", "sections": "text exact, sections/relocations/symbols differ",
             "nocompile": "does not compile", "nolift": "m2c could not lift"}.get(verdict, verdict))
        # One row per unit is the contract; the sweep and the harvest also write
        # per-candidate rows, so the previous roll-up line for this unit is replaced.
        c.execute("DELETE FROM w_small2_ledger WHERE unit=?", (unit,))
        c.execute("INSERT OR REPLACE INTO w_small2_ledger "
                  "(unit, source, bytes, compiler, flags, verdict, pct, residual, ts) "
                  "VALUES (?,?,?,?,?,?,?,?,?)",
                  (unit, "best", size, compiler, flags, verdict, pct, residual, now))
        landed += 1
    c.commit()
    print(f"ledger: {landed} unit(s)")
    counts = c.execute("SELECT verdict, count(*), sum(bytes) FROM w_small2_ledger "
                       "GROUP BY verdict ORDER BY 2 DESC").fetchall()
    for v, n, b in counts:
        print(f"  {v:10s} {n:5d} unit(s)  {b or 0:>9d} retail byte(s)")
    if a.show:
        for unit, v, pct in c.execute("SELECT unit, verdict, pct FROM w_small2_ledger "
                                      "ORDER BY pct DESC LIMIT 25"):
            print(f"  {pct:6.2f} {v:10s} {unit}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
