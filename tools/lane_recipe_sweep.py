#!/usr/bin/env python3
"""Sweep compiler x flag recipes for a lane's units against the retail object.

The single highest-yield lever measured in lane323: a stored body that scores
76.92 under `-O4,p` scores 100 under `-O4,p -opt nocse`. A body is only as good
as its recipe, so this runs the canonical post chain over a compiler/flag grid
for every unit the lane holds and records the best tuple found.

    python3 tools/lane_recipe_sweep.py --lane lane323 \
        --out scratch/work/w_lane323/recipe_sweep.json --workers 4

Resumable: rows already in --out are skipped, so re-running after adding a flag
set only measures the new cells.
"""
from __future__ import annotations

import argparse
import json
import sqlite3
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

DB = ROOT / "scratch/data/project.db"

COMPILERS = ["GC/1.0", "GC/1.1p1", "GC/1.2.5n", "GC/1.3"]

FLAG_SETS = [
    ["-O4,p"],
    ["-O4,s"],
    ["-O4,p", "-opt", "nocse"],
    ["-O4,p", "-opt", "nopropagation"],
    ["-O4,p", "-opt", "nocse,nopropagation"],
    ["-O4,p", "-fp_contract", "off"],
    ["-O3,p"],
    ["-O2,p"],
    ["-O4,p", "-sdata", "0", "-sdata2", "0"],
    ["-O4,p", "-opt", "nocse", "-sdata", "0", "-sdata2", "0"],
    ["-O4,p", "-opt", "noloop"],
    ["-O4,p", "-opt", "nocse,noloop"],
    ["-O4,p", "-opt", "noloop,nopropagation"],
    ["-O4,p", "-opt", "nocse,noloop,nopropagation"],
    ["-O4,p", "-opt", "nocse,noloop", "-fp_contract", "off"],
]


def best_rows(units: list[str]) -> list[dict]:
    con = sqlite3.connect(DB)
    con.row_factory = sqlite3.Row
    out = []
    for unit in units:
        row = con.execute(
            "SELECT unit, path, compiler, flags, suffix, size_equal, seq_exact, folded_exact"
            " FROM best_candidate WHERE unit=?", (unit,)).fetchone()
        if row is None:
            continue
        d = dict(row)
        out.append(d)
    con.close()
    return out


def _run_one(rec: dict, flag_sets: list[list[str]]) -> dict:
    from handlers import protofast  # noqa: PLC0415
    unit = rec["unit"]
    t0 = time.time()
    suffix = rec.get("suffix") or Path(rec["path"]).suffix
    cpp = suffix in (".cp", ".cpp", ".cc")
    sets = []
    for fs in flag_sets:
        s = list(fs) + (["-Cpp_exceptions", "on"] if cpp else ["-Cpp_exceptions", "off"])
        sets.append(s)
    row = {"unit": unit, "src": rec["path"], "db_seq": rec.get("seq_exact"),
           "db_folded": rec.get("folded_exact"), "db_compiler": rec.get("compiler")}
    best = None
    try:
        r = protofast.probe_body(unit, src=rec["path"], compilers=COMPILERS,
                                 flags_sets=sets, post="all", jobs=8)
        cells = []
        for res in r.get("results") or []:
            cell = {
                "compiler": res.get("compiler"),
                "flags": res.get("flags"),
                "seq": res.get("seq_exact"),
                "folded": res.get("folded_exact"),
                "size_cand": (res.get("size") or {}).get("cand"),
                "size_retail": (res.get("size") or {}).get("retail"),
                "pct": res.get("pct"),
            }
            cells.append(cell)
            key = (res.get("seq_exact") or 0, res.get("folded_exact") or 0)
            if best is None or key > best[0]:
                best = (key, cell)
        row["cells"] = cells
        row["best"] = best[1] if best else None
    except Exception as exc:  # noqa: BLE001
        row["error"] = f"{type(exc).__name__}: {exc}"
    row["seconds"] = round(time.time() - t0, 1)
    return row


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--lane")
    ap.add_argument("--out", required=True)
    ap.add_argument("--only", nargs="*")
    ap.add_argument("--workers", type=int, default=4)
    ap.add_argument("--redo", action="store_true", help="re-measure units already in --out")
    args = ap.parse_args()

    con = sqlite3.connect(DB)
    units = [r[0] for r in con.execute(
        "SELECT unit FROM lane_claim WHERE lane=? ORDER BY unit", (args.lane,))]
    con.close()
    if args.only:
        units = [u for u in units if u in set(args.only)]

    path = Path(args.out)
    rows: list[dict] = []
    if path.exists():
        try:
            rows = json.loads(path.read_text())
        except Exception:  # noqa: BLE001
            rows = []
    done = set() if args.redo else {r["unit"] for r in rows}
    if args.redo:
        rows = [r for r in rows if r["unit"] not in set(units)]
    todo = [r for r in best_rows(units) if r["unit"] not in done]

    if args.workers > 1:
        import concurrent.futures as cf  # noqa: PLC0415
        with cf.ProcessPoolExecutor(max_workers=args.workers) as ex:
            futs = [ex.submit(_run_one, r, FLAG_SETS) for r in todo]
            for fut in cf.as_completed(futs):
                row = fut.result()
                rows.append(row)
                path.write_text(json.dumps(rows, indent=1))
                b = row.get("best") or {}
                print(f"{row['unit']:38s} best {b.get('seq')} {b.get('compiler')} "
                      f"{b.get('flags')} {row.get('error','')}", flush=True)
        return 0
    for rec in todo:
        row = _run_one(rec, FLAG_SETS)
        rows.append(row)
        path.write_text(json.dumps(rows, indent=1))
        b = row.get("best") or {}
        print(f"{row['unit']:38s} best {b.get('seq')} {b.get('compiler')} "
              f"{b.get('flags')} {row.get('error','')}", flush=True)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
