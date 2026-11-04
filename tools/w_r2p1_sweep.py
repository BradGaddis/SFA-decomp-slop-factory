#!/usr/bin/env python3
"""Full sweeper: every installed compiler x a flag matrix, over the best bodies of a slice.

    python3 tools/w_r2p1_sweep.py --part /tmp/opencode/r2_part1.json --min 88
    python3 tools/w_r2p1_sweep.py --units m8:fn_11_414C4 --all-compilers

Writes winners into scratch/data/w_r2p1.db (table recipe) and prints every body that
reaches 100 % with its section verdict.
"""
from __future__ import annotations

import argparse
import concurrent.futures
import json
import sqlite3
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

import match as M  # noqa: E402
import w_r2p1_harvest as H  # noqa: E402

FLAGSETS = [
    ["-O4,p"],
    ["-O4,p", "-opt", "nopropagation"],
    ["-O4,p", "-opt", "nopeephole"],
    ["-O4,p", "-Cpp_exceptions", "off"],
    ["-O4,p", "-sdata", "8", "-sdata2", "8"],
    ["-O4,s"],
    ["-O3,p"],
    ["-O2,p"],
]


def compilers() -> list[str]:
    return sorted(str(p.parent.relative_to(M.COMPILERS))
                  for p in Path(M.COMPILERS).rglob("mwcceppc.exe"))


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--part", default="/tmp/opencode/r2_part1.json")
    ap.add_argument("--units", default="")
    ap.add_argument("--min", type=float, default=88.0)
    ap.add_argument("--top", type=int, default=2)
    ap.add_argument("--jobs", type=int, default=8)
    ap.add_argument("--all-compilers", action="store_true")
    ap.add_argument("--compilers", default="")
    ap.add_argument("--flagsets", default="")
    a = ap.parse_args(argv)
    conn = H.db()
    if a.units:
        units = [u.strip() for u in a.units.split(",") if u.strip()]
    else:
        units = []
        for unit, in conn.execute("select distinct unit from cand_score"):
            best = conn.execute("select max(pct) from cand_score where unit=? and err=''",
                               (unit,)).fetchone()[0] or 0.0
            if best >= a.min:
                units.append(unit)
    comps = ([c.strip() for c in a.compilers.split(",") if c.strip()]
             or (compilers() if a.all_compilers else ["GC/2.6", "GC/1.3", "GC/1.2.5n", "GC/1.3.2"]))
    jobs = []
    for unit in units:
        for src, sh in conn.execute(
                "select src, sha from cand_score where unit=? and err='' "
                "group by sha order by max(pct) desc limit ?", (unit, a.top)):
            for c in comps:
                for f in (([x.split() for x in a.flagsets.split("|")])
                          if a.flagsets else FLAGSETS):
                    jobs.append((unit, src, sh, c, list(f)))
    print(f"{len(units)} units, {len(jobs)} jobs")
    done = H.run_jobs
    H.run_jobs(conn, jobs, a.jobs)
    rows = conn.execute(
        "select unit, compiler, flags, pct, size, tsize, reloc, secs, src from cand_score "
        "where pct=100 and err='' order by unit").fetchall()
    for r in rows:
        print("EXACT", r)
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
