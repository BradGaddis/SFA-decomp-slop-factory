#!/usr/bin/env python3
"""Lift + sweep the extab queue with the exception flag that makes the tables.

The extab slice needs `-Cpp_exceptions on` in every flag set: `match.score` compares
every section the retail object owns, so a candidate compiled without it reports the
extab/extabindex pair as "missing" and can never be ok. The existing lift lanes
(`lift_batch`, `lift_finish`) sweep flag sets without that switch, which is why this slice
was never covered by them.

    python3 tools/extab_hand_lift.py --limit 200 --jobs 8
    python3 tools/extab_hand_lift.py --units auto_fn_80012900_text

Writes: <out>/manifest.json (exact), <out>/best.json (best non-exact draft per unit),
<out>/lift/<module>__<unit>.c. Every attempt goes to the `attempt` table.
"""
from __future__ import annotations

import argparse
import json
import sqlite3
import sys
import traceback
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402

DB = ROOT / "scratch" / "data" / "project.db"
OUT = ROOT / "build" / "scratch" / "extab_hand"

COMPILERS = ["GC/1.0", "GC/1.1p1", "GC/1.2.5n", "GC/1.3", "GC/1.3.2", "GC/2.6", "GC/3.0a3"]
EXC = ["-Cpp_exceptions", "on"]
FLAGSETS = [
    ["-O4,p"] + EXC,
    ["-O4,s"] + EXC,
    ["-O3,p"] + EXC,
    ["-O2,p"] + EXC,
    ["-O4,p"] + EXC + ["-sdata", "0", "-sdata2", "0"],
    ["-O4,s"] + EXC + ["-use_lmw_stmw", "off"],
    ["-O4,p"] + EXC + ["-fp_contract", "off"],
    ["-O4,p"] + EXC + ["-opt", "nopeephole"],
]


def one(job: tuple[str, str, str]) -> dict:
    module, unit, outdir = job
    out = Path(outdir)
    out.mkdir(parents=True, exist_ok=True)
    stem = f"{module}__{unit}"
    src = out / "lift" / f"{stem}.c"
    res = {"unit": unit, "module": module, "exact": False, "pct": 0.0}
    try:
        M.lift(module, unit, src)
    except SystemExit:
        return {**res, "why": "lift-failed"}
    except Exception:
        return {**res, "why": "lift-error:" + traceback.format_exc(limit=0).strip()[:90]}
    if not src.is_file() or not src.read_text().strip():
        return {**res, "why": "lift-empty"}
    if not M.build(src, out / f"{stem}.o", "GC/1.3", ["-O4,p"] + EXC)[0]:
        fixed = None
        try:
            fixed = M.autofix_compile(src.read_text(), compiler="GC/1.3")
        except Exception:
            fixed = None
        if not fixed:
            return {**res, "why": "does-not-compile"}
        src.write_text(fixed)
    obj = out / f"{stem}.o"
    best = None
    for comp in COMPILERS:
        for flags in FLAGSETS:
            ok, _log = M.build(src, obj, comp, flags)
            if not ok:
                continue
            r = M.score(module, unit, obj)
            pct = r.get("pct") or 0.0
            if r.get("ok"):
                keep = out / f"{stem}.{comp.replace('/', '_')}.c"
                keep.write_text(src.read_text())
                return {**res, "exact": True, "pct": 100.0, "compiler": comp,
                        "flags": flags, "src": str(keep), "why": "exact"}
            if best is None or pct > best["pct"]:
                best = {"pct": pct, "compiler": comp, "flags": flags,
                        "first_diff": r.get("first_diff")}
    if best is None:
        return {**res, "why": "no-compile"}
    keep = out / f"{stem}.best.c"
    keep.write_text(src.read_text())
    return {**res, **best, "src": str(keep),
            "why": f"near {best['pct']:.2f}% {best['compiler']} {' '.join(best['flags'])}"}


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--units", nargs="*")
    ap.add_argument("--module", default="main")
    ap.add_argument("--limit", type=int, default=0)
    ap.add_argument("--jobs", type=int, default=8)
    ap.add_argument("--out", default=str(OUT))
    ap.add_argument("--tag", default="extab-lift-sweep")
    a = ap.parse_args(argv)

    if a.units:
        units = [(a.module, u) for u in a.units]
    else:
        conn = sqlite3.connect(DB)
        rows = list(conn.execute(
            "select module, unit from queue where blocker='extab' order by bytes"))
        done = set()
        for name in ("extab_hand_tried",):
            conn.execute(f"create table if not exists {name} (unit text primary key)")
        done = {r[0] for r in conn.execute("select unit from extab_hand_tried")}
        units = [(m, u) for m, u in rows if u not in done]
        if a.limit:
            units = units[: a.limit]

    out = Path(a.out)
    out.mkdir(parents=True, exist_ok=True)
    jobs = [(m, u, str(out)) for m, u in units]
    results = []
    with ProcessPoolExecutor(max_workers=max(1, a.jobs)) as pool:
        for r in pool.map(one, jobs, chunksize=1):
            results.append(r)
            if r.get("exact"):
                print(f"EXACT {r['module']}:{r['unit']} {r['compiler']} {' '.join(r['flags'])}",
                      flush=True)
    exact = [r for r in results if r.get("exact")]
    manifest = []
    for r in exact:
        e = {"unit": r["unit"], "src": r["src"], "compiler": r["compiler"],
             "flags": r["flags"]}
        if r["module"] != "main":
            e["module"] = r["module"]
        manifest.append(e)
    (out / "manifest.json").write_text(json.dumps(manifest, indent=1) + "\n")
    near = sorted((r for r in results if not r.get("exact")),
                  key=lambda r: -(r.get("pct") or 0.0))
    (out / "best.json").write_text(json.dumps(near, indent=1) + "\n")
    conn = sqlite3.connect(DB)
    conn.execute("create table if not exists extab_hand_tried (unit text primary key)")
    conn.executemany("insert or ignore into extab_hand_tried values (?)",
                     [(r["unit"],) for r in results])
    try:
        conn.executemany(
            "insert into attempt (ts, unit, approach, tool, match_pct, bytes_equal, notes)"
            " values (strftime('%s','now'),?,?,?,?,?,?)",
            [(r["unit"], a.tag, r.get("compiler") or "", r.get("pct") or 0.0,
              1 if r.get("exact") else 0, (r.get("why") or "")[:200]) for r in results])
    except sqlite3.Error:
        pass
    conn.commit()
    why: dict[str, int] = {}
    for r in results:
        why[(r.get("why") or "").split()[0]] = why.get((r.get("why") or "").split()[0], 0) + 1
    print(json.dumps({"tried": len(results), "exact": len(exact),
                      "bytes": sum(1 for _ in exact), "why": why}, indent=1))
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
