#!/usr/bin/env python3
"""Compile one source file and print its .text disassembly next to retail's.

    python3 tools/w_foldwall_show.py --unit main:fn_801BBB6C \
        --source scratch/work/w_foldwall/src/t_t11.c --compiler GC/1.3 --flags '-O1,p'

`insn_diff --align` prints the edit script; this prints both instruction streams in full,
which is what a dead-block or register-choice question actually needs.
"""
from __future__ import annotations

import argparse
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--unit", required=True)
    ap.add_argument("--source", required=True)
    ap.add_argument("--compiler", default="GC/1.3")
    ap.add_argument("--flags", default="-O4,p")
    a = ap.parse_args(argv)
    import match as M  # noqa: PLC0415
    import insn_diff  # noqa: PLC0415

    module, _, stem = a.unit.rpartition(":")
    if not stem:
        module, stem = "main", a.unit
    retail = M.unit_paths(module, stem)["retail"]
    obj = Path(tempfile.mkdtemp(prefix="fws-")) / "c.o"
    ok, log = M.build(Path(a.source).resolve(), obj, a.compiler, a.flags.split())
    if not ok:
        print(log[-1500:])
        return 1
    ca = insn_diff.instructions(obj)
    ra = insn_diff.instructions(retail)
    cb = M.section_bytes(obj).get(".text", b"")
    rb = M.section_bytes(retail).get(".text", b"")
    print(f"candidate {len(cb)} B, retail {len(rb)} B, "
          f"{'TEXT EQUAL' if cb == rb else 'differ'}")
    for i in range(max(len(ca), len(ra))):
        c = ca[i] if i < len(ca) else ""
        r = ra[i] if i < len(ra) else ""
        mark = "  " if c == r else "->"
        print(f"{i * 4:04X} {mark} R {r:28s} C {c}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
