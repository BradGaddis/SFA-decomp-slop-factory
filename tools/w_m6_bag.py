#!/usr/bin/env python3
"""w_m6: mnemonic multiset (bag) plus sequence alignment for one candidate.

Authoring is two questions: does the body contain the same *instructions* (bag), and are
they in the same *order* (alignment)? The positional score answers neither. This prints
both, using the project's own compiler wrapper and the unit's retail split object.

    python3 tools/w_m6_bag.py --unit m6:fn_10_2368 --source cand.c \
        --flags "-O4,p -sdata 0 -sdata2 0"

Exit 0 when the bag is empty (no missing, no extra mnemonics).
"""
from __future__ import annotations

import argparse
import collections
import shlex
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402
import insn_diff as D  # noqa: E402


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--unit", required=True)
    ap.add_argument("--source", required=True)
    ap.add_argument("--compiler", default="GC/1.3")
    ap.add_argument("--flags", default="")
    ap.add_argument("--context", type=int, default=2)
    ap.add_argument("--no-align", action="store_true")
    a = ap.parse_args(argv)

    module, _, stem = a.unit.rpartition(":")
    if not stem:
        module, stem = "main", a.unit
    retail = M.unit_paths(module, stem)["retail"]
    flags = shlex.split(a.flags) if a.flags else M.default_flags(module)
    src = Path(a.source)
    out = ROOT / "build" / "scratch" / "w_m6_bag" / (src.stem + ".o")
    ok, log = M.build(src, out, a.compiler, flags)
    if not ok:
        print(log[-1500:], file=sys.stderr)
        return 2
    ca = collections.Counter(x.split()[0] for x in D.instructions(out) if x.split())
    ra = collections.Counter(x.split()[0] for x in D.instructions(retail) if x.split())
    miss = ra - ca
    extra = ca - ra
    print(f"bag miss={sum(miss.values())} extra={sum(extra.values())} "
          f"words={sum(ca.values())}/{sum(ra.values())}")
    if miss:
        print("  missing:", dict(sorted(miss.items())))
    if extra:
        print("  extra:  ", dict(sorted(extra.items())))
    if not a.no_align:
        print(D.align(out, retail, context=a.context))
    return 0 if not miss and not extra else 1


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
