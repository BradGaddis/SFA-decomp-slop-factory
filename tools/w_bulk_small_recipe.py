#!/usr/bin/env python3
"""w_bulk_small_recipe: sweep the full MWCC matrix over each unit's best stored body.

The per-unit recipe in `config/GF7E01/unit_mw.json` is a *wave's choice*, not evidence about
the compiler NAMCO used: 178 main units were recorded at GC/1.2.5n, 53 at GC/1.3 and 17 at
GC/1.0 because those were the builds that reproduced each body. So for a body that is already
semantically right, the recipe is a free variable and the cheapest way to close a unit is to
search it. This enumerates the 20 compiler builds in the tree against the optimisation levers
this image is known to use, in parallel, and records every cell.

    python3 tools/w_bulk_small_recipe.py --min-pct 70 --jobs 12
    python3 tools/w_bulk_small_recipe.py --unit main:fn_801A7468 --all
"""
from __future__ import annotations

import argparse
import os
import sqlite3
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

DB = ROOT / "scratch" / "data" / "project.db"
WORK = ROOT / "scratch" / "work" / "w_bulk_small"
COMPILERS = ROOT / "build" / "tools" / "compilers" / "GC"

SCHEMA = """
create table if not exists w_bulk_small_recipe (
  unit text not null, compiler text not null, flags text not null,
  text_pct real, sig text, pass int, ts real,
  primary key (unit, compiler, flags));
"""

OPTS = [
    "-O4,p", "-O3,p", "-O2,p",
    "-O4,p -opt nopeephole", "-O4,p -opt off", "-O4,p -schedule off",
    "-O4,p -opt noprocessing", "-O4,p -opt nocse",
]


def conn() -> sqlite3.Connection:
    c = sqlite3.connect(DB, timeout=120)
    c.executescript(SCHEMA)
    return c


def best_body(unit: str) -> Path | None:
    """The best stored body for this unit, materialised under w_bulk_small/bodies."""
    import w_bulk_small as B
    bodies = B.stored_bodies(unit)
    if not bodies:
        return None
    b = bodies[0]
    p = WORK / "recipe_src" / (unit.replace(":", "__") + (b.get("suffix") or ".c"))
    p.parent.mkdir(parents=True, exist_ok=True)
    p.write_text(b["text"])
    return p


def sweep(job: tuple[str, str, str, str]) -> dict:
    unit, compiler, flags, src = job
    import w_bulk_small as B
    from unit_sections import one, parse_flags
    import match as M
    fl = M.with_module_flags(unit.split(":", 1)[0], parse_flags(flags))
    try:
        r = B.measure(unit, Path(src), compiler, fl, obj_tag="rc")
    except Exception as exc:  # noqa: BLE001
        return {"unit": unit, "compiler": compiler, "flags": flags, "text_pct": 0.0,
                "sig": f"ERR {type(exc).__name__}", "pass": 0}
    return {"unit": unit, "compiler": compiler, "flags": flags,
            "text_pct": r.get("text_pct") or 0.0,
            "sig": (r.get("sig") or "") if not r.get("error")
            else (r.get("sig") or "") + " " + r["error"][-160:].replace("\n", " "),
            "pass": int(bool(r.get("installable")))}


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--min-pct", type=float, default=70.0)
    ap.add_argument("--jobs", type=int, default=12)
    ap.add_argument("--unit")
    ap.add_argument("--all", action="store_true")
    ap.add_argument("--limit", type=int, default=0)
    a = ap.parse_args()
    c = conn()
    if a.unit:
        units = [a.unit]
    else:
        units = [r[0] for r in c.execute(
            "select s.unit from w_bulk_small s where s.pass=0 and s.text_pct>=? "
            "and not exists(select 1 from w_bulk_small_recipe r where r.unit=s.unit) "
            "group by s.unit order by max(s.text_pct) desc", (a.min_pct,))]
    c.close()
    if a.limit:
        units = units[: a.limit]
    if not units:
        print("recipe: nothing to sweep")
        return 0
    compilers = ["GC/" + p.name for p in COMPILERS.iterdir()
                 if p.is_dir() and (p / "mwcceppc.exe").is_file()]
    jobs = []
    for u in units:
        src = best_body(u)
        if not src:
            continue
        for comp in compilers:
            for opt in OPTS:
                jobs.append((u, comp, opt, str(src)))
    os.environ.setdefault("MWCC_TMP", str(WORK / "tmp"))
    os.makedirs(os.environ["MWCC_TMP"], exist_ok=True)
    print(f"recipe: {len(jobs)} cell(s) over {len(units)} unit(s), jobs={a.jobs}", flush=True)
    from concurrent.futures import ProcessPoolExecutor
    t0 = time.time()
    hits = []
    batch = []
    with ProcessPoolExecutor(max_workers=a.jobs) as pool:
        for i, r in enumerate(pool.map(sweep, jobs, chunksize=4), 1):
            batch.append(r)
            if r["pass"]:
                hits.append(r)
                print(f"  EXACT {r['unit']}  {r['compiler']} {r['flags']}", flush=True)
            if len(batch) >= 200:
                _store(batch)
                batch.clear()
            if i % 1000 == 0:
                print(f"  {i}/{len(jobs)} {time.time() - t0:.0f}s hits={len(hits)}", flush=True)
    _store(batch)
    print(f"done {time.time() - t0:.0f}s  hits={len(hits)}")
    return 0


def _store(rows: list[dict]) -> None:
    if not rows:
        return
    c = conn()
    now = time.time()
    c.executemany(
        "insert or replace into w_bulk_small_recipe (unit,compiler,flags,text_pct,sig,pass,ts) "
        "values (?,?,?,?,?,?,?)",
        [(r["unit"], r["compiler"], r["flags"], float(r["text_pct"] or 0.0),
          r.get("sig", ""), int(r.get("pass") or 0), now) for r in rows])
    c.commit()
    c.close()


if __name__ == "__main__":
    raise SystemExit(main())
