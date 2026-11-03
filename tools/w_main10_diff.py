#!/usr/bin/env python3
"""Side-by-side aligned instruction listing for a unit and a candidate source.

`insn_diff` prints context around replacements but repeats the neighbourhood and
is hard to read for a long body. This prints one line per aligned slot: a word
that matches shows once, a mismatch shows `R ...` then `C ...`, and insertions
and deletions show as unpaired lines. That is the working view when a body is
one missing `li` away and the positional score has collapsed to 5 %.

    python3 tools/w_main10_diff.py main:auto_fn_800F61B8_text /path/body.c
    python3 tools/w_main10_diff.py main:fn_X /path/body.c --first 3 --context 6
"""
from __future__ import annotations

import argparse
import difflib
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("unit")
    ap.add_argument("source")
    ap.add_argument("--compiler", default="")
    ap.add_argument("--flags", default="")
    ap.add_argument("--first", type=int, default=6, help="how many diff hunks to print")
    ap.add_argument("--context", type=int, default=3)
    ap.add_argument("--all", action="store_true")
    a = ap.parse_args(argv)
    from handlers.lanes import prepare_candidate  # noqa: PLC0415
    import insn_diff  # noqa: PLC0415
    import match as M  # noqa: PLC0415
    flags = a.flags.split(",") if a.flags else None
    out = prepare_candidate(a.unit, a.source, a.compiler or None, flags, "")
    if not out.get("built"):
        print(f"does not compile:\n{(out.get('error') or '')[-1500:]}")
        return 1
    s = out["score"]
    print(f"{a.unit}: pct={s.get('pct'):.2f} reloc_equal={s.get('reloc_equal')} "
          f"compiler={out.get('compiler')} flags={out.get('flags')}")
    cand = insn_diff._capstone(M.section_bytes(Path(out["obj"])).get(".text", b""))
    ret = insn_diff._capstone(M.section_bytes(Path(out["retail"])).get(".text", b""))
    print(f"retail {len(ret)} insns, candidate {len(cand)} insns")
    sm = difflib.SequenceMatcher(a=cand, b=ret, autojunk=False)
    shown = 0
    for tag, i1, i2, j1, j2 in sm.get_opcodes():
        if tag == "equal":
            if a.all:
                for k in range(i1, i2):
                    print(f"      {k*4:04X}  {ret[j1 + (k - i1)]}")
            continue
        if not a.all and shown >= a.first:
            print("  ... (use --all)")
            break
        shown += 1
        lo = max(0, i1 - a.context)
        print(f"@@ cand[{i1}:{i2}] retail[{j1}:{j2}] {tag}")
        for k in range(max(0, j1 - a.context), j1):
            print(f"      {k*4:04X}  {ret[k]}")
        for k in range(i1, i2):
            print(f"  C   {k*4:04X}  {cand[k]}")
        for k in range(j1, j2):
            print(f"  R   {k*4:04X}  {ret[k]}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
