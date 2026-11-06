#!/usr/bin/env python3
"""One candidate, one verdict, the first differing instructions - the hand-authoring loop.

`unit_sections` answers "is it installable"; `insn_diff` answers "which word is wrong", and it
needs `PYTHONPATH=tools/mcp` to import the handler module it uses. Hand-authoring pays that
setup and a second compile per attempt, which is why this exists: it compiles once, judges
with the installer's bar, and prints the residual against the same object it judged.

    python3 tools/w_small2_try.py main:fn_8020049C scratch/work/w_small2/auth/fn_8020049C.c
    python3 tools/w_small2_try.py m4:fn_8_2BD4 <src> --flags "-O4,p -proc 604"
"""
from __future__ import annotations

import argparse
import io
import sys
from contextlib import redirect_stdout
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

import insn_diff  # noqa: E402
import match as M  # noqa: E402
from unit_sections import one, parse_flags  # noqa: E402


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("unit")
    ap.add_argument("source")
    ap.add_argument("--compiler", default=None)
    ap.add_argument("--flags", default="")
    ap.add_argument("--limit", type=int, default=12)
    a = ap.parse_args(argv)
    import w_small2_registry as R
    comp, extras = R.home(a.unit)
    compiler = a.compiler or comp
    flags = parse_flags(a.flags) if a.flags else list(extras)
    flags = M.with_module_flags(a.unit.split(":", 1)[0], flags)
    buf = io.StringIO()
    with redirect_stdout(buf):
        rc = one(a.unit, a.source, compiler, flags, "")
    print(buf.getvalue().strip())
    if rc == 0:
        print(f"recipe: {compiler} {' '.join(flags)}")
        return 0
    module, _, stem = a.unit.rpartition(":")
    built = M.build(Path(a.source), Path(M.unit_paths(module, stem)["obj"]), compiler, flags)
    if not built[0]:
        print(built[1][-600:])
        return 1
    d = insn_diff.diff(M.unit_paths(module, stem)["obj"],
                       M.unit_paths(module, stem)["retail"], a.limit)
    print(f"text {d['text_pct']:.2f}%  size {d['candidate_bytes']}/{d['retail_bytes']}  "
          f"diff words {d['difference_count']}")
    for row in d["first_differences"]:
        print(f"  {row['offset']:>6}  retail: {row['retail']:<28} cand: {row['candidate']}")
    print(f"recipe: {compiler} {' '.join(flags)}")
    return 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
