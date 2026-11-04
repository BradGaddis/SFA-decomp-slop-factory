#!/usr/bin/env python3
"""w_m89b: sweep a set of candidate sources across the compiler x flag grid, keep the exact ones.

A draft that reaches 90 % under one recipe is often exact under a neighbouring one, and the
grid is cheap compared with writing another body. `-sdata 0 -sdata2 0` is always present
because the slice is REL.

    python3 tools/w_m89b_sweep.py --list drafts.json [--jobs 3] [--json out.json]
    python3 tools/w_m89b_sweep.py --unit m8:fn_11_3A398 --src /path/x.c
"""
from __future__ import annotations

import argparse
import json
import sys
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

COMPILERS = ["GC/1.0", "GC/1.1p1", "GC/1.2.5n", "GC/1.3", "GC/1.3.2", "GC/2.6", "GC/3.0a3"]
BASE = ["-sdata", "0", "-sdata2", "0"]
OPTS = [
    ["-O4,p"],
    ["-O4,p", "-opt", "nocse"],
    ["-O4,p", "-opt", "nopropagation"],
    ["-O4,p", "-opt", "nocse", "-opt", "nopropagation"],
    ["-O4,p", "-func_align", "8"],
    ["-O4,p", "-use_lmw_stmw", "off"],
    ["-O3,p"],
    ["-O4,s"],
]


def one(job: dict) -> dict:
    from m89b_score import one as score  # noqa: PLC0415
    unit, src = job["unit"], job["src"]
    best = None
    for comp in COMPILERS:
        for opt in OPTS:
            if job.get("compiler") and comp != job["compiler"]:
                continue
            flags = list(opt) + BASE
            r = score(unit, src, comp, flags, job.get("post") or "")
            if not r.get("built"):
                continue
            if best is None or r["pct"] > best["pct"]:
                best = {"unit": unit, "src": src, "compiler": comp, "flags": flags,
                        "pct": r["pct"], "ok": r["ok"], "reloc": r["reloc_equal"],
                        "extra": r.get("extra_sections")}
            if r["ok"] and r.get("reloc_equal") and not r.get("extra_sections"):
                return {"unit": unit, "src": src, "compiler": comp, "flags": flags,
                        "pct": 100.0, "ok": True, "reloc": True, "extra": [], "hit": True}
    if best:
        best["hit"] = False
    return best or {"unit": unit, "src": src, "pct": 0.0, "hit": False}


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--list")
    ap.add_argument("--unit")
    ap.add_argument("--src")
    ap.add_argument("--jobs", type=int, default=3)
    ap.add_argument("--json", default="")
    a = ap.parse_args(argv)
    jobs = []
    if a.list:
        jobs = json.loads(Path(a.list).read_text())
    elif a.unit and a.src:
        jobs = [{"unit": a.unit, "src": a.src}]
    else:
        ap.error("need --list or --unit/--src")
    if a.json:
        Path(a.json).parent.mkdir(parents=True, exist_ok=True)
    with ProcessPoolExecutor(max_workers=max(1, a.jobs)) as pool:
        out = list(pool.map(one, jobs))
    out.sort(key=lambda r: -r.get("pct", 0))
    for r in out:
        tag = "EXACT" if r.get("hit") else "     "
        print(f"{tag} {r['unit']:16s} {r.get('pct', 0):6.2f} [{r.get('compiler')} "
              f"{' '.join(r.get('flags') or [])}] {r.get('src')}")
    print(f"hits {sum(1 for r in out if r.get('hit'))}/{len(out)}")
    if a.json:
        Path(a.json).write_text(json.dumps(out, indent=1) + "\n")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
