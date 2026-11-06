#!/usr/bin/env python3
"""Fast authoring probe: compile one body and show the *aligned* distance to retail.

`match.score`'s positional percentage is the wrong instrument inside this band: a body
that is five instructions and two register homes away from retail scores 7 %, because one
early frame or branch difference shifts every later word. Authoring needs the alignment,
not the positional count.

    python3 tools/w_bulk_mid_probe.py --unit main:fn_801DD468 --src cand.c \\
        --compiler GC/1.3 --flags -O4,p [--hunks 12]

Prints: text bytes, positional pct, aligned hunk count, installable verdict, and the
first N alignment hunks (retail line vs candidate line).
"""
from __future__ import annotations

import argparse
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

import insn_diff as D  # noqa: E402
import match as M  # noqa: E402
from unit_sections import parse_flags  # noqa: E402


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--unit", required=True)
    ap.add_argument("--src", required=True)
    ap.add_argument("--compiler", default="GC/1.3")
    ap.add_argument("--flags", default="-O4,p")
    ap.add_argument("--hunks", type=int, default=12)
    a = ap.parse_args()
    unit = a.unit
    module, bare = (unit.split(":", 1) if ":" in unit else ("main", unit))
    src = Path(a.src)
    flags = parse_flags(a.flags)
    d = ROOT / "scratch" / "work" / "w_bulk_mid" / "probe"
    d.mkdir(parents=True, exist_ok=True)
    obj = d / f"{bare}.o"
    if obj.exists():
        obj.unlink()
    ok, log = M.build(src, obj, a.compiler, M.with_module_flags(module, flags))
    if not ok:
        print("BUILD FAILED")
        print(log[-1200:])
        return 2
    r = M.score(module, bare, obj)
    retail = M.unit_paths(module, bare)["retail"]
    aligned = D.align(obj, retail)
    hunks = [ln for ln in aligned.splitlines() if ln.startswith("@@")]
    print(f"{unit}: text={len(M.section_bytes(obj).get('.text', b''))} "
          f"pct={r['pct']:.2f} ok={r['ok']} hunks={len(hunks)} "
          f"reloc={r['reloc_equal']}")
    if not r["ok"]:
        print(f"  sections={ {k: v for k, v in r['sections'].items() if v != 'ok'} }")
    for ln in aligned.splitlines()[:a.hunks * 6]:
        print(ln)
    return 0 if r["ok"] else 1


if __name__ == "__main__":
    raise SystemExit(main())
