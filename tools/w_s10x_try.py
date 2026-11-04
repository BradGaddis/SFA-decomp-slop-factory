#!/usr/bin/env python3
"""Compile one w_slice10x candidate and print the exact differing words.

The careful recipe (per-unit compiler and flags from config) belongs to the unit, not to
the wave, so it is read here rather than being retyped on every command.

    python3 tools/w_s10x_try.py main:fn_801D11A8 /var/tmp/w_s10x/src/fn_801D11A8.c
    python3 tools/w_s10x_try.py m4:fn_8_2BD4 cand.c --flags=-O4,p,-sdata,0,-sdata2,0
"""
from __future__ import annotations

import argparse
import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402

INV = Path("/var/tmp/w_s10x/inv.json")
WORK = Path("/var/tmp/w_s10x/obj")


def recipe(unit: str) -> tuple[str, list[str]]:
    rows = {r["unit"]: r for r in json.loads(INV.read_text())}
    r = rows.get(unit)
    if not r:
        raise SystemExit(f"{unit} is not in the slice inventory")
    return r["compiler"], list(r["flags"])


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("unit")
    ap.add_argument("source")
    ap.add_argument("--compiler", default=None)
    ap.add_argument("--flags", default=None, help="comma-joined mwcc flags")
    ap.add_argument("--limit", type=int, default=40)
    ap.add_argument("--quiet", action="store_true")
    a = ap.parse_args()
    comp, fl = recipe(a.unit)
    if a.compiler:
        comp = a.compiler
    if a.flags is not None:
        fl = [x for x in a.flags.split(",") if x]
    module, _, stem = a.unit.rpartition(":")
    if not stem:
        module, stem = "main", a.unit
    retail = M.unit_paths(module, stem)["retail"]
    WORK.mkdir(parents=True, exist_ok=True)
    obj = WORK / f"{module}__{stem}.o"
    ok, log, used = M.build_like_install(Path(a.source), obj, comp, fl, retail)
    if not ok:
        print(f"{a.unit}: COMPILE FAIL ({comp} {' '.join(used)})")
        print(log[-2500:])
        return 2
    sc = M.score(module, stem, obj, retail)
    bad = [k for k, v in sc.get("sections", {}).items() if v != "ok"]
    if sc.get("pct") == 100.0 and not bad and sc.get("reloc_equal"):
        print(f"{a.unit}: EXACT 100%  sections ok  reloc_equal  ({comp} {' '.join(used)})")
        return 0
    print(f"{a.unit}: pct {sc.get('pct'):.2f}  sections {bad or 'ok'}  reloc_equal {sc.get('reloc_equal')}"
          f"  ({comp} {' '.join(used)})")
    if not a.quiet:
        import insn_diff
        d = insn_diff.diff(obj, retail, limit=a.limit)
        for row in d.get("first_differences", []):
            print(f"  @{row['offset']}  R {row['retail']:44s} C {row['candidate']}")
        if not d.get("size_match"):
            print(f"  sizes: retail {d['retail_bytes']} B, candidate {d['candidate_bytes']} B,"
                  f" words off {d['difference_count']}")
        else:
            print(f"  words off {d['difference_count']} / {d['retail_bytes'] // 4}")
        for r in d.get("relocation_deltas", [])[:8]:
            print(f"  reloc {r}")
    return 1


if __name__ == "__main__":
    raise SystemExit(main())
