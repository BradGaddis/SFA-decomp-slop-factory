#!/usr/bin/env python3
"""w_tri_small_diff.py - alignment-aware word diff of one candidate against one retail unit.

poolgrind_probe prints a positionally aligned listing, so one extra instruction in the
middle reports every later word as wrong.  This reports the opcode-edit count instead
(the same metric w_rel10_mbg uses) plus the first few real diff blocks, which is what
tells you whether a body is two instructions from closing or structurally wrong.

    python3 tools/w_tri_small_diff.py mbg0:fn_19_8600 cand.c [--flags "..."] [--blocks 6]
"""
from __future__ import annotations

import argparse
import difflib
import os
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import match as M  # noqa: E402

TMP = Path(os.environ.get("MWCC_TMP", "/var/tmp/w_tri_small/tmp"))
DEF = ["-O4,p", "-sdata", "0", "-sdata2", "0", "-use_lmw_stmw", "off"]


def words(b: bytes) -> list[bytes]:
    return [b[i:i + 4] for i in range(0, len(b) - len(b) % 4, 4)]


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("unit")
    ap.add_argument("src")
    ap.add_argument("--flags", default="")
    ap.add_argument("--compiler", default="GC/1.3")
    ap.add_argument("--blocks", type=int, default=8)
    a = ap.parse_args(argv)
    module, _, name = a.unit.partition(":")
    if not name:
        module, name = "main", module
    retail = M.unit_paths(module, name)["retail"]
    rw = words(M.section_bytes(retail).get(".text", b""))
    obj = TMP / f"{module}__{name}.o"
    obj.parent.mkdir(parents=True, exist_ok=True)
    flags = a.flags.split() if a.flags else DEF
    ok, log = M.build(Path(a.src), obj, a.compiler, M.with_module_flags(module, flags))
    if not ok:
        print("COMPILE FAILED\n" + log[-1200:])
        return 2
    cw = words(M.section_bytes(obj).get(".text", b""))
    sm = difflib.SequenceMatcher(a=rw, b=cw, autojunk=False)
    edits = sum(max(i2 - i1, j2 - j1) for t, i1, i2, j1, j2 in sm.get_opcodes() if t != "equal")
    print(f"retail {len(rw)} words, candidate {len(cw)} words, edits {edits}")
    shown = 0
    for t, i1, i2, j1, j2 in sm.get_opcodes():
        if t == "equal":
            continue
        if shown >= a.blocks:
            print(f"  ... ({edits} edits total)")
            break
        shown += 1
        print(f"  {t} retail[{i1}:{i2}] cand[{j1}:{j2}]")
        for k in range(max(i2 - i1, j2 - j1)):
            r = rw[i1 + k].hex() if i1 + k < i2 else "--------"
            c = cw[j1 + k].hex() if j1 + k < j2 else "--------"
            print(f"     {i1 + k:4d} R {r} | C {c}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
