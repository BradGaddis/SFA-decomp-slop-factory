#!/usr/bin/env python3
"""Compile one candidate body against its retail object and print the residual, aligned.

This is the hand-authoring loop. `insn_diff` prints a diff of two *objects*; the loop that
writes a body needs the same view keyed by a (unit, source, recipe) triple, with the
differing window wide enough to see which statement moved. One command per iteration, no
scratch files to manage, and the verdict is the same `build_like_install` retry the
installer uses so `-Cpp_exceptions on` cannot silently change the answer.

    python3 tools/w_finish_try.py main:fn_801D11A8 scratch/work/w_finish/src/fn_801D11A8.c
    python3 tools/w_finish_try.py <unit> <src> --compiler GC/1.3 --flags="-O4,p" --window 6
"""
from __future__ import annotations

import argparse
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

import insn_diff  # noqa: E402
import match as M  # noqa: E402
import w_finish_screen as S  # noqa: E402

TMP = ROOT / "scratch" / "work" / "w_finish" / "obj"


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("unit")
    ap.add_argument("source")
    ap.add_argument("--compiler", default="GC/2.6")
    ap.add_argument("--flags", default="-O4,p")
    ap.add_argument("--window", type=int, default=4, help="instructions shown around a diff")
    ap.add_argument("--max", type=int, default=40, help="differing instructions shown")
    ap.add_argument("--recipe-from-db", action="store_true",
                    help="use the best measured cell for this unit")
    a = ap.parse_args(argv)

    if a.recipe_from_db:
        c = S.conn()
        r = c.execute("select compiler, flags from w_finish_measure where unit=? "
                      "order by bad asc, pct desc limit 1", (a.unit,)).fetchone()
        if r:
            a.compiler, a.flags = r[0], r[1]

    mod, _, name = a.unit.rpartition(":")
    src = Path(a.source)
    retail = M.unit_paths(mod, name)["retail"]
    TMP.mkdir(parents=True, exist_ok=True)
    obj = TMP / f"try__{mod}__{name}.o"
    ok, log, used = M.build_like_install(src, obj, a.compiler, S.split_flags(a.flags), retail)
    if not ok:
        print(f"{a.unit}: does not compile ({a.compiler} {' '.join(S.split_flags(a.flags))})")
        print(log[-1200:])
        return 1
    tb = M.section_bytes(retail).get(".text", b"")
    cb = M.section_bytes(obj).get(".text", b"")
    words = min(len(tb), len(cb)) // 4
    bad = [i for i in range(words) if tb[i * 4:i * 4 + 4] != cb[i * 4:i * 4 + 4]]
    pct = 100.0 * (words - len(bad)) / words if words else 0.0
    print(f"{a.unit}: {pct:.2f}%  bad={len(bad) + abs(len(tb) - len(cb)) // 4}/"
          f"{len(tb) // 4}  {a.compiler} {' '.join(used)}")
    if not bad and len(tb) == len(cb):
        print("text exact - run tools/unit_sections.py for the verdict")
        return 0
    ta, ca = insn_diff.instructions(retail), insn_diff.instructions(obj)
    for i in bad[:a.max]:
        lo, hi = max(0, i - a.window), min(max(len(ta), len(ca)), i + a.window + 1)
        print(f"--- word {i}")
        for k in range(lo, hi):
            mark = ">>" if k in bad else "  "
            print(f" {mark} {k:4d} {ta[k] if k < len(ta) else '':30s} | "
                  f"{ca[k] if k < len(ca) else ''}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
