#!/usr/bin/env python3
"""Repair near-miss objects: for each unit whose compiled object is a few words from
retail, search the compiler and flag ladder for the recipe that closes it.

The exact object join proves which units already exist on disk as retail bytes. What
it cannot see is the object that differs by one instruction: that object's source is
usually still on disk, and the *only* thing between it and a match is often the
compiler version or one `-opt` axis, because MWCC's epilogue placement, store
scheduling and addend folding all move with the recipe (measured on fn_8013E0B8:
GC/1.3 leaves the epilogue two words out of order, GC/1.2.5n is byte-exact).

A source is a candidate for a unit when its basename matches the object's basename
(or the unit's), which is how every wave in this tree names its work.

    python3 tools/w_main10_nearrepair.py --db /var/tmp/w_main10/near6.db \
        --out /var/tmp/w_main10/near_manifest.json --jobs 8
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

COMPILERS = ["GC/1.2.5n", "GC/1.3", "GC/1.3.2", "GC/1.0", "GC/2.6", "GC/3.0a3",
             "GC/1.1p1", "GC/1.2.5", "GC/1.3.2r", "GC/2.0", "GC/2.5", "GC/2.7",
             "GC/3.0a3.3", "GC/3.0a5"]
FLAGS = [["-O4,p"],
         ["-O4,p", "-Cpp_exceptions", "off"],
         ["-O4,s"],
         ["-O3,p"],
         ["-O4,p", "-opt", "noloop"],
         ["-O4,p", "-opt", "nocse", "-opt", "nopropagation"],
         ["-O4,p", "-schedule", "off"],
         ["-O4,p", "-fp_contract", "off"]]


def src_index(roots: list[str]) -> dict[str, list[str]]:
    idx: dict[str, list[str]] = {}
    for root in roots:
        for dirpath, dirnames, filenames in os.walk(root):
            for fn in filenames:
                if fn.endswith(".c") or fn.endswith(".cp"):
                    idx.setdefault(fn, []).append(os.path.join(dirpath, fn))
    return idx


def try_one(job: dict) -> dict:
    sys.path.insert(0, str(ROOT / "tools"))
    sys.path.insert(0, str(ROOT / "tools" / "mcp"))
    import match as M  # noqa: PLC0415
    from handlers.lanes import prepare_candidate  # noqa: PLC0415
    unit, src, comp, flags = job["unit"], job["src"], job["compiler"], job["flags"]
    try:
        out = prepare_candidate(unit, src, comp, flags, "")
    except Exception as exc:  # noqa: BLE001
        return {**job, "built": 0, "pct": -1, "note": str(exc)[:80]}
    if not out.get("built"):
        return {**job, "built": 0, "pct": -1, "note": "nobuild"}
    module, _, name = unit.partition(":")
    retail = M.unit_paths(module, name)["retail"]
    a = M.section_bytes(Path(out["obj"]))
    b = M.section_bytes(retail)
    secs = not [k for k in set(a) | set(b) if a.get(k) != b.get(k)]
    s = out.get("score") or {}
    return {**job, "built": 1, "pct": s.get("pct") or 0.0,
            "ok": bool(s.get("ok")) and secs, "secs": secs,
            "reloc": bool(s.get("reloc_equal")), "note": ""}


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--db", default="/var/tmp/w_main10/near6.db")
    ap.add_argument("--out", default="/var/tmp/w_main10/near_manifest.json")
    ap.add_argument("--roots", nargs="*", default=["/var/tmp"])
    ap.add_argument("--jobs", type=int, default=8)
    ap.add_argument("--max-dist", type=int, default=6)
    ap.add_argument("--min-bytes", type=int, default=96)
    ap.add_argument("--units", default="")
    ap.add_argument("--limit", type=int, default=0)
    ap.add_argument("--gate", type=float, default=99.0,
                    help="only run the wide ladder when the first pass is at least this")
    a = ap.parse_args(argv)
    os.environ.setdefault("MWCC_TMP", "/var/tmp/w_main10/tmp")
    conn = sqlite3.connect(f"file:{a.db}?mode=ro", uri=True)
    rows = conn.execute(
        "select unit, text_size, min(dist) d, min(path) from near10"
        " where retail=0 and dist>0 and dist<=? and text_size>=?"
        " group by unit order by text_size desc", (a.max_dist, a.min_bytes)).fetchall()
    conn.close()
    want = {u.strip() for u in a.units.split(",") if u.strip()}
    if want:
        rows = [r for r in rows if r[0] in want]
    if a.limit:
        rows = rows[:a.limit]
    print(f"{len(rows)} near units with dist<= {a.max_dist}")
    idx = src_index(a.roots)
    print(f"{len(idx)} source basenames indexed")
    jobs = []
    plan = []
    for unit, size, d, path in rows:
        stem = Path(path).name[:-2]
        base = stem.split("__")[0]
        name = unit.split(":", 1)[1]
        cands = []
        for key in (f"{base}.c", f"{stem}.c", f"{name}.c"):
            for p in idx.get(key, [])[:2]:
                cands.append(p)
        # keep unique, prefer paths mentioning the unit or the object's directory
        seen = set()
        uniq = []
        for p in cands:
            if p in seen:
                continue
            seen.add(p)
            uniq.append(p)
        if not uniq:
            continue
        plan.append((unit, size, d, uniq[:3]))
        for src in uniq[:3]:
            for comp in COMPILERS[:4]:
                for fl in FLAGS[:4]:
                    jobs.append({"unit": unit, "src": src, "compiler": comp,
                                 "flags": fl, "text_size": size})
    print(f"{len(plan)} units, {len(jobs)} first-pass compiles")
    best: dict[str, dict] = {}
    t0 = time.time()
    with ProcessPoolExecutor(max_workers=max(1, a.jobs)) as pool:
        for i, r in enumerate(pool.map(try_one, jobs, chunksize=4), 1):
            if r["pct"] >= 0:
                cur = best.get(r["unit"])
                if cur is None or r["pct"] > cur["pct"]:
                    best[r["unit"]] = r
            if i % 200 == 0:
                print(f"  {i}/{len(jobs)} {time.time()-t0:.0f}s "
                      f"exact={sum(1 for b in best.values() if b.get('ok'))}", flush=True)
    exact = {u: b for u, b in best.items() if b.get("ok")}
    print(f"first pass: {len(exact)} exact of {len(plan)} units")
    # widen only where the first pass was close
    wide = [u for u, b in best.items() if u not in exact and b["pct"] >= a.gate]
    if wide:
        jobs2 = []
        byunit = {p[0]: p for p in plan}
        for unit in wide:
            _, size, d, srcs = byunit[unit]
            for src in srcs:
                for comp in COMPILERS:
                    for fl in FLAGS:
                        jobs2.append({"unit": unit, "src": src, "compiler": comp,
                                      "flags": fl, "text_size": size})
        print(f"widening {len(wide)} units -> {len(jobs2)} compiles")
        with ProcessPoolExecutor(max_workers=max(1, a.jobs)) as pool:
            for i, r in enumerate(pool.map(try_one, jobs2, chunksize=4), 1):
                if r["pct"] > best[r["unit"]]["pct"]:
                    best[r["unit"]] = r
                if i % 400 == 0:
                    print(f"  wide {i}/{len(jobs2)} "
                          f"exact={sum(1 for b in best.values() if b.get('ok'))}",
                          flush=True)
    out = []
    total = 0
    for unit, b in sorted(best.items(), key=lambda kv: -kv[1]["text_size"]):
        if not b.get("ok"):
            continue
        out.append({"unit": unit, "src": b["src"], "compiler": b["compiler"],
                    "flags": b["flags"], "text_size": b["text_size"],
                    "how": "nearobj+ladder"})
        total += b["text_size"]
    Path(a.out).write_text(json.dumps(out, indent=1))
    print(f"{len(out)} units, {total} B -> {a.out}")
    for e in out:
        print(f"  {e['unit']:40s} {e['text_size']:6d} {e['compiler']:10s} "
              f"{' '.join(e['flags'])}")
    near = [(u, b['pct']) for u, b in best.items() if not b.get('ok')]
    near.sort(key=lambda x: -x[1])
    print("closest misses:")
    for u, p in near[:15]:
        print(f"  {p:7.2f} {u}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
