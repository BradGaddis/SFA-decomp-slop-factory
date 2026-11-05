#!/usr/bin/env python3
"""Objective for the tu_c16 reconstruction: instruction-level agreement with retail,
measured *per switch arm* (so an early shift does not poison the rest).

    python3 tools/w_ec8_score.py <src> [--compiler GC/1.3] [--flags ...] [--quiet]
"""
from __future__ import annotations

import argparse
import difflib
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

import match as M  # noqa: E402
import w_ec8_map as MAP  # noqa: E402
from tools.w_ec8_armdiff import jumptable  # noqa: E402
from tools.w_ec8_diff import disasm, norm  # noqa: E402


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("source")
    ap.add_argument("--compiler", default="GC/1.3")
    ap.add_argument("--flags", default="-O4,p,-Cpp_exceptions,on")
    ap.add_argument("--quiet", action="store_true")
    a = ap.parse_args(argv[1:])
    extra = [f for f in re.split(r",(?=-)", a.flags) if f]
    out = __import__("tools.mcp.handlers.lanes", fromlist=["x"]).prepare_candidate(
        "main:tu_c16", a.source, a.compiler, extra, "")
    if not out.get("built"):
        print("DOES NOT COMPILE\n" + (out.get("error") or "")[-1500:])
        return 1
    cand = Path(out["obj"])
    retail = M.unit_paths("main", "tu_c16")["retail"]
    cj = jumptable(cand)
    rj = {k: v for k, v in enumerate(MAP.jumptable())}
    ca, ra = disasm(cand), disasm(retail)
    clen = len(M.section_bytes(cand)[".text"])
    rvals = sorted(set(rj.values()))
    order = sorted(cj, key=lambda k: cj[k])
    total = matched = 0
    arms_ok = []
    for idx, k in enumerate(order):
        c0 = cj[k]
        c1 = cj[order[idx + 1]] if idx + 1 < len(order) else clen
        r0 = rj[k]
        nxt = [v for v in rvals if v > r0]
        r1 = nxt[0] if nxt else len(M.section_bytes(retail)[".text"])
        cA = [(ad, t, r) for ad, t, r in ca if c0 <= ad < c1]
        rA = [(ad, t, r) for ad, t, r in ra if r0 <= ad < r1]
        cn = [norm(t + r) for _, t, r in cA]
        rn = [norm(t + r) for _, t, r in rA]
        sm = difflib.SequenceMatcher(None, cn, rn, autojunk=False)
        m = sum(i2 - i1 for t, i1, i2, j1, j2 in sm.get_opcodes() if t == "equal")
        total += len(rA)
        matched += m
        if m == len(rA) and len(cA) == len(rA):
            arms_ok.append(f"{k:#x}")
        elif not a.quiet:
            print(f"  case {k:#04x}: {m}/{len(rA)} retail insns matched "
                  f"(cand {len(cA)})")
    print(f"per-arm matched instructions {matched}/{total} = {100.0*matched/max(total,1):.2f}% "
          f"| cand text {clen} / retail {len(M.section_bytes(retail)['.text'])} B "
          f"| exact arms {len(arms_ok)}/{len(order)}: {' '.join(arms_ok)}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv))
