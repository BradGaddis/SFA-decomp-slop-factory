#!/usr/bin/env python3
"""Triage a lane's units through the canonical post chain in one pass.

For every unit the lane holds, take the best stored candidate body and its own
compiler/flags, run the canonical (`all`) post chain, and report the after
verdict. Any unit whose `after_ok` is true is installable as-is: that is a free
close that a one-unit-at-a-time sweep would have found only by luck.

    python3 tools/lane_chain_scan.py --lane lane323 \
        --out scratch/work/w_lane323/chain_scan.json

Writes one JSON row per unit (unit, before/after tuple, verdict, changed
fixers, first blocking reason). Sequential on purpose: the chain mutates the
per-module build objects, so two units of the same module must not race.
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


def best_rows(units: list[str]) -> list[dict]:
    con = sqlite3.connect(DB)
    con.row_factory = sqlite3.Row
    out = []
    for unit in units:
        row = con.execute(
            "SELECT unit, path, compiler, flags, size_equal, seq_exact, folded_exact"
            " FROM best_candidate WHERE unit=?", (unit,)).fetchone()
        if row is None:
            out.append({"unit": unit, "error": "no best_candidate"})
            continue
        d = dict(row)
        try:
            d["flags"] = json.loads(d["flags"]) if d["flags"] else []
        except Exception:  # noqa: BLE001
            d["flags"] = []
        out.append(d)
    con.close()
    return out


def _run_one(rec: dict, fixes: list[str]) -> dict:
    from handlers import protofast  # noqa: PLC0415
    unit = rec["unit"]
    t0 = time.time()
    row = {"unit": unit, "src": rec.get("path"), "compiler": rec.get("compiler"),
           "flags": rec.get("flags"), "db_folded": rec.get("folded_exact"),
           "db_seq": rec.get("seq_exact")}
    try:
        r = protofast.post_chain(unit, src=rec["path"], compiler=rec["compiler"],
                                 flags=rec["flags"], fixes=fixes, compact=True)
        for k in ("before_seq_exact", "before_folded_exact", "after_seq_exact",
                  "after_folded_exact", "after_ok", "after_size", "symtab_equal",
                  "changed_fixers", "failed_fixers", "refused_fixers", "post_ok",
                  "first_blocking_reason", "symtab_diff", "post_log"):
            row[k] = r.get(k)
    except Exception as exc:  # noqa: BLE001
        row["error"] = f"{type(exc).__name__}: {exc}"
    row["seconds"] = round(time.time() - t0, 1)
    return row


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--lane")
    ap.add_argument("--units", nargs="*")
    ap.add_argument("--fixes", default="all")
    ap.add_argument("--out", required=True)
    ap.add_argument("--only", nargs="*", help="restrict to these units")
    ap.add_argument("--workers", type=int, default=1)
    args = ap.parse_args()

    if args.units:
        units = args.units
    else:
        con = sqlite3.connect(DB)
        units = [r[0] for r in con.execute(
            "SELECT unit FROM lane_claim WHERE lane=? ORDER BY unit", (args.lane,))]
        con.close()
    if args.only:
        units = [u for u in units if u in set(args.only)]

    from handlers import protofast  # noqa: PLC0415

    rows_path = Path(args.out)
    rows: list[dict] = []
    if rows_path.exists():
        try:
            rows = json.loads(rows_path.read_text())
        except Exception:  # noqa: BLE001
            rows = []
    done = {r.get("unit") for r in rows}

    fixes = [x.strip() for x in args.fixes.split(",") if x.strip()]
    todo = [r for r in best_rows(units) if r["unit"] not in done and "error" not in r]
    if args.workers > 1:
        import concurrent.futures as cf  # noqa: PLC0415
        with cf.ProcessPoolExecutor(max_workers=args.workers) as ex:
            futs = {ex.submit(_run_one, r, fixes): r["unit"] for r in todo}
            for fut in cf.as_completed(futs):
                row = fut.result()
                rows.append(row)
                rows_path.write_text(json.dumps(rows, indent=1))
                print(f"{row['unit']:38s} {row.get('before_seq_exact')} -> "
                      f"{row.get('after_seq_exact')} ok={row.get('after_ok')} "
                      f"{row.get('changed_fixers')} {row.get('error','')}", flush=True)
        return 0
    for rec in todo:
        row = _run_one(rec, fixes)
        rows.append(row)
        rows_path.write_text(json.dumps(rows, indent=1))
        print(f"{row['unit']:38s} {row.get('before_seq_exact')} -> "
              f"{row.get('after_seq_exact')} ok={row.get('after_ok')} "
              f"{row.get('changed_fixers')} {row.get('error','')}", flush=True)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
