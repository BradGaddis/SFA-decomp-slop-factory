#!/usr/bin/env python3
"""lane364: one measured tuple + named wall per claimed unit.

For every unit the lane claims, take the stored best candidate body, run the
canonical post chain (`all`) under the recorded recipe, and record the progress
tuple, the residual classes and the first structural word. One cell per unit:
this is the ledger a hand-off needs, not a sweep.

    python3 tools/w_lane364_measure.py --lane lane364 \
        --out scratch/work/w_lane364/measure.json --workers 8

Resumable: units already present in --out are skipped.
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

    t0 = time.time()
    row = {"unit": rec["unit"], "src": rec.get("src"), "compiler": rec.get("compiler"),
           "flags": rec.get("flags")}
    try:
        r = protofast.body_report(rec["unit"], src=rec["src"], compiler=rec.get("compiler"),
                                  flags=rec.get("flags"), post="all", compact=True,
                                  fields=("built,size,seq_exact,folded_exact,multiset_equal,"
                                          "first_structural,opcode_bag,opcode_bag_retail_only,"
                                          "not_installable,error"))
        for k in ("built", "seq_exact", "folded_exact", "multiset_equal",
                  "first_structural", "opcode_bag", "opcode_bag_retail_only",
                  "not_installable", "error"):
            if k in r:
                row[k] = r[k]
        size = r.get("size") or {}
        row["size"] = {"cand": size.get("cand"), "retail": size.get("retail"),
                       "delta": size.get("delta")}
        row["installable"] = bool(r.get("installable"))
    except Exception as exc:  # noqa: BLE001
        row["error"] = f"{type(exc).__name__}: {exc}"
    row["seconds"] = round(time.time() - t0, 1)
    return row


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--lane", required=True)
    ap.add_argument("--out", required=True)
    ap.add_argument("--workers", type=int, default=6)
    args = ap.parse_args()

    con = sqlite3.connect(DB)
    mine = [r[0] for r in con.execute(
        "SELECT unit FROM lane_claim WHERE lane=? ORDER BY unit", (args.lane,))]
    recs = []
    for unit in mine:
        row = con.execute(
            "SELECT path, compiler, flags FROM best_candidate WHERE unit=?",
            (unit,)).fetchone()
        if row is None or not row[0]:
            recs.append({"unit": unit, "src": None})
            continue
        try:
            flags = json.loads(row[2]) if row[2] else None
        except ValueError:
            flags = row[2].split() if row[2] else None
        recs.append({"unit": unit, "src": row[0], "compiler": row[1], "flags": flags})
    con.close()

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
                print(f"{row['unit']:32s} seq={row.get('seq_exact')} "
                      f"fold={row.get('folded_exact')} "
                      f"bag={row.get('opcode_bag')} err={bool(row.get('error'))}", flush=True)
        return 0
    for rec in recs:
        row = _run_one(rec)
        rows.append(row)
        path.write_text(json.dumps(rows, indent=1))
        print(f"{row['unit']:32s} seq={row.get('seq_exact')}", flush=True)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
