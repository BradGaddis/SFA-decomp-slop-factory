#!/usr/bin/env python3
"""Turn verified object-level hits into an installable manifest.

`w_main10_objverify` proves that some object on disk has retail's `.text`; this
tool proves the *source* that produced it is installable, by running the full
acceptance (`prepare_candidate` + every-section comparison) and keeping only the
units that pass it. The compiler and flags that actually achieved the match are
written into the manifest, so the install compiles the same recipe.

A unit already present in the pending queue is skipped and reported: two
sources for one unit is a conflict, not a gain.

    python3 tools/w_main10_manifest.py --verify /var/tmp/w_main10/objverify.db \
        --out /var/tmp/w_main10/manifest.json --jobs 4
"""
from __future__ import annotations

import argparse
import json
import os
import sqlite3
import sys
import time
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))


def pending_units() -> set[str]:
    out: set[str] = set()
    d = ROOT / "build" / "scratch" / "queue" / "pending"
    if not d.is_dir():
        return out
    for p in d.glob("*.json"):
        try:
            data = json.loads(p.read_text())
        except (OSError, ValueError):
            continue
        for row in data if isinstance(data, list) else []:
            u = row.get("unit")
            if u:
                out.add(u)
    return out


def check(job: dict) -> dict:
    sys.path.insert(0, str(ROOT / "tools"))
    sys.path.insert(0, str(ROOT / "tools" / "mcp"))
    import match as M  # noqa: PLC0415
    from handlers.lanes import prepare_candidate  # noqa: PLC0415
    unit, src = job["unit"], job["src"]
    try:
        out = prepare_candidate(unit, src, None, None, "")
    except Exception as exc:  # noqa: BLE001
        return {**job, "pass": 0, "why": f"{type(exc).__name__}: {exc}"[:120]}
    if not out.get("built"):
        return {**job, "pass": 0, "why": "nobuild"}
    module, _, name = unit.partition(":")
    retail = M.unit_paths(module, name)["retail"]
    a = M.section_bytes(Path(out["obj"]))
    b = M.section_bytes(retail)
    diff = [k for k in set(a) | set(b) if a.get(k) != b.get(k)]
    s = out.get("score") or {}
    return {**job, "pass": 0 if diff else 1, "why": ",".join(sorted(diff)),
            "pct": s.get("pct"), "ok": bool(s.get("ok")),
            "reloc": bool(s.get("reloc_equal")),
            "compiler": out.get("compiler"), "flags": out.get("flags")}


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--verify", default="/var/tmp/w_main10/objverify.db")
    ap.add_argument("--out", default="/var/tmp/w_main10/manifest.json")
    ap.add_argument("--jobs", type=int, default=4)
    ap.add_argument("--unit", default="", help="comma list of units to restrict to")
    a = ap.parse_args(argv)
    os.environ.setdefault("MWCC_TMP", "/var/tmp/w_main10/tmp")
    conn = sqlite3.connect(f"file:{a.verify}?mode=ro", uri=True)
    rows = conn.execute(
        "select unit, src, text_size from verify10 where ok=1 and secs=1"
        " order by unit, length(src)").fetchall()
    conn.close()
    want = {u.strip() for u in a.unit.split(",") if u.strip()}
    by: dict[str, list] = {}
    for unit, src, size in rows:
        if want and unit not in want:
            continue
        by.setdefault(unit, []).append((src, size))
    pend = pending_units()
    jobs = []
    for unit, cands in by.items():
        if unit in pend:
            print(f"skip (already pending): {unit}")
            continue
        for src, size in cands[:3]:
            jobs.append({"unit": unit, "src": src, "text_size": size})
    print(f"{len(by)} units, {len(jobs)} candidate sources to check")
    best: dict[str, dict] = {}
    t0 = time.time()
    with ProcessPoolExecutor(max_workers=max(1, a.jobs)) as pool:
        for i, r in enumerate(pool.map(check, jobs, chunksize=1), 1):
            if r["pass"] and r["unit"] not in best:
                best[r["unit"]] = r
            if i % 50 == 0:
                print(f"  {i}/{len(jobs)} {time.time()-t0:.0f}s pass={len(best)}", flush=True)
    manifest = []
    total = 0
    for unit, r in sorted(best.items(), key=lambda kv: -kv[1]["text_size"]):
        manifest.append({"unit": unit, "src": r["src"], "compiler": r["compiler"],
                         "flags": r["flags"], "text_size": r["text_size"],
                         "how": "objjoin"})
        total += r["text_size"]
    Path(a.out).write_text(json.dumps(manifest, indent=1))
    print(f"{len(manifest)} units, {total} B -> {a.out}")
    for u in sorted(best.values(), key=lambda r: -r["text_size"]):
        print(f"  {u['unit']:40s} {u['text_size']:6d}  {u['compiler']:10s} "
              f"{' '.join(u['flags'] or [])}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
