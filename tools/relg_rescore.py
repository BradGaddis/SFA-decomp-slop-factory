#!/usr/bin/env python3
"""Re-score a directory of Ghidra-repaired REL module sources with the right recipe.

`ghidra_lift.py` scores every body with one blanket recipe (GC/1.3 plus the module's
flags). That is wrong often enough to hide closable units: the project already knows each
unit's real compiler and flags in `config/<ver>/unit_mw.json` and `unit_flags.json`, and
a body that scores 94% under GC/1.3 can be byte-exact under GC/2.6 or `-O4` without `,p`.

This takes the repaired sources a lift wrote (`<dir>/<unit>.c`), compiles each under an
ordered recipe list (registered recipe first, then a small set of variants that have
actually closed units), scores against the retail object, and keeps the best result in the
`relg_rescore` table. Nothing is installed.

    python3 tools/relg_rescore.py --module m4 --dir /var/tmp/w_relg/lift/m4 --jobs 8
"""
from __future__ import annotations

import argparse
import json
import multiprocessing as mp
import sqlite3
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402

DB = ROOT / "scratch/data/project.db"
CFG = ROOT / "config" / "GF7E01"

#: Recipes that have closed real units. The registered recipe is always tried first.
VARIANTS: list[tuple[str, list[str]]] = [
    ("", []),                                   # exactly the registered recipe
    ("-nop", ["-O4"]),                          # drop the ,p
    ("-nop-nopee", ["-O4", "-opt", "nopeephole"]),
    ("-nopee", ["-O4,p", "-opt", "nopeephole"]),
    ("-sched-off", ["-O4,p", "-schedule", "off"]),
    ("-nocse", ["-O4,p", "-opt", "nocse"]),
    ("-g26", ["-O4,p"]),                        # paired with GC/2.6 below
]

COMPILERS = ["", "GC/2.6", "GC/3.0a3", "GC/1.2.5n"]


def load_recipes() -> tuple[dict, dict]:
    mw = json.loads((CFG / "unit_mw.json").read_text())
    fl = json.loads((CFG / "unit_flags.json").read_text())
    return mw, fl


def registered(unit: str, mw: dict, fl: dict, module: str) -> tuple[str, list[str] | None]:
    compiler = mw.get(unit, "")
    flags = fl.get(unit)
    if flags is None:
        flags = ["-O4,p"]
    return compiler, list(flags)


def score_one(job) -> dict:
    module, unit, src, mw, fl, default_c, default_f = job
    retail = M.unit_paths(module, unit)["retail"]
    if not Path(src).is_file() or not retail.is_file():
        return {"unit": unit, "best_pct": None, "reason": "missing src or retail"}
    reg_c, reg_f = registered(unit, mw, fl, module)
    recipes: list[tuple[str, list[str]]] = []
    for comp in ([reg_c] if reg_c else []) + ([default_c] if default_c else []) + COMPILERS:
        if not comp:
            continue
        if comp == "GC/1.3":
            continue
        base = reg_f if reg_c and comp == reg_c else (default_f or ["-O4,p"])
        for tag, extra in VARIANTS:
            trimmed = [f for f in base if not (extra and f.startswith("-O"))]
            flags = M.with_module_flags(module, trimmed + extra)
            key = (comp, tuple(flags))
            if key in {(c, tuple(f)) for c, f in recipes}:
                continue
            recipes.append((comp, flags))
    best = {"unit": unit, "best_pct": -1.0, "compiler": "", "flags": "", "src": str(src),
            "text_diff": None, "reloc": 0, "extra": "", "why": ""}
    obj = ROOT / "build" / "scratch" / "relg" / f"{module}__{unit}.o"
    obj.parent.mkdir(parents=True, exist_ok=True)
    for comp, flags in recipes:
        ok, log, used = M.build_like_install(Path(src), obj, comp, flags, retail)
        if not ok:
            best["why"] = (log.strip().splitlines() or ["compile failed"])[-1][:200]
            continue
        sc = M.score(module, unit, obj, retail)
        pct = float(sc.get("pct") or 0.0)
        if pct > best["best_pct"]:
            best.update({"best_pct": pct, "compiler": comp, "flags": " ".join(used),
                         "reloc": int(bool(sc.get("reloc_equal"))),
                         "extra": ",".join(sc.get("extra_sections") or []),
                         "text_diff": sc.get("why", ""),
                         "why": ""})
        if sc.get("ok") and bool(sc.get("reloc_equal")):
            best.update({"best_pct": 100.0, "ok": 1})
            break
    best.setdefault("ok", 0)
    best["ok"] = int(best.get("ok", 0) or (best["best_pct"] >= 100.0))
    return best


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--module", required=True)
    ap.add_argument("--dir", required=True, help="directory of repaired <unit>.c sources")
    ap.add_argument("--jobs", type=int, default=8)
    ap.add_argument("--limit", type=int, default=0)
    ap.add_argument("--table", default="relg_rescore")
    a = ap.parse_args(argv)

    d = Path(a.dir)
    mw, fl = load_recipes()
    default_c = "GC/1.3"
    default_f = ["-O4,p"]
    conn = sqlite3.connect(DB)
    names = [r[0] for r in conn.execute(
        "SELECT name FROM unit WHERE module=? AND status!='matched' ORDER BY name", (a.module,))]
    jobs = [(a.module, u, str(d / f"{u}.c"), mw, fl, default_c, default_f)
            for u in names if (d / f"{u}.c").is_file()]
    if a.limit:
        jobs = jobs[:a.limit]
    conn.execute(f"""CREATE TABLE IF NOT EXISTS {a.table} (
        module TEXT, unit TEXT, best_pct REAL, compiler TEXT, flags TEXT, src TEXT,
        reloc INTEGER, extra TEXT, why TEXT, ok INTEGER, ts REAL,
        PRIMARY KEY (module, unit))""")
    print(f"relg_rescore: {len(jobs)} sources in {d}", flush=True)
    done = 0
    with mp.Pool(a.jobs) as pool:
        for r in pool.imap_unordered(score_one, jobs):
            conn.execute(
                f"INSERT OR REPLACE INTO {a.table} (module,unit,best_pct,compiler,flags,src,"
                "reloc,extra,why,ok,ts) VALUES (?,?,?,?,?,?,?,?,?,?,?)",
                (a.module, r["unit"], r.get("best_pct"), r.get("compiler", ""),
                 r.get("flags", ""), r.get("src", ""), r.get("reloc", 0),
                 r.get("extra", ""), r.get("why", ""), r.get("ok", 0), time.time()))
            done += 1
            if done % 25 == 0:
                conn.commit()
                print(f"  .. {done}/{len(jobs)}", flush=True)
    conn.commit()
    exact = conn.execute(
        f"SELECT COUNT(*) FROM {a.table} WHERE module=? AND ok=1 AND best_pct>=100",
        (a.module,)).fetchone()[0]
    print(f"relg_rescore: {done} scored, {exact} exact -> {a.table}", flush=True)
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
