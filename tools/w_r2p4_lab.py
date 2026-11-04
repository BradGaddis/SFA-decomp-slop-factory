#!/usr/bin/env python3
"""Workbench for one candidate: compile it, score it, and show the aligned divergence.

    python3 tools/w_r2p4_lab.py main:fn_801A0F3C /tmp/x.c --compiler GC/2.6 --flags "-O4,p"
    python3 tools/w_r2p4_lab.py main:fn_801A0F3C /tmp/x.c --asm          # retail listing only

The compile goes through the install chain (module flags, post chain), so what this prints
is what an install would see. `--asm` prints the retail `.s` with byte offsets.
"""
from __future__ import annotations

import argparse
import json
import os
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))
os.environ.setdefault("SFA_NO_RECORD", "1")


def retail_asm(module: str, stem: str) -> str:
    import match as M
    p = M.unit_paths(module, stem)["asm"]
    return p.read_text() if p.is_file() else f"(no asm at {p})"


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("unit")
    ap.add_argument("source", nargs="?")
    ap.add_argument("--compiler", default=None)
    ap.add_argument("--flags", default="")
    ap.add_argument("--asm", action="store_true", help="print the retail listing instead")
    ap.add_argument("--words", type=int, default=40)
    a = ap.parse_args(argv)
    module, _, stem = a.unit.rpartition(":")
    if not stem:
        module, stem = "main", a.unit
    if a.asm:
        print(retail_asm(module, stem))
        return 0
    if not a.source:
        ap.error("need a source, or --asm")
    import re
    raw = [t for chunk in re.split(r",(?=-)", a.flags) for t in chunk.split()]
    flags = raw or None
    from handlers.lanes import prepare_candidate
    import insn_diff as D
    import match as M
    res = prepare_candidate(a.unit, a.source, a.compiler, flags)
    if not res.get("built"):
        print("NOMATCH compile failed:\n" + (res.get("error") or "")[-2000:])
        return 1
    retail = M.unit_paths(module, stem)["retail"]
    cand = Path(res["obj"])
    sc = res.get("score") or {}
    print(f"{a.unit} compiler={res.get('compiler')} flags={res.get('flags')}")
    print(f"pct={sc.get('pct')} reloc_equal={sc.get('reloc_equal')} "
          f"retail={len(M.section_bytes(retail).get('.text') or b'')} "
          f"cand={len(M.section_bytes(cand).get('.text') or b'')}")
    secs = {}
    ca, cb = M.section_bytes(cand), M.section_bytes(retail)
    for k in sorted(set(ca) | set(cb)):
        if ca.get(k) != cb.get(k):
            secs[k] = f"{len(ca.get(k) or b'')}/{len(cb.get(k) or b'')}"
    print("section diffs:", secs or "none")
    print()
    print(D.align(cand, retail, context=2))
    print()
    d = D.diff(cand, retail, limit=a.words)
    print(f"word diffs {d['difference_count']} of {d['retail_bytes']//4}")
    for r in d["first_differences"]:
        print(f"  {r['offset']}  R {r['retail']}")
        print(f"  {r['offset']}  C {r['candidate']}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
