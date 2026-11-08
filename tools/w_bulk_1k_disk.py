#!/usr/bin/env python3
"""Second-chance triage: score on-disk candidate bodies for units the stored tables cannot cover.

`w_cand_src` and `lift_score_best` hold the bodies a wave chose to keep, and 326 units in
the 513-1024 B band have neither (111 never had a body, 199 crashed mwcc on an invalid lift).
`w_r2p2_src` indexes every C/.cp candidate that exists on disk for those units - 2,712 files
across 74 of them - and no table records what they score.

This tool compiles the newest few per unit through `prepare_candidate` (the installer's own
path) and writes the best into `w_bulk_1k_unit`, so a unit that was never measured is either
measured or provably dead:

    python3 tools/w_bulk_1k_disk.py --per-unit 2 --jobs 8
    python3 tools/w_bulk_1k_disk.py --dist
"""
from __future__ import annotations

import argparse
import os
import sqlite3
import sys
import time
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

DB = ROOT / "scratch" / "data" / "project.db"
LO, HI = 513, 1024


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--per-unit", type=int, default=2)
    ap.add_argument("--jobs", type=int, default=8)
    ap.add_argument("--limit", type=int, default=0)
    args = ap.parse_args(argv)
    os.environ.setdefault("SFA_NO_RECORD", "1")

    from handlers.lanes import prepare_candidate  # noqa: PLC0415

    con = sqlite3.connect(DB, timeout=60)
    dead = {(m, u) for m, u in con.execute(
        "select module, unit from w_bulk_1k_unit where best_pct < 0.001")}
    by_unit: dict[tuple[str, str], list[tuple[float, str]]] = {}
    for unit, path, asm, mtime in con.execute(
            "select unit, path, asm, mtime from w_r2p2_src where asm=0"):
        module, _, name = unit.rpartition(":")
        module = module or "main"
        if (module, name) not in dead:
            continue
        if not Path(path).is_file():
            continue
        by_unit.setdefault((module, name), []).append((mtime or 0, path))

    jobs = []
    for key, paths in by_unit.items():
        paths.sort(reverse=True)
        for _, p in paths[:args.per_unit]:
            jobs.append((key[0], key[1], p))
    if args.limit:
        jobs = jobs[:args.limit]
    print(f"{len(by_unit)} dead units, {len(jobs)} on-disk bodies to score", flush=True)

    def score(job):
        module, unit, path = job
        try:
            res = prepare_candidate(f"{module}:{unit}", path, None, None)
        except Exception as exc:  # noqa: BLE001
            return (module, unit, path, 0.0, 0, f"exception {exc}"[:120], "")
        if not res.get("built"):
            err = (res.get("error") or "").strip().splitlines()
            return (module, unit, path, 0.0, 0, "compile-fail " + (err[-1][:100] if err else ""), "")
        sc = res["score"]
        return (module, unit, path, sc.get("pct") or 0.0, int(bool(sc.get("ok"))),
                ",".join(sc.get("extra_sections") or ""),
                " ".join(res.get("flags") or []))

    t0 = time.time()
    best: dict[tuple[str, str], tuple] = {}
    with ThreadPoolExecutor(args.jobs) as ex:
        for r in ex.map(score, jobs):
            key = (r[0], r[1])
            if key not in best or r[3] > best[key][3]:
                best[key] = r
    for (module, unit), r in best.items():
        con.execute(
            "insert or replace into w_bulk_1k_unit values (?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)",
            (module, unit, 0, "asm", 1, r[3], r[4], 0, r[5], -1, r[2],
             r[6], r[6], "disk", -1, r[5] if not r[4] else "", time.time()))
    # keep the original text_size, do not overwrite it with 0
    con.execute("update w_bulk_1k_unit set text_size=(select text_size from unit u "
                "where u.module=w_bulk_1k_unit.module and u.name=w_bulk_1k_unit.unit) "
                "where origin='disk'")
    con.commit()
    got = sorted(best.values(), key=lambda r: -r[3])
    print(f"scored {len(best)} units in {time.time()-t0:.0f}s")
    for r in got[:20]:
        print(f"  {r[0]}:{r[1]:<24} {r[3]:6.2f}%  ok={r[4]} extra={r[5] or '-'}  {r[2]}")
    bucket = con.execute(
        "select sum(best_pct>=85), sum(best_pct>=50 and best_pct<85), "
        "sum(best_pct>=30 and best_pct<50), sum(best_pct<30) from w_bulk_1k_unit "
        "where origin='disk'").fetchone()
    print(f"disk bodies: >=85 {bucket[0]}, 50-85 {bucket[1]}, 30-50 {bucket[2]}, <30 {bucket[3]}")
    con.close()
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
