#!/usr/bin/env python3
"""Journal one tool observation into scratch/data/project.db (table w_close_tool).

The four-unit SDK close lane must record, per tool it leans on, exactly what it ran,
what it expected, what it got, and why that matters - in the database, never in a
side ledger (AGENTS.md: prefer databases over ledgers).

    python3 tools/w_close_journal.py \
        --tool mwcomment.py --severity blocked \
        --cmd "python3 tools/mwcomment.py --ensure build/GF7E01/src/x.o" \
        --input "..." --expected "..." --observed "..." \
        --why "..." --workaround "..." --units fn_8015966C --bytes 575953
"""
from __future__ import annotations

import argparse
import sqlite3
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DB = ROOT / "scratch" / "data" / "project.db"

DDL = """
CREATE TABLE IF NOT EXISTS w_close_tool (
    ts REAL NOT NULL,
    tool TEXT NOT NULL,
    command_exactly_as_run TEXT,
    input TEXT,
    expected TEXT,
    observed TEXT,
    why_it_matters TEXT,
    workaround_you_used TEXT,
    units_blocked TEXT,
    bytes_blocked INTEGER,
    severity TEXT NOT NULL CHECK (severity IN ('blocked','misled','friction','missing'))
)
"""


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--tool", required=True)
    ap.add_argument("--severity", required=True,
                    choices=["blocked", "misled", "friction", "missing"])
    ap.add_argument("--cmd", default=None)
    ap.add_argument("--input", default=None)
    ap.add_argument("--expected", default=None)
    ap.add_argument("--observed", default=None)
    ap.add_argument("--why", default=None)
    ap.add_argument("--workaround", default=None)
    ap.add_argument("--units", default=None)
    ap.add_argument("--bytes", type=int, default=0)
    a = ap.parse_args()
    with sqlite3.connect(DB) as db:
        db.execute(DDL)
        db.execute(
            "INSERT INTO w_close_tool VALUES (?,?,?,?,?,?,?,?,?,?,?)",
            (time.time(), a.tool, a.cmd, a.input, a.expected, a.observed, a.why,
             a.workaround, a.units, a.bytes, a.severity))
    print(f"w_close_tool += {a.tool} [{a.severity}]")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
