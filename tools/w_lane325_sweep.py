#!/usr/bin/env python3
"""lane325 sweep: measure every claimed unit's best stored body through the INSTALL
post chain under a small recipe grid, and record the best cell in the project DB.

Why a tool: a lane opening needs the *install* measurement (post='all') for every
unit before deciding what to work on. Doing that one MCP call at a time hides the
+7..+10 seq that the registered post chain contributes, which is where closers hide.

  python3 tools/w_lane325_sweep.py --lane lane325 --top 2
  python3 tools/w_lane325_sweep.py --lane lane325 --unit m2:fn_6_96C
"""
from __future__ import annotations

import argparse
import json
import sqlite3
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import body_sweep  # noqa: E402

DB = ROOT / "scratch/data/project.db"

RECIPES = [
    ("GC/2.6", "-O4,p"),
    ("GC/1.3", "-O4,p -sdata 0 -sdata2 0"),
    ("GC/1.3.2", "-O4,p -opt nocse -sdata 0 -sdata2 0"),
    ("GC/2.6", "-O4,s -sdata 0 -sdata2 0"),
    # C++ units: an m2c body with `extern "C"` only compiles with exceptions on, and that
    # flag also decides whether retail's extab bytes are reproduced at all.
    ("GC/2.6", "-O4,p -Cpp_exceptions on"),
    ("GC/1.3", "-O4,p -sdata 0 -sdata2 0 -Cpp_exceptions on"),
]


def ensure(con: sqlite3.Connection) -> None:
    con.execute(
        """CREATE TABLE IF NOT EXISTS lane_sweep (
               unit TEXT NOT NULL,
               sha1 TEXT NOT NULL DEFAULT '',
               src TEXT NOT NULL,
               compiler TEXT NOT NULL,
               flags TEXT NOT NULL,
               post TEXT NOT NULL,
               size_cand INTEGER,
               size_retail INTEGER,
               size_equal INTEGER,
               seq_exact REAL,
               folded_exact REAL,
               first_off TEXT,
               retail_insn TEXT,
               cand_insn TEXT,
               ts REAL NOT NULL,
               PRIMARY KEY (unit, compiler, flags, post)
           )"""
    )


def best_body(con: sqlite3.Connection, unit: str) -> tuple[str, str, str] | None:
    rows = con.execute(
        """SELECT path, compiler, flags FROM candidate
           WHERE unit=? AND path IS NOT NULL
           ORDER BY coalesce(seq_exact,-1) DESC, ts DESC LIMIT 12""",
        (unit,),
    ).fetchall()
    for row in rows:
        path = ROOT / row[0]
        if path.exists():
            return str(path), row[1] or "", row[2] or ""
    # The wave body directories are pruned; fall back to whatever copy survives on disk
    # (corpus waves, brief cache, a previous lane's handoff) for the same unit stem.
    module, _, name = unit.partition(":")
    stem = name
    cands: list[Path] = []
    for pat in (f"scratch/cand/*/{module}/{stem}*",
                f"scratch/work/w_brief/{stem}/{stem}*",
                f"scratch/work/w_lane*/{module}_{stem}*",
                f"scratch/work/w_lane*/{stem}*"):
        cands.extend(ROOT.glob(pat))
    cands = [p for p in cands if p.is_file() and p.suffix in (".c", ".cp")]
    if not cands:
        return None
    cands.sort(key=lambda p: p.stat().st_mtime, reverse=True)
    return str(cands[0]), "", ""


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--lane", default="lane325")
    ap.add_argument("--unit", action="append")
    ap.add_argument("--top", type=int, default=3)
    ap.add_argument("--jobs", type=int, default=6)
    args = ap.parse_args(argv)

    con = sqlite3.connect(DB, timeout=30)
    ensure(con)
    if args.unit:
        units = args.unit
    else:
        units = [r[0] for r in con.execute(
            "SELECT unit FROM lane_claim WHERE lane=? ORDER BY unit", (args.lane,))]

    import time

    for unit in units:
        got = best_body(con, unit)
        if not got:
            print(f"SKIP {unit}: no stored body")
            continue
        src, _c, _f = got
        try:
            res = body_sweep.sweep(
                unit=unit,
                src=[src],
                compilers=",".join(sorted({r[0] for r in RECIPES})),                flags=[" ".join(r[1].split()) for r in RECIPES],
                post="all",
                jobs=args.jobs,
            )
        except Exception as exc:  # noqa: BLE001
            print(f"ERR  {unit}: {exc}")
            continue
        rows = list(res.get("results") or [])
        rows = sorted(rows, key=lambda r: (-(r.get("seq_exact") or 0)))
        for r in rows[: args.top]:
            fs = r.get("first_structural") or {}
            con.execute(
                "INSERT OR REPLACE INTO lane_sweep VALUES (?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)",
                (unit, r.get("sha1") or "", r.get("src") or src,
                 r.get("compiler") or "", " ".join(r.get("flags") or []), "all",
                 (r.get("size") or {}).get("cand"), (r.get("size") or {}).get("retail"),
                 1 if r.get("size_equal") else 0,
                 r.get("seq_exact"), r.get("folded_exact"),
                 fs.get("off"), fs.get("retail"), fs.get("cand"), time.time()),
            )
        con.commit()
        if rows:
            b = rows[0]
            print(f"BEST {unit:42s} {b.get('compiler'):<9s} {b.get('seq_exact'):6.2f} seq "
                  f"{b.get('folded_exact'):6.2f} fold size={(b.get('size') or {}).get('cand')}"
                  f"/{(b.get('size') or {}).get('retail')}")
        else:
            print(f"NONE {unit}")
    con.close()
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
