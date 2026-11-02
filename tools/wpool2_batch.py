#!/usr/bin/env python3
"""Poolize + score a batch of REL pool-family units, cheapest measurement first.

    python3 tools/wpool2_batch.py --shape flat --min-bytes 0 --max-bytes 700 --jobs 2
    python3 tools/wpool2_batch.py m8:fn_11_B24C m9:fn_12_2E40

Lifts and sources land under /var/tmp/w_pool2; every measurement is written to
`w_pool_score` beside the previous waves so the next wave reads one table.
"""
from __future__ import annotations

import argparse
import concurrent.futures
import json
import sqlite3
import subprocess
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))
DB = ROOT / "scratch" / "data" / "project.db"
SRC = Path("/var/tmp/w_pool2/src")
FORCE = False


def one(spec: str) -> dict:
    module, _, unit = spec.partition(":")
    if not unit:
        module, unit = "main", module
    src = SRC / f"{module}__{unit}.c"
    if not src.is_file() or FORCE:
        p = subprocess.run([sys.executable, str(ROOT / "tools" / "wpool2_poolize.py"), spec,
                            str(src)], capture_output=True, text=True)
        if p.returncode != 0:
            return {"module": module, "unit": unit, "built": 0, "pct": 0.0,
                    "error": (p.stderr or p.stdout)[-300:]}
    from handlers.lanes import prepare_candidate  # noqa: PLC0415
    out = prepare_candidate(spec, str(src), None, None, "")
    if not out.get("built"):
        return {"module": module, "unit": unit, "built": 0, "pct": 0.0,
                "error": (out.get("error") or "")[-300:]}
    s = out["score"]
    return {"module": module, "unit": unit, "built": 1, "pct": s.get("pct") or 0.0,
            "ok": s.get("ok"), "reloc_equal": s.get("reloc_equal"),
            "extra": ",".join(s.get("extra_sections") or []),
            "sections": json.dumps(s.get("sections")), "first_diff": s.get("first_diff"),
            "compiler": out["compiler"], "flags": " ".join(out["flags"]), "src": str(src)}


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("units", nargs="*")
    ap.add_argument("--shape", default=None)
    ap.add_argument("--max-bytes", type=int, default=4096)
    ap.add_argument("--min-bytes", type=int, default=0)
    ap.add_argument("--jobs", type=int, default=2)
    ap.add_argument("--force", action="store_true",
                    help="re-poolize even when a hand-edited source already exists")
    a = ap.parse_args(argv)
    global FORCE
    FORCE = a.force
    if a.units:
        specs = a.units
    else:
        conn = sqlite3.connect(DB)
        q = ("select module, unit from w_pool_family where status='open'"
             " and bytes between ? and ?")
        params: list = [a.min_bytes, a.max_bytes]
        if a.shape:
            q += " and shape=?"
            params.append(a.shape)
        q += " order by bytes"
        specs = [f"{m}:{u}" for m, u in conn.execute(q, params)]
    rows = []
    with concurrent.futures.ThreadPoolExecutor(max_workers=max(1, a.jobs)) as pool:
        for r in pool.map(one, specs):
            rows.append(r)
            print(f"{r['pct']:7.2f} {'OK ' if r.get('ok') else '   '} "
                  f"{r['module']}:{r['unit']:14s} "
                  f"{(r.get('error') or '')[:60]}", flush=True)
    conn = sqlite3.connect(DB)
    now = time.time()
    for r in rows:
        if not r.get("built"):
            continue
        conn.execute(
            "insert or replace into w_pool_score values (?,?,?,?,?,?,?,?,?,?,?,?,?)",
            (r["module"], r["unit"], r["src"], r["compiler"], r["flags"], 1, r["pct"],
             1 if r.get("ok") else 0, 1 if r.get("reloc_equal") else 0,
             r.get("extra") or "", r.get("sections") or "", r.get("first_diff"), now))
    conn.commit()
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
