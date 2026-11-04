#!/usr/bin/env python3
"""Compile several in-memory source variants for one unit and rank them.

Hand-editing a candidate and re-running the whole lattice is the expensive loop; most of the
time the question is "does this one spelling move the residual word". This takes a directory of
variant sources (named <unit>__*.c) or a list of bodies and prints one line per variant.

    python3 tools/w_part4_variants.py main:fn_801D87CC --dir /var/tmp/w_part4/var/fn_801D87CC
"""
from __future__ import annotations

import argparse
import concurrent.futures as cf
import itertools
import json
import os
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
os.environ.setdefault("SFA_NO_RECORD", "1")
os.environ.setdefault("MWCC_TMP", "/var/tmp/w_part4/tmp")

import match as M  # noqa: E402
import insn_diff  # noqa: E402
from w_part4_try import split_flags  # noqa: E402


def score_one(unit: str, source: Path, comp: str, flags: list[str]) -> dict:
    module, name = (unit.split(":", 1) if ":" in unit else ("main", unit))
    eff = M.with_module_flags(module, flags)
    retail = M.unit_paths(module, name)["retail"]
    tmpdir = tempfile.mkdtemp(prefix="p4v-", dir="/var/tmp/w_part4")
    obj = Path(tmpdir) / f"{name}.o"
    ok, log, used = M.build_like_install(source, obj, comp, eff, retail)
    if not ok:
        return {"unit": unit, "src": source.name, "compiler": comp,
                "flags": ",".join(eff), "built": False, "error": log[-300:]}
    s = M.score(module, name, obj)
    d = insn_diff.diff(obj, retail, 8)
    return {"unit": unit, "src": source.name, "compiler": comp,
            "flags": ",".join(used), "built": True, "pct": s["pct"], "ok": s["ok"],
            "reloc_equal": s.get("reloc_equal"), "ndiff": d["difference_count"],
            "size": d["candidate_bytes"] == d["retail_bytes"],
            "first": d["first_differences"][:4]}


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("unit")
    ap.add_argument("--dir", required=True)
    ap.add_argument("--compilers", nargs="*", default=["GC/2.6", "GC/1.3"])
    ap.add_argument("--sets", default="-O4,p")
    ap.add_argument("--jobs", type=int, default=3)
    ap.add_argument("--json", action="store_true")
    a = ap.parse_args(argv)
    files = sorted(Path(a.dir).glob("*.c")) + sorted(Path(a.dir).glob("*.cp"))
    if not files:
        print(f"no variants in {a.dir}")
        return 2
    grid = list(itertools.product(files, a.compilers,
                                  [split_flags(s) for s in a.sets.split(";") if s]))
    rows = []
    with cf.ThreadPoolExecutor(max_workers=a.jobs) as ex:
        futs = [ex.submit(score_one, a.unit, f, c, fl) for f, c, fl in grid]
        for fut in cf.as_completed(futs):
            rows.append(fut.result())
    rows.sort(key=lambda r: (-(r.get("pct") or 0), r.get("ndiff") or 999))
    if a.json:
        print(json.dumps(rows, indent=1))
        return 0
    for r in rows:
        if not r["built"]:
            print(f"  {r['src']:<28} {r['compiler']:<9} NOBUILD {r['error'][:90]}")
            continue
        tag = "EXACT" if r["ok"] else f"{r['pct']:.2f}%"
        print(f"  {r['src']:<28} {r['compiler']:<9} {r['flags']:<16} {tag:<8} "
              f"reloc={'y' if r['reloc_equal'] else 'n'} nd={r['ndiff']}")
        for d in r["first"]:
            print(f"      {d['offset']} R {d['retail']:<32} C {d['candidate']}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
