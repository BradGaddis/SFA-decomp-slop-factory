#!/usr/bin/env python3
"""Shape survey for the assigned slice: instruction count, calls, branches, float use.

Writes `w_r2p3_shape` so the work can be ordered by difficulty rather than by size alone:
a straight-line leaf with no branches is mechanical to write, a 200-instruction body with
20 calls is not.

    python3 tools/w_r2p3_survey.py
    python3 tools/w_r2p3_survey.py --top 20
"""
from __future__ import annotations

import argparse
import re
import sqlite3
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]


def _bt(conn):
    """A shared project database has several writers; a busy writer must wait, not fail."""
    conn.execute("PRAGMA busy_timeout=600000")
    return conn
DB = ROOT / "scratch" / "data" / "project.db"

SCHEMA = """
CREATE TABLE IF NOT EXISTS w_r2p3_shape (
    unit TEXT PRIMARY KEY, insns INTEGER, calls INTEGER, branches INTEGER,
    loads INTEGER, floats INTEGER, jmptbl INTEGER, ts REAL
)
"""

LINE = re.compile(r"/\* [0-9A-F]{8} [0-9A-F]{8}\s+([0-9A-F]{2} [0-9A-F]{2} [0-9A-F]{2} [0-9A-F]{2}) \*/\t(\S+)(.*)")


def asm_path(module: str, stem: str) -> Path:
    base = ROOT / "build" / "GF7E01"
    return (base / "asm" / f"{stem}.s") if module == "main" else (base / module / "asm" / f"{stem}.s")


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--top", type=int, default=0)
    a = ap.parse_args(argv)
    conn = sqlite3.connect(DB, timeout=600)
    _bt(conn)
    conn.execute(SCHEMA)
    rows = list(conn.execute("SELECT unit, module, stem FROM w_r2p3_unit"))
    out = []
    now = time.time()
    for unit, module, stem in rows:
        p = asm_path(module, stem)
        if not p.is_file():
            out.append((unit, 0, 0, 0, 0, 0, 0, now))
            continue
        n = calls = br = ld = fl = jm = 0
        for line in p.read_text(errors="replace").splitlines():
            m = LINE.search(line)
            if not m:
                continue
            op = m.group(2)
            n += 1
            if op in ("bl", "bctrl", "blrl"):
                calls += 1
            elif op.startswith("b"):
                br += 1
            if op in ("lwz", "lbz", "lhz", "lfs", "lfd", "lha", "lmw"):
                ld += 1
            if op.startswith("f") and op not in ("fmr",):
                fl += 1
            if op in ("bctr", "bctrl") or "mtctr" in op:
                jm += 1
        out.append((unit, n, calls, br, ld, fl, jm, now))
    conn.executemany(
        "INSERT OR REPLACE INTO w_r2p3_shape VALUES (?,?,?,?,?,?,?,?)", out)
    conn.commit()
    print(f"surveyed {len(out)} units")
    if a.top:
        for r in conn.execute(
                "SELECT s.unit, u.bytes, s.insns, s.calls, s.branches, s.loads, s.floats "
                "FROM w_r2p3_shape s JOIN w_r2p3_unit u ON u.unit=s.unit "
                "ORDER BY s.insns LIMIT ?", (a.top,)):
            print(r)
    conn.close()
    return 0


if __name__ == "__main__":
    raise SystemExit(main(__import__("sys").argv[1:]))
