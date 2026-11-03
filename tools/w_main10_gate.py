#!/usr/bin/env python3
"""Filter a manifest: drop units already matched or already pending, and re-prove the rest.

`integrate.py --submit` copies whatever it is given. A wave that submits a unit another
wave already queued creates a conflict at drain time, and a unit that is already matched
is dropped by preflight. This tool answers the three questions a wave must answer before
submitting: is it still open, is it already queued, and does it still pass the full
section comparison (not just a text score)?

    python3 tools/w_main10_gate.py --in /var/tmp/w_main10/near_manifest.json \
        --out /var/tmp/w_main10/near_final.json --jobs 4
"""
from __future__ import annotations

import argparse
import glob
import json
import os
import sqlite3
import sys
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))
DB = ROOT / "scratch" / "data" / "project.db"


def queued() -> set[str]:
    out: set[str] = set()
    for p in glob.glob(str(ROOT / "build" / "scratch" / "queue" / "pending" / "*.json")):
        try:
            d = json.loads(Path(p).read_text())
        except (OSError, ValueError):
            continue
        for e in d if isinstance(d, list) else []:
            u = e.get("unit")
            if u:
                out.add(u if ":" in u else f"main:{u}")
    return out


def check(job: dict) -> dict:
    sys.path.insert(0, str(ROOT / "tools"))
    sys.path.insert(0, str(ROOT / "tools" / "mcp"))
    import match as M  # noqa: PLC0415
    from handlers.lanes import prepare_candidate  # noqa: PLC0415
    unit, src = job["unit"], job["src"]
    try:
        out = prepare_candidate(unit, src, job.get("compiler") or None,
                                job.get("flags") or None, "")
    except Exception as exc:  # noqa: BLE001
        return {**job, "pass": 0, "why": f"{type(exc).__name__}: {exc}"[:120]}
    if not out.get("built"):
        return {**job, "pass": 0, "why": "nobuild"}
    module, _, name = unit.partition(":")
    retail = M.unit_paths(module, name)["retail"]
    a = M.section_bytes(Path(out["obj"]))
    b = M.section_bytes(retail)
    diff = sorted(k for k in set(a) | set(b) if a.get(k) != b.get(k))
    s = out.get("score") or {}
    return {**job, "pass": 0 if diff else 1, "why": ",".join(diff),
            "pct": s.get("pct"), "compiler": out.get("compiler"),
            "flags": out.get("flags")}


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--in", dest="inp", required=True, action="append")
    ap.add_argument("--out", required=True)
    ap.add_argument("--jobs", type=int, default=4)
    ap.add_argument("--allow-queued", action="store_true")
    a = ap.parse_args(argv)
    os.environ.setdefault("MWCC_TMP", "/var/tmp/w_main10/tmp")
    rows = []
    for p in a.inp:
        rows.extend(json.loads(Path(p).read_text()))
    conn = sqlite3.connect(f"file:{DB}?mode=ro", uri=True)
    status = {f"{m}:{n}": s for m, n, s in
              conn.execute("select module,name,status from unit")}
    conn.close()
    q = queued()
    jobs = []
    skipped = []
    for e in rows:
        u = e["unit"] if ":" in e["unit"] else f"main:{e['unit']}"
        if status.get(u) == "matched":
            skipped.append((u, "matched"))
            continue
        if u in q and not a.allow_queued:
            skipped.append((u, "queued"))
            continue
        jobs.append({**e, "unit": u})
    print(f"{len(rows)} rows, {len(skipped)} skipped, {len(jobs)} to check")
    for u, w in skipped:
        print(f"  skip {w}: {u}")
    out = []
    with ProcessPoolExecutor(max_workers=max(1, a.jobs)) as pool:
        for r in pool.map(check, jobs, chunksize=1):
            if r["pass"]:
                out.append({"unit": r["unit"], "src": r["src"],
                            "compiler": r["compiler"], "flags": r["flags"]})
            else:
                print(f"  drop {r['unit']}: {r['why']} ({r.get('pct')})")
    total = 0
    conn = sqlite3.connect(f"file:{DB}?mode=ro", uri=True)
    for e in out:
        m, _, n = e["unit"].partition(":")
        r = conn.execute("select text_size from unit where module=? and name=?", (m, n)).fetchone()
        total += r[0] if r else 0
    conn.close()
    Path(a.out).write_text(json.dumps(out, indent=1))
    print(f"{len(out)} units, {total} B -> {a.out}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
