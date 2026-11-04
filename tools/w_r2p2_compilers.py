#!/usr/bin/env python3
"""w_r2p2_compilers: re-measure the closest r2-part2 units against every GC build.

The project's ladder only knows five builds, but `build/tools/compilers/GC` ships
25 (1.0 .. 3.9.3). A file compiled by an older Metrowerks emits the micro-shapes
the newer ones optimise away - a dead callee-save, a register copy of a known
constant - so a unit that sits one or two words short under every ladder entry is
exactly the unit worth 25 more compiles.

Reads the closest units from w_r2p2_unit, keeps each unit's best bodies from
w_r2p2_score, and records every measurement in w_r2p2_score under compiler
'GC/<version>' so a hit is a plain submit.

    python3 tools/w_r2p2_compilers.py --min-pct 75 --cap 3 --jobs 4
"""
from __future__ import annotations

import argparse
import sqlite3
import sys
import time
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

import w_r2p2_lane as L  # noqa: E402
import w_r2p2_try as T  # noqa: E402

VERSIONS = ("1.0 1.1 1.1p1 1.2.5 1.2.5n 1.3 1.3.2 1.3.2r 2.0 2.0p1 2.5 2.6 "
            "2.7 3.0a3 3.0a3.2 3.0a3.3 3.0a3.4 3.0a3p1 3.0a5 3.0a5.2 "
            "3.5 3.5b140 3.7 3.8.1 3.9.3").split()


def one(unit: str, cap: int) -> dict:
    mw, flags = L.recipe(unit)
    bodies = L.unit_candidates(unit, cap)
    best = None
    for sha, path in bodies:
        for v in VERSIONS:
            comp = f"GC/{v}"
            r = T.fast_score(unit, path, comp, flags)
            pct = r.get("pct")
            if pct is None:
                continue
            exact = 0
            if (pct or 0) >= 100.0:
                full = L.measure_full(unit, path, comp, flags)
                exact = 1 if (full and full.get("exact")) else 0
            with L._LOCK:
                L.tconn().execute(
                    "INSERT OR REPLACE INTO w_r2p2_score"
                    " (unit,src,sha,compiler,flags,pct,exact,sections,ts)"
                    " VALUES (?,?,?,?,?,?,?,?,?)",
                    (unit, path, sha, comp, " ".join(flags), pct, exact,
                     "all" if exact else "", time.time()))
                L.tconn().commit()
            row = {"unit": unit, "src": path, "compiler": comp, "flags": flags,
                   "pct": pct, "exact": exact}
            if best is None or pct > best["pct"]:
                best = row
            if exact:
                return row
    return best or {"unit": unit, "pct": 0.0, "exact": 0, "compiler": "", "flags": flags}


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--min-pct", type=float, default=75.0)
    ap.add_argument("--cap", type=int, default=3)
    ap.add_argument("--jobs", type=int, default=4)
    ap.add_argument("--limit", type=int, default=0)
    args = ap.parse_args(argv)
    conn = sqlite3.connect(L.DB, check_same_thread=False, timeout=300)
    conn.execute("PRAGMA busy_timeout=300000")
    conn.executescript(L.SCHEMA)
    units = [r[0] for r in conn.execute(
        "SELECT unit FROM w_r2p2_unit WHERE status NOT IN ('exact','skip','installed')"
        " AND pct>=? ORDER BY pct DESC", (args.min_pct,)).fetchall()]
    if args.limit:
        units = units[: args.limit]
    print(f"{len(units)} units x {len(VERSIONS)} builds, cap {args.cap}", flush=True)
    hits = []
    t0 = time.time()
    with ThreadPoolExecutor(args.jobs) as ex:
        futs = {ex.submit(one, u, args.cap): u for u in units}
        for f in futs:
            u = futs[f]
            r = f.result()
            if r.get("exact"):
                hits.append(r)
                print(f"  EXACT {u} {r['compiler']} {Path(r['src']).name}", flush=True)
            elif (r.get("pct") or 0) >= 90:
                print(f"  near  {u} {r['pct']:.2f}% {r['compiler']}", flush=True)
    print(f"\n{len(hits)} exact of {len(units)} in {time.time()-t0:.0f}s")
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
