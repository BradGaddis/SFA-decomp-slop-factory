#!/usr/bin/env python3
"""Compiler/flag ladder for one authored body: find the recipe that matches.

The right compiler and flag set are per unit (the project's findings record
`-opt noloop`, `-opt nocse -opt nopropagation`, `-Cpp_exceptions off`,
`-O4,s` and the whole GC/1.0..GC/3.0a3 range). Hand-authoring without a ladder
is how a body that is one addressing mode away reads as 30 %.

    python3 tools/w_main10_ladder.py main:fn_X /path/body.c [--jobs 4]
"""
from __future__ import annotations

import argparse
import json
import os
import sys
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

BASE = [["-O4,p"], ["-O4,s"], ["-O3,p"], ["-O2,p"]]
EXTRA = [[], ["-opt", "noloop"], ["-opt", "nocse", "-opt", "nopropagation"],
         ["-opt", "nocommonsubs"], ["-opt", "nopeephole"],
         ["-Cpp_exceptions", "off"], ["-schedule", "off"],
         ["-opt", "noloop", "-opt", "nocse", "-opt", "nopropagation"]]


def compilers() -> list[str]:
    d = ROOT / "build" / "tools" / "compilers" / "GC"
    if not d.is_dir():
        return ["GC/1.3"]
    return [f"GC/{p.name}" for p in sorted(d.iterdir()) if (p / "mwcceppc.exe").is_file()]


def one(job: dict) -> dict:
    sys.path.insert(0, str(ROOT / "tools"))
    sys.path.insert(0, str(ROOT / "tools" / "mcp"))
    from handlers.lanes import prepare_candidate  # noqa: PLC0415
    try:
        out = prepare_candidate(job["unit"], job["src"], job["compiler"], job["flags"], "")
    except Exception as exc:  # noqa: BLE001
        return {**job, "pct": -1.0, "note": str(exc)[:80]}
    if not out.get("built"):
        return {**job, "pct": -1.0, "note": "nobuild"}
    s = out.get("score") or {}
    return {**job, "pct": s.get("pct") or 0.0, "ok": bool(s.get("ok")),
            "reloc": bool(s.get("reloc_equal")), "extra": s.get("extra_sections"),
            "note": ""}


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("unit")
    ap.add_argument("source")
    ap.add_argument("--jobs", type=int, default=4)
    ap.add_argument("--compilers", default="")
    ap.add_argument("--base", default="")
    ap.add_argument("--extra", default="")
    ap.add_argument("--top", type=int, default=12)
    a = ap.parse_args(argv)
    os.environ.setdefault("MWCC_TMP", "/var/tmp/w_main10/tmp")
    comps = a.compilers.split(",") if a.compilers else compilers()
    bases = [[x] for x in a.base.split(",")] if a.base else BASE
    extras = [x.split(",") for x in a.extra.split(";")] if a.extra else EXTRA
    jobs = []
    for c in comps:
        for b in bases:
            for e in extras:
                jobs.append({"unit": a.unit, "src": a.source, "compiler": c,
                             "flags": b + e})
    res = []
    with ProcessPoolExecutor(max_workers=max(1, a.jobs)) as pool:
        for r in pool.map(one, jobs, chunksize=1):
            res.append(r)
    res.sort(key=lambda r: -(r["pct"] or 0))
    for r in res[:a.top]:
        extra = r.get("extra") or []
        print(f"{r['pct']:7.2f} {'OK' if r.get('ok') else '  '} "
              f"{'R' if r.get('reloc') else ' '} {r['compiler']:10s} "
              f"{' '.join(r['flags'])}  extra={extra}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
