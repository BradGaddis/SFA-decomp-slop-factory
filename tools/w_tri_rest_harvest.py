#!/usr/bin/env python3
"""w_tri_rest_harvest.py - score every prior-wave candidate body found on disk against the
open mbg triplet units, so a wave never re-authors a body that already exists.

Prior waves (w_rel10, w_tri3, w_tri_small, w_probe, duph, ...) left candidate sources in
/var/tmp; each file named after a unit is an attempt at that unit.  This compiles every
(name-matching) pair with the triplet recipe and records the score in dis.db, so the
cheapest bodies surface first.

    python3 tools/w_tri_rest_harvest.py --roots /var/tmp --units mbg0:fn_19_8580 ...
    python3 tools/w_tri_rest_harvest.py --report
"""
from __future__ import annotations

import argparse
import sqlite3
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402
import w_tri_rest_try as T  # noqa: E402

DB = Path("/var/tmp/w_tri_rest/dis.db")
MINE = "w_tri_rest"


def schema(con: sqlite3.Connection) -> None:
    con.execute("CREATE TABLE IF NOT EXISTS harvest (unit TEXT, path TEXT, pct REAL, "
                "diffs INTEGER, words INTEGER, rwords INTEGER, reloc INTEGER, "
                "PRIMARY KEY (unit, path))")


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--roots", nargs="*", default=[])
    ap.add_argument("--units", nargs="*", default=[])
    ap.add_argument("--report", action="store_true")
    ap.add_argument("--jobs", type=int, default=3)
    a = ap.parse_args(argv)
    con = sqlite3.connect(DB)
    schema(con)
    if a.report:
        for r in con.execute("SELECT unit, diffs, pct, path FROM harvest "
                             "ORDER BY unit, diffs, pct"):
            print("%-20s %4d %6.2f %s" % r)
        return 0
    names = {}
    for u in a.units:
        names[u.split(":")[1]] = u
    jobs = []
    for root in a.roots:
        for p in Path(root).glob("**/fn_19_*.c"):
            if MINE in str(p):
                continue
            stem = p.stem
            if stem in names:
                jobs.append((names[stem], p))
    print(f"{len(jobs)} (unit, body) pairs")
    uniq = []
    seen = set()
    for unit, p in jobs:
        try:
            key = (unit, p.read_text())
        except OSError:
            continue
        if key in seen:
            continue
        seen.add(key)
        uniq.append((unit, p))
    print(f"{len(uniq)} distinct bodies")

    def job(j):
        unit, p = j
        return unit, p, T.score_one(unit, p, 0)

    with ThreadPoolExecutor(max_workers=a.jobs) as ex:
        for unit, p, r in ex.map(job, uniq):
            if not r.get("ok"):
                print(f"{unit} {p} FAIL {r.get('why')}")
                continue
            con.execute("INSERT OR REPLACE INTO harvest VALUES (?,?,?,?,?,?,?)",
                        (unit, str(p), r["pct"], r["diffs"], r["n"], r["rn"],
                         int(r["rel"])))
            if r["diffs"] <= 2:
                print(f"{unit:20s} diffs={r['diffs']:3d} pct={r['pct']:6.2f} {p}")
    con.commit()
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
