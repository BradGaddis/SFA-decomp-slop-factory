#!/usr/bin/env python3
"""w_tri_rest_record.py - freeze this wave's measured residuals into dis.db.

The project keeps no prose ledgers, so the outcome of every authored body (first differing
word, its class, size) is written to the wave's SQLite database instead.

    python3 tools/w_tri_rest_record.py --add unit path class note
    python3 tools/w_tri_rest_record.py --report
"""
from __future__ import annotations

import argparse
import sqlite3
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import w_tri_rest_try as T  # noqa: E402

DB = Path("/var/tmp/w_tri_rest/dis.db")


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--add", nargs=4, metavar=("UNIT", "SRC", "CLASS", "NOTE"))
    ap.add_argument("--report", action="store_true")
    a = ap.parse_args(argv)
    con = sqlite3.connect(DB)
    con.execute("CREATE TABLE IF NOT EXISTS residual (unit TEXT PRIMARY KEY, src TEXT, "
                "pct REAL, diffs INTEGER, words INTEGER, rwords INTEGER, "
                "first_diff TEXT, cls TEXT, note TEXT)")
    if a.add:
        unit, src, cls, note = a.add
        r = T.score_one(unit, Path(src), 1)
        if not r.get("ok"):
            print(f"{unit}: FAIL {r.get('why')}")
            return 1
        first = ""
        if r["rows"]:
            i, x, y = r["rows"][0]
            first = f"word {i}: retail `{x}` vs candidate `{y}`"
        con.execute("INSERT OR REPLACE INTO residual VALUES (?,?,?,?,?,?,?,?,?)",
                    (unit, src, r["pct"], r["diffs"], r["n"], r["rn"], first, cls, note))
        con.commit()
        print(f"{unit}: pct={r['pct']:.2f} diffs={r['diffs']} words={r['n']}/{r['rn']} "
              f"{first}")
        return 0
    if a.report:
        for row in con.execute("SELECT unit, pct, diffs, words, rwords, cls, first_diff "
                               "FROM residual ORDER BY diffs"):
            print("%-16s %6.2f%%  %3d  %3d/%-3d  %-26s %s" % (
                row[0], row[1], row[2], row[3], row[4], row[5], row[6]))
        return 0
    ap.print_help()
    return 1


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
