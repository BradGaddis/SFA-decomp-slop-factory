#!/usr/bin/env python3
"""Sweep every `w_cand_src` body across the compiler lattice before touching its shape.

The measured fact this encodes: the per-unit compiler matters more than any flag. A body
that reads 28.85 % under GC/2.6 reads 100 % under GC/1.2.5n, and 74 units were once recorded
as "text-exact, relocations differ" purely because their candidate was built without the
exceptions retry. So before a wave spends a minute reasoning about a 2-word residual, it
spends 25 ms asking whether the *recipe* is the residual.

    python3 tools/w_finish_lattice.py --max-bad 8 --compilers all --workers 10
    python3 tools/w_finish_lattice.py --unit main:fn_8017D290 --compilers all --top 5

Cells already in `w_finish_measure` are cache hits, so a second run costs only the new
recipes. A cell that reads 0 bad words is *text exact*, not installable: `unit_sections.py`
is still the only verdict, and this tool prints the recipe to hand it.
"""
from __future__ import annotations

import argparse
import itertools
import os
import sys
import time
from concurrent.futures import ProcessPoolExecutor, as_completed
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

import w_finish_screen as S  # noqa: E402

ALL_COMPILERS = ["GC/1.0", "GC/1.1", "GC/1.1p1", "GC/1.2.5", "GC/1.2.5n", "GC/1.3",
                 "GC/1.3.2", "GC/1.3.2r", "GC/2.0", "GC/2.0p1", "GC/2.5", "GC/2.6",
                 "GC/2.7", "GC/3.0a3", "GC/3.0a3.2", "GC/3.0a3.4", "GC/3.0a5"]
CORE = ["GC/1.2.5n", "GC/1.3", "GC/1.3.2", "GC/2.6", "GC/3.0a3", "GC/2.0", "GC/2.5", "GC/2.7"]
FLAGSETS = ["-O4,p", "-O4,s", "-O2,p"]


def cells(job: dict, compilers: list[str], flagsets: list[str]) -> list[dict]:
    stored = S.split_flags(job["flags"])
    opts = []
    for f in flagsets:
        # keep the module's memory model / stmw choice: those are properties of the module,
        # not of the experiment, and dropping them makes a REL unit unmatchable on relocations.
        keep = [t for t in stored if t.startswith("-sdata") or t == "-use_lmw_stmw"
                or t == "off" or t.startswith("-Cpp_exceptions") or t == "on"]
        opts.append(" ".join(dict.fromkeys([f, *keep])))
    out = []
    for comp, fl in itertools.product(compilers, dict.fromkeys(opts)):
        c = dict(job)
        c["compiler"] = comp
        c["flags"] = fl
        out.append(c)
    return out


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--workers", type=int, default=10)
    ap.add_argument("--max-bad", type=int, default=8)
    ap.add_argument("--compilers", default="core", choices=["core", "all"])
    ap.add_argument("--flagsets", default=",".join(FLAGSETS))
    ap.add_argument("--unit", action="append", default=[])
    ap.add_argument("--limit", type=int, default=0)
    ap.add_argument("--top", type=int, default=25)
    a = ap.parse_args(argv)

    c = S.conn()
    pool = {j["unit"]: j for j in S.open_pool(c, 0.0, False)}
    # Only units that already have a measured body, and whose best is a near miss.
    best = {u: (bad, pct) for u, bad, pct in c.execute(
        "select unit, min(bad), max(pct) from w_finish_measure group by unit")}
    units = []
    for u, j in pool.items():
        if u not in best:
            continue
        bad, _ = best[u]
        if bad <= a.max_bad:
            units.append(u)
    if a.unit:
        units = [u for u in units if u in set(a.unit)] or list(a.unit)
    units.sort(key=lambda u: best.get(u, (999, 0))[0])
    if a.limit:
        units = units[:a.limit]

    already = {(u, comp, fl) for u, comp, fl in
               c.execute("select unit, compiler, flags from w_finish_measure")}
    compilers = ALL_COMPILERS if a.compilers == "all" else CORE
    jobs = []
    for u in units:
        for cell in cells(pool[u], compilers, a.flagsets.split(",")):
            if (u, cell["compiler"], cell["flags"]) in already:
                continue
            jobs.append(cell)
    print(f"{len(units)} units -> {len(jobs)} new cells", flush=True)
    if not jobs:
        return 0

    os.environ["MWCC_TMP"] = str(S.WORK / "tmp")
    (S.WORK / "tmp").mkdir(parents=True, exist_ok=True)
    S.SRC.mkdir(parents=True, exist_ok=True)
    S.OBJ.mkdir(parents=True, exist_ok=True)
    t0 = time.time()
    done = 0
    hits = []
    with ProcessPoolExecutor(max_workers=a.workers) as ex:
        futs = [ex.submit(S.measure, j) for j in jobs]
        for f in as_completed(futs):
            res = f.result()
            S.record(c, res)
            done += 1
            if res["bad"] == 0 or res["ok"]:
                hits.append(res)
                print(f"HIT {res['unit']:38s} {res['compiler']:11s} {res['flags']:30s} "
                      f"bad={res['bad']} ok={res['ok']}", flush=True)
    print(f"measured {done} cells in {time.time() - t0:.1f}s, {len(hits)} text-exact", flush=True)
    print(f"--- best per unit (top {a.top}) ---")
    rows = c.execute(
        "select unit, compiler, flags, min(bad), max(pct) from w_finish_measure "
        "group by unit order by min(bad) asc, max(pct) desc limit ?", (a.top,)).fetchall()
    for unit, comp, fl, bad, pct in rows:
        print(f"{unit:38s} bad={bad:3d} pct={pct:6.2f} {comp:11s} {fl}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
