#!/usr/bin/env python3
"""Compile one candidate source and print the exact differing words against retail.

    python3 tools/w_big_diff.py main:auto_fn_800B8C50_text <src.c> [--compiler GC/1.3]
                                [--flags "-O4,p -Cpp_exceptions on"] [--runs]

Prints pct, length, and each mismatching run as candidate|retail disassembly, so a
residual can be classified (allocation, schedule, or shape) without re-deriving it.
"""
from __future__ import annotations

import argparse
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

import match as M  # noqa: E402
from capstone import CS_ARCH_PPC, CS_MODE_32, CS_MODE_BIG_ENDIAN, Cs  # noqa: E402


def main(argv):
    ap = argparse.ArgumentParser()
    ap.add_argument("unit")
    ap.add_argument("source")
    ap.add_argument("--compiler", default="GC/1.3")
    ap.add_argument("--flags", default="-O4,p -Cpp_exceptions on")
    ap.add_argument("--post", default="")
    ap.add_argument("--context", type=int, default=0)
    a = ap.parse_args(argv)

    from handlers.lanes import prepare_candidate
    flags = a.flags.split()
    out = prepare_candidate(a.unit, a.source, a.compiler, flags, a.post)
    if not out.get("built"):
        print("COMPILE FAILED")
        print((out.get("error") or "")[-3000:])
        return 2
    score = out.get("score") or {}
    print(f"pct {score.get('pct'):.4f}  reloc_equal {score.get('reloc_equal')} "
          f"sections {score.get('sections')}")
    mod, _, stem = a.unit.rpartition(":")
    if not stem:
        mod, stem = "main", a.unit
    retail = M.unit_paths(mod, stem)["retail"]
    ca = M.section_bytes(Path(out["obj"])).get(".text") or b""
    cb = M.section_bytes(Path(retail)).get(".text") or b""
    print(f"len cand {len(ca)} retail {len(cb)}")
    md = Cs(CS_ARCH_PPC, CS_MODE_32 | CS_MODE_BIG_ENDIAN)
    md.detail = False

    def dec(code, off):
        r = list(md.disasm(code[off:off + 4], off))
        return (r[0].mnemonic, r[0].op_str) if r else (".byte", "")

    runs, cur = [], []
    for i in range(0, min(len(ca), len(cb)), 4):
        if ca[i:i + 4] != cb[i:i + 4]:
            cur.append(i)
        elif cur:
            runs.append(cur)
            cur = []
    if cur:
        runs.append(cur)
    print(f"diffs {sum(len(r) for r in runs)} words in {len(runs)} runs")
    for r in runs:
        print("--- " + " ".join(hex(x) for x in r[:8]) + (" ..." if len(r) > 8 else ""))
        for o in r:
            cm, co = dec(ca, o)
            rm, ro = dec(cb, o)
            print("  %04x cand %-8s %-26s | retail %-8s %s" % (o, cm, co, rm, ro))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
