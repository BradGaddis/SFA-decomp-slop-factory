#!/usr/bin/env python3
"""Compare two objects by *mnemonic sequence*, ignoring which register was chosen.

`tools/insn_diff.py` aligns raw words, so one mis-chosen register upstream renames every
following instruction and the diff becomes unreadable even when the body is structurally
right. A hand reconstruction is judged in two steps: first the shape (does my statement
order produce the same opcodes?), then the registers. This prints step one.

    python3 tools/mnemonic_diff.py --unit main:fn_801D2324 --source /var/tmp/x.c
    python3 tools/mnemonic_diff.py --retail build/GF7E01/mbg0/obj/fn_19_8580.o --candidate x.o

The retail split object is `build/GF7E01/[<module>/]obj/<unit>.o`; the bare
`build/GF7E01/obj/<unit>.o` spelling only exists for main.
"""
from __future__ import annotations

import argparse
import difflib
import json
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402


def mnemonics(obj: Path, section: str = ".text") -> list[str]:
    out = M.run([str(M.BIN / "powerpc-eabi-objdump"), "-d", "--no-show-raw-insn",
                 f"--section={section}", str(obj)]).stdout
    ops = []
    for line in out.splitlines():
        m = re.match(r"^\s*[0-9a-f]+:\t(\S+)", line)
        if m:
            ops.append(m.group(1))
    return ops


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--unit")
    ap.add_argument("--source")
    ap.add_argument("--candidate")
    ap.add_argument("--retail")
    ap.add_argument("--compiler", default="GC/1.3")
    ap.add_argument("--flags", nargs="*", default=["-O4,p"])
    ap.add_argument("--limit", type=int, default=400)
    ap.add_argument("--quiet", action="store_true", help="only the ratio, no diff body")
    ap.add_argument("--matrix", action="store_true",
                    help="try every compiler x flag set and report opcode agreement for each; "
                         "separates 'my statement order is wrong' from 'wrong codegen settings'")
    args = ap.parse_args(argv)

    retail = Path(args.retail) if args.retail else None
    if args.unit:
        module, _, stem = args.unit.rpartition(":")
        if not stem:
            module, stem = "main", args.unit
        retail = retail or M.unit_paths(module, stem)["retail"]
    if retail is None:
        raise SystemExit("need --unit or --retail")

    cand = Path(args.candidate) if args.candidate else None
    if args.source and not args.matrix:
        out = ROOT / "build" / "scratch" / "mnemondiff" / (Path(args.source).stem + ".o")
        flags = args.flags if args.flags else ["-O4,p"]
        ok, log = M.build(Path(args.source), out, args.compiler, flags)
        if not ok:
            print(log[-1500:], file=sys.stderr)
            return 1
        cand = out
    a = mnemonics(retail)

    if args.matrix:
        if not args.source:
            raise SystemExit("--matrix needs --source")
        comps = ["GC/1.0", "GC/1.1p1", "GC/1.2.5n", "GC/1.2.5", "GC/1.3", "GC/1.3.2",
                 "GC/2.0", "GC/2.6", "GC/3.0a3"]
        flagsets = [["-O4,p"], ["-O3,p"], ["-O2,p"], ["-O4,s"], ["-O4,p", "-sdata", "0"],
                    ["-O4,p", "-Cpp_exceptions", "off"], ["-O4,p", "-use_lmsw_lmw", "on"]]
        rows = []
        out = ROOT / "build" / "scratch" / "mnemondiff" / (Path(args.source).stem + ".o")
        for comp in comps:
            for flags in flagsets:
                ok, _log = M.build(Path(args.source), out, comp, flags)
                if not ok:
                    continue
                b = mnemonics(out)
                sm = difflib.SequenceMatcher(a=a, b=b, autojunk=False)
                same = sum(blk.size for blk in sm.get_matching_blocks())
                rows.append((same, len(b), comp, " ".join(flags)))
        rows.sort(reverse=True)
        print(f"retail {len(a)} insns")
        for same, n, comp, flags in rows[:12]:
            print(f"  {same:4d}/{len(a):4d} cand {n:4d}  {comp:<10} {flags}")
        return 0

    if cand is None:
        raise SystemExit("need --source or --candidate")
    b = mnemonics(cand)
    sm = difflib.SequenceMatcher(a=a, b=b, autojunk=False)
    same = sum(block.size for block in sm.get_matching_blocks())
    sys.stderr.write(f"retail {len(a)} insns, candidate {len(b)} insns, "
                     f"opcode-sequence agreement {same}/{max(len(a), 1)} "
                     f"({100.0 * same / max(len(a), 1):.1f}%)\n")
    if args.quiet:
        return 0 if same == len(a) == len(b) else 2
    shown = 0
    for line in difflib.unified_diff(a, b, "retail", "candidate", n=2, lineterm=""):
        print(line)
        shown += 1
        if shown >= args.limit:
            print("...")
            break
    return 0 if same == len(a) == len(b) else 2


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
