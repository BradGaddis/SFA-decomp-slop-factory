#!/usr/bin/env python3
"""Record the post-chain residual for a lane's units under their best recipe.

Reads the recipe sweep output (or the stored best candidate recipe), runs
diff_report on the post-applied object, and stores per-unit:
  - classes and counts
  - residual_blocks
  - the first N residues (retail/candidate/class)

Sort the result by residual_blocks to find the units a single fixer or one
source edit can close.

    python3 tools/lane_residual_scan.py --lane lane323 \\
        --sweep scratch/work/w_lane323/recipe_sweep.json \\
        --out scratch/work/w_lane323/residual_scan.json --workers 6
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


def _run_one(rec: dict) -> dict:
    from handlers import protofast  # noqa: PLC0415
    unit = rec["unit"]
    t0 = time.time()
    row = {"unit": unit, "src": rec["src"], "compiler": rec.get("compiler"),
           "flags": rec.get("flags")}
    r = protofast.diff_report(unit, src=rec["src"], compiler=rec.get("compiler"),
                              flags=rec.get("flags"), post="all")
    for k in ("pct", "classes", "residual_blocks", "net_words", "size",
              "installable", "not_installable", "cascade_shifted_words"):
        row[k] = r.get(k)
    res = r.get("residues") or []
    row["residues"] = [{"off": x.get("retail_off"), "class": x.get("class"),
                        "retail": x.get("retail"), "candidate": x.get("candidate")}
                       for x in res]
    row["seconds"] = round(time.time() - t0, 1)
    return row


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--lane")
    ap.add_argument("--sweep", required=True)
    ap.add_argument("--out", required=True)
    ap.add_argument("--workers", type=int, default=6)
    args = ap.parse_args()

    sweep = json.loads(Path(args.sweep).read_text())
    con = sqlite3.connect(DB)
    mine = {r[0] for r in con.execute(
        "SELECT unit FROM lane_claim WHERE lane=?", (args.lane,))}
    con.close()

    recs = []
    seen = set()
    for row in sweep:
        if row["unit"] not in mine or row["unit"] in seen:
            continue
        best = row.get("best") or {}
        if not best:
            continue
        seen.add(row["unit"])
        recs.append({"unit": row["unit"], "src": row["src"],
                     "compiler": best.get("compiler"), "flags": best.get("flags")})

    path = Path(args.out)
    rows = json.loads(path.read_text()) if path.exists() else []
    done = {r["unit"] for r in rows}
    recs = [r for r in recs if r["unit"] not in done]

    if args.workers > 1:
        import concurrent.futures as cf  # noqa: PLC0415
        with cf.ProcessPoolExecutor(max_workers=args.workers) as ex:
            futs = [ex.submit(_run_one, r) for r in recs]
            for fut in cf.as_completed(futs):
                row = fut.result()
                rows.append(row)
                path.write_text(json.dumps(rows, indent=1))
                print(f"{row['unit']:38s} rb={row.get('residual_blocks')} "
                      f"{row.get('classes')}", flush=True)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
