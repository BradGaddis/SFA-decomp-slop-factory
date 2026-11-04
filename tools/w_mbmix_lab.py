#!/usr/bin/env python3
"""w_mbmix: compile a candidate and show the instruction-level diff against retail.

    python3 tools/w_mbmix_lab.py <module>:<unit> <candidate.c> [--compiler GC/1.3]
                                 [--flags="-O4,p -sdata 0 -sdata2 0"] [--n 12]

Prints the section verdict (via match.section_bytes), the first differing word, and an
aligned instruction diff so the next edit is a reading of two lines, not a re-derivation.
Exit 0 only when the unit is byte-exact in text and relocations.
"""
from __future__ import annotations

import argparse
import difflib
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import match as M  # noqa: E402

BIN = ROOT / "build" / "tools" / "binutils"


def _insns(obj: Path) -> list[str]:
    out = M.run([str(BIN / "powerpc-eabi-objdump"), "-d", "--no-show-raw-insn",
                 "-j", ".text", str(obj)]).stdout
    got = []
    for line in out.splitlines():
        m = re.match(r"^\s*[0-9a-f]+:\s+(\S+)\s*(.*)$", line)
        if m:
            op, rest = m.group(1), m.group(2).split("#")[0].strip()
            got.append(f"{op} {rest}".strip())
    return got


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("unit")
    ap.add_argument("source")
    ap.add_argument("--compiler", default="GC/1.3")
    ap.add_argument("--flags", default="-O4,p -sdata 0 -sdata2 0")
    ap.add_argument("--n", type=int, default=10)
    ap.add_argument("--quiet", action="store_true")
    a = ap.parse_args()
    module, _, stem = a.unit.rpartition(":")
    if not stem:
        module, stem = "main", a.unit
    src = Path(a.source)
    retail = Path(M.unit_paths(module, stem)["retail"])
    obj = Path("/var/tmp/w_mbmix/obj") / f"{module}__{stem}.o"
    flags = [f for f in a.flags.split() if f]
    ok, log = M.build(src, obj, a.compiler, flags)
    if not ok:
        print(f"compile failed:\n{log[-2000:]}")
        return 2
    ca, rb = M.section_bytes(obj), M.section_bytes(retail)
    diffs = [k for k in sorted(set(ca) | set(rb)) if ca.get(k) != rb.get(k)]
    sc = M.score(module, stem, obj)
    print(f"{a.unit}: pct {sc.get('pct')}  reloc_equal {sc.get('reloc_equal')} "
          f"text {len(ca.get('.text') or b'')}B vs {len(rb.get('.text') or b'')}B  "
          f"diffs {diffs}")
    if not diffs and sc.get("reloc_equal"):
        print("EXACT")
        return 0
    if a.quiet:
        return 1
    ci, ri = _insns(obj), _insns(retail)
    for i, (x, y) in enumerate(zip(ci, ri)):
        if x != y:
            print(f"first diff at insn {i}")
            break
    else:
        print(f"insn prefix equal, count {len(ci)} vs {len(ri)}")
    sm = difflib.SequenceMatcher(None, ci, ri, autojunk=False)
    shown = 0
    for tag, i1, i2, j1, j2 in sm.get_opcodes():
        if tag == "equal":
            continue
        print(f"--- {tag} cand[{i1}:{i2}] retail[{j1}:{j2}]")
        for k in range(i1, i2):
            print(f"  C {k:5d} {ci[k]}")
        for k in range(j1, j2):
            print(f"  R {k:5d} {ri[k]}")
        shown += 1
        if shown >= a.n:
            print("  ...")
            break
    return 1


if __name__ == "__main__":
    raise SystemExit(main())
