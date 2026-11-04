#!/usr/bin/env python3
"""w_auto_b: aligned instruction diff for one candidate recipe.

Prints the retail stream beside the candidate stream with difflib opcodes, so a wall
reads as "moved", "missing", "extra" instead of a raw byte offset. Also prints the
register-home map (retail saveregs vs candidate) and the frame sizes, which is where
most of these units stop.

    python3 tools/w_auto_b_diff.py main:auto_fn_8007B510_text /path/cand.cp \
        --compiler GC/1.3 --flags '-O4,p|-Cpp_exceptions|on' [--limit 60]
"""
from __future__ import annotations

import argparse
import difflib
import json
import os
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

import match as M  # noqa: E402
from w_auto_b_probe import _insns, measure  # noqa: E402


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("unit")
    ap.add_argument("source")
    ap.add_argument("--compiler", required=True)
    ap.add_argument("--flags", required=True)
    ap.add_argument("--limit", type=int, default=80)
    a = ap.parse_args(argv)
    flags = [p for p in a.flags.split("|") if p]
    os.environ.setdefault("SFA_NO_RECORD", "1")
    row = measure(a.unit, Path(a.source), a.compiler, flags)
    if not row.get("built"):
        print(row.get("error"))
        return 1
    print(f"pct {row['pct']:.2f} words_off {row['words_off']}/{row['retail_words']} "
          f"len {row['cand_len']}/{row['retail_len']} sim {row['sim']:.3f} "
          f"sec_ok {row['sections_ok']} reloc {row['reloc_equal']} "
          f"defined_ok {row['defined_ok']}")
    if row["section_diff"]:
        print("sections: " + ", ".join(row["section_diff"]))
    stem = a.unit.rpartition(":")[2] or a.unit
    retail = M.unit_paths(row["module"], stem)["retail"]
    ri, ci = _insns(retail), _insns(Path(row["obj"]))
    sm = difflib.SequenceMatcher(None, ri, ci, autojunk=False)
    shown = 0
    for tag, i1, i2, j1, j2 in sm.get_opcodes():
        if tag == "equal":
            continue
        print(f"--- {tag} retail[{i1}:{i2}] cand[{j1}:{j2}]")
        for k in range(max(i2 - i1, j2 - j1)):
            r = ri[i1 + k] if i1 + k < i2 else ""
            c = ci[j1 + k] if j1 + k < j2 else ""
            print(f"  {i1 + k:5d} {r:34s} | {j1 + k:5d} {c}")
        shown += 1
        if shown >= a.limit:
            print(f"... ({len([t for t in sm.get_opcodes() if t[0] != 'equal'])} hunks total)")
            break
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
