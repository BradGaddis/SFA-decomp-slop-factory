#!/usr/bin/env python3
"""Re-judge other waves' best bodies against the installer's bar, with the recipe sweep.

Nine waves kept a "best body" per unit and the score that justified it, and eight of those
scores are `.text`-only. `w_small2_sweep` proved the gap is real: `main:fn_801D87CC` was
90.00 % under every compiler and every `-opt` in the matrix and 100 % under `-proc 604`, so
the wave that owned it had no way to close it. This tool points the same sweep at the bodies
other waves left behind, which is cheaper than re-lifting them and keeps their work alive.

    python3 tools/w_small2_pool.py --table w_mainsmall_score --min-pct 99
    python3 tools/w_small2_pool.py --table w_extab_score --min-pct 95 --recipes 0,1,3,4

Bodies are copied into `scratch/work/w_small2/pool/<module>__<unit>/` first: several tables
point at /var/tmp paths that a reboot erases, and a manifest must not reference one.
"""
from __future__ import annotations

import argparse
import multiprocessing as mp
import os
import shutil
import sqlite3
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

import match as M  # noqa: E402
import w_small2_sweep as S  # noqa: E402

DB = ROOT / "scratch" / "data" / "project.db"
POOL = ROOT / "scratch" / "work" / "w_small2" / "pool"

# Waves spelled their evidence differently and several tables keep the module in its own
# column, so the layout is introspected rather than listed: a table qualifies when it has a
# `unit`, a body path and a score. `reloclass`, `wide_score`, `clone_member` and `savereg_pop`
# between them hold ~15,000 scored candidate paths and none of them was in the first pass.
SRC_COLS = ("src", "source", "cand_file", "path", "body", "candidate")
SCORE_COLS = ("pct", "best_measured_pct", "score", "match_pct")


def layout(conn: sqlite3.Connection, table: str) -> dict | None:
    cols = [r[1] for r in conn.execute(f"PRAGMA table_info({table})")]
    if "unit" not in cols:
        return None
    src = next((c for c in SRC_COLS if c in cols), None)
    score = next((c for c in SCORE_COLS if c in cols), None)
    if not src or not score:
        return None
    return {"src": src, "score": score, "module": "module" if "module" in cols else None,
            "unit": "unit"}


def tables(conn: sqlite3.Connection) -> list[str]:
    out = []
    for (name,) in conn.execute("SELECT name FROM sqlite_master WHERE type='table'"):
        try:
            if layout(conn, name):
                out.append(name)
        except sqlite3.OperationalError:
            continue
    return sorted(out)


def load(table: str, min_pct: float, module: str | None) -> list[dict]:
    c = sqlite3.connect(DB)
    lay = layout(c, table)
    if lay is None:
        return []
    cols = [r[1] for r in c.execute(f"PRAGMA table_info({table})")]
    has_comp = "compiler" in cols
    has_flags = "flags" in cols
    sel = f"SELECT unit, {lay['src']}, {lay['score']}"
    sel += f", {lay['module']}" if lay["module"] else ", NULL"
    sel += ", compiler" if has_comp else ", NULL"
    sel += ", flags" if has_flags else ", NULL"
    sel += f" FROM {table}"
    best: dict[str, tuple[float, str]] = {}
    matched = {f"{m}:{n}" for m, n in c.execute("SELECT module,name FROM unit WHERE status='matched'")}
    known = {f"{m}:{n}" for m, n in c.execute("SELECT module,name FROM unit")}
    # `wide_score` and its neighbours key on the *function* name (`fn_80154F0C`), not the
    # split unit name (`CARDGetStatus`). Without this map every such row resolves to a unit
    # that does not exist, the installer's check aborts with "unknown unit", and the body is
    # filed as a section difference - 15 rows of a 250-row sample were exactly that.
    fnunit = {f"{m}:{n}": f"{m}:{u}"
              for m, u, n in c.execute("SELECT module, unit, name FROM function")}
    for unit, src, pct, mod_col, comp, fl in c.execute(sel):
        if not unit or not src:
            continue
        if ":" not in unit:
            unit = f"{mod_col or module or 'main'}:{unit}"
        if unit in matched:
            continue          # the unit is already installed; its body is not evidence
        mod = unit.split(":", 1)[0]
        if unit not in known and unit in fnunit:
            unit = fnunit[unit]
        if module and mod != module:
            continue
        try:
            p = float(pct)
        except (TypeError, ValueError):
            p = 0.0
        if p < min_pct:
            continue
        prev = best.get(unit)
        if prev is None or p > prev[0]:
            best[unit] = (p, str(src), comp or "", fl or "")
    out = []
    for unit, (p, src, comp, fl) in best.items():
        path = Path(src)
        if path.is_file() and path.suffix in (".c", ".cp", ".cpp"):
            out.append({"unit": unit, "src": src, "pct": p, "compiler": comp, "flags": fl})
    out.sort(key=lambda r: -r["pct"])
    return out


def stage(rows: list[dict]) -> list[dict]:
    """Copy each body next to the work dir; a /var/tmp source is not durable evidence."""
    POOL.mkdir(parents=True, exist_ok=True)
    for r in rows:
        module, _, stem = r["unit"].rpartition(":")
        if not stem:
            module, stem = "main", r["unit"]
        d = POOL / f"{module}__{stem}"
        d.mkdir(parents=True, exist_ok=True)
        dest = d / Path(r["src"]).name
        if not dest.is_file():
            shutil.copyfile(r["src"], dest)
        r["src"] = str(dest)
        r["ext"] = M.source_suffix(module, stem)
    return rows


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--table", required=True)
    ap.add_argument("--min-pct", type=float, default=90.0)
    ap.add_argument("--module", default=None)
    ap.add_argument("--limit", type=int, default=0)
    ap.add_argument("--recipes", default="")
    ap.add_argument("-j", "--jobs", type=int, default=max(2, os.cpu_count() - 4))
    a = ap.parse_args(argv)
    if a.table == "list":
        for t in tables(sqlite3.connect(DB)):
            print(t)
        return 0
    rows = load(a.table, a.min_pct, a.module)
    if a.limit:
        rows = rows[:a.limit]
    if not rows:
        print("no candidate bodies at that bar")
        return 1
    rows = stage(rows)
    jobs = []
    for r in rows:
        rs = S.recipes_for(r["unit"])
        # The table's own recipe is evidence too: a body scored 100 % at GC/1.0 was measured
        # under GC/1.0, and a sweep that only replays the build's compiler never tries it.
        own = r.get("compiler") or ""
        ownflags = S.parse_flags_text(r.get("flags") or "")
        if own:
            rs = [(own, ownflags)] + [rc for rc in rs if rc != (own, ownflags)]
        idx = [int(x) for x in a.recipes.split(",") if x.strip()] or list(range(len(rs)))
        for i in idx:
            if i < len(rs):
                jobs.append({"unit": r["unit"], "src": r["src"],
                             "compiler": rs[i][0], "flags": rs[i][1]})
    tmp = ROOT / "scratch" / "work" / "w_small2" / ".tmp"
    tmp.mkdir(parents=True, exist_ok=True)
    with mp.Pool(a.jobs, initializer=S._init, initargs=(str(tmp),)) as pool:
        results = pool.map(S.measure, jobs, chunksize=1)
    c = S.conn()
    best: dict[str, dict] = {}
    for r in results:
        c.execute("INSERT OR REPLACE INTO w_small2_recipe VALUES (?,?,?,?,?,?)",
                  (r["unit"], r["compiler"], r["flags"], r["pct"], r["verdict"], time.time()))
        if r["unit"] not in best or r["pct"] > best[r["unit"]]["pct"]:
            best[r["unit"]] = r
        if r["verdict"] == "exact":
            c.execute("INSERT OR REPLACE INTO w_small2_ledger "
                      "(unit, source, bytes, compiler, flags, verdict, pct, residual, ts) "
                      "VALUES (?,?,?,?,?,'exact',100.0,'',?)",
                      (r["unit"], r["src"], Path(r["src"]).stat().st_size,
                       r["compiler"], r["flags"], time.time()))
    c.commit()
    exact = {u: r for u, r in best.items() if r["verdict"] == "exact"}
    for u, r in sorted(exact.items()):
        print(f"EXACT {u:32s} {r['compiler']} {' '.join(r['flags'].split())}")
    near = [(r["pct"], u, r) for u, r in best.items() if r["verdict"] != "exact"]
    for pct, u, r in sorted(near, reverse=True)[:15]:
        print(f"  {pct:6.2f}% {u:32s} {r['verdict']:9s} {r['note'][:80]}")
    print(f"\n{len(exact)} exact of {len(best)} unit(s) from {a.table} "
          f"(>={a.min_pct:g}%); {len(jobs)} compile(s)")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
