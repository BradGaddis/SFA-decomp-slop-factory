#!/usr/bin/env python3
"""Measure many w_slice10x candidates in one pass.

Each job is compiled with the unit's own registered recipe (overridable per job), scored
against retail, and reported with the words that differ. One process, N workers: the
per-unit loop that a human was running by hand cost more than the compiles.

Input JSON: [{"unit": "...", "source": "...", "compiler": "?", "flags": ["-O4,p"]}, ...]
"""
from __future__ import annotations

import argparse
import concurrent.futures
import json
import sys
import traceback
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402

INV = Path("/var/tmp/w_s10x/inv.json")
WORK = Path("/var/tmp/w_s10x/obj")


def load_recipe() -> dict:
    return {r["unit"]: r for r in json.loads(INV.read_text())}


def run_job(job: dict, recipes: dict) -> dict:
    unit = job["unit"]
    module, _, stem = unit.rpartition(":")
    if not stem:
        module, stem = "main", unit
    reg = recipes.get(unit) or {}
    comp = job.get("compiler") or reg.get("compiler") or "GC/1.3"
    fl = job.get("flags") or reg.get("flags") or ["-O4,p"]
    retail = M.unit_paths(module, stem)["retail"]
    WORK.mkdir(parents=True, exist_ok=True)
    tag = job.get("tag") or ""
    obj = WORK / f"{module}__{stem}{('_' + tag) if tag else ''}.o"
    src = Path(job["source"])
    try:
        ok, log, used = M.build_like_install(src, obj, comp, fl, retail)
    except Exception:
        return {"unit": unit, "tag": tag, "error": traceback.format_exc()[-600:]}
    if not ok:
        return {"unit": unit, "tag": tag, "compile_error": log[-900:], "compiler": comp, "flags": used}
    sc = M.score(module, stem, obj, retail)
    bad = [k for k, v in sc.get("sections", {}).items() if v != "ok"]
    exact = sc.get("pct") == 100.0 and not bad and sc.get("reloc_equal")
    out = {"unit": unit, "tag": tag, "pct": sc.get("pct"), "sections": bad,
           "reloc_equal": sc.get("reloc_equal"), "exact": exact,
           "compiler": comp, "flags": used, "obj": str(obj), "source": str(src)}
    if not exact and job.get("diff", True):
        import insn_diff
        d = insn_diff.diff(obj, retail, limit=job.get("limit", 12))
        out["words_off"] = d["difference_count"]
        out["size_match"] = d["size_match"]
        out["diffs"] = [(r["offset"], r["retail"], r["candidate"]) for r in d["first_differences"]]
        if d["relocation_deltas"]:
            out["reloc_deltas"] = d["relocation_deltas"][:6]
    return out


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("jobs")
    ap.add_argument("--jobs", dest="workers", type=int, default=3)
    ap.add_argument("--json-out", default="")
    a = ap.parse_args()
    jobs = json.loads(Path(a.jobs).read_text())
    recipes = load_recipe()
    results = []
    with concurrent.futures.ThreadPoolExecutor(max_workers=a.workers) as pool:
        futs = {pool.submit(run_job, j, recipes): j for j in jobs}
        for f in concurrent.futures.as_completed(futs):
            results.append(f.result())
    order = {j["unit"] + "|" + (j.get("tag") or ""): i for i, j in enumerate(jobs)}
    results.sort(key=lambda r: order.get(r["unit"] + "|" + r.get("tag", ""), 0))
    exact = [r for r in results if r.get("exact")]
    for r in results:
        head = f"{r['unit']:<28}{r.get('tag',''):<10}"
        if r.get("exact"):
            print(f"{head} EXACT")
            continue
        if r.get("compile_error") or r.get("error"):
            print(f"{head} FAIL {str(r.get('compile_error') or r.get('error'))[-200:]}")
            continue
        print(f"{head} {r.get('pct', 0):6.2f}% off={r.get('words_off')} sz={r.get('size_match')}"
              f" sec={r.get('sections')} reloc={r.get('reloc_equal')}")
        for k, (off, rr, cc) in enumerate(r.get("diffs", [])[:6]):
            print(f"    {off} R {rr:<46} C {cc}")
    print(f"\n{len(exact)} exact of {len(results)}")
    if a.json_out:
        Path(a.json_out).write_text(json.dumps(results, indent=0))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
