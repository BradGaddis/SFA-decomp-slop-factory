#!/usr/bin/env python3
"""Report a body's stack-slot layout and its word-level diff against retail.

The stack-slot class (a local that must land at +8 instead of +0x10) cannot be
argued from a percentage: the offset is visible in the instruction and is the
only thing that matters.  This tool compiles one source through the same
`prepare_candidate` path the install bar uses and prints

    frame N   slots: +8 r31(=key) +0xc r31(=key) +0x10 r7 +0x14 r0
    word-by-word diff (only mismatching words, +/- retail/candidate)

so a declaration-order experiment is one line per variant instead of a rendered
report.  `--slots-only` prints only the slot line, which is what a sweep of
declaration orders needs.

    python3 tools/slots.py m4:fn_8_354C body.c --compiler GC/1.3 --flags=-O4,p
    python3 tools/slots.py m4:fn_8_354C --dir scratch/work/w_cgcopy/354c --slots-only
"""
from __future__ import annotations

import argparse
import json
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "mcp"))

import match as M  # noqa: E402
from handlers.lanes import prepare_candidate  # noqa: E402
from unit_sections import parse_flags  # noqa: E402

OD = ROOT / "build" / "tools" / "binutils" / "powerpc-eabi-objdump"

MEM = re.compile(r"^(lwz|stw|lwzu|stwu|lbz|stb|lhz|sth|lfs|stfs|lfd|stfd|lmw|stmw)\s+"
                 r"(r\d+|f\d+),(-?\w+)\(r1\)$")


def insns(path) -> list[str]:
    out = subprocess.run([str(OD), "-d", str(path)], capture_output=True, text=True).stdout
    r = []
    for line in out.splitlines():
        if ":\t" in line:
            q = line.split("\t")
            if len(q) >= 3:
                r.append(" ".join(q[2].split()))
    return r


def frame(ins: list[str]) -> int:
    for x in ins:
        if x.startswith("stwu r1,"):
            return -int(x.split(",")[1].split("(")[0])
    return 0


def slots(ins: list[str]) -> list[tuple[int, str]]:
    """(offset, 'mnem reg') for every access that uses r1 as base and a frame slot."""
    out = []
    fr = frame(ins)
    for x in ins:
        m = MEM.match(x)
        if not m:
            continue
        off = int(m.group(3), 0)
        if off < 0:
            continue
        # saved LR / saved GPR area lives at the top of the frame
        out.append((off, f"{m.group(1)} {m.group(2)}"))
    out.sort()
    return out


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("unit")
    ap.add_argument("sources", nargs="*")
    ap.add_argument("--dir", default=None)
    ap.add_argument("--compiler", default="GC/1.3")
    ap.add_argument("--flags", default="-O4,p")
    ap.add_argument("--post", default="")
    ap.add_argument("--slots-only", action="store_true")
    args = ap.parse_args(argv)

    flags = parse_flags(args.flags) or None
    files = [Path(p) for p in args.sources]
    if args.dir:
        files += sorted(Path(args.dir).glob("*.c")) + sorted(Path(args.dir).glob("*.cp"))
    if not files:
        print("no sources", file=sys.stderr)
        return 2

    module, _, stem = args.unit.rpartition(":")
    retail = M.unit_paths(module, stem)["retail"]
    a = insns(retail)

    for src in files:
        fl = list(flags or [])
        if src.suffix == ".cp" and "-Cpp_exceptions" not in (args.flags or ""):
            fl += ["-Cpp_exceptions", "off"]
        out = prepare_candidate(args.unit, str(src), args.compiler, fl, args.post)
        if not out.get("built"):
            err = (out.get("error") or "did not compile").strip().splitlines()
            print(f"{src.name:28s} FAIL {err[-1][:140] if err else ''}")
            continue
        b = insns(out["obj"])
        sl = slots(b)
        head = f"{src.name:28s} frame {frame(b):3d}  " + " ".join(
            f"+0x{o:X}:{t}" for o, t in sl if o < frame(b) - 8)
        if args.slots_only:
            print(head)
            continue
        print(head)
        n = min(len(a), len(b))
        diffs = [(i, a[i], b[i]) for i in range(n) if a[i] != b[i]]
        print(f"  {len(b)} insn vs {len(a)} retail, {len(diffs)} differing word(s)")
        for i, x, y in diffs:
            print(f"   {i:4d}  R: {x:30s} C: {y}")
        if len(a) != len(b):
            longer = a if len(a) > len(b) else b
            print(f"  length differs by {abs(len(a)-len(b))}; tail of "
                  f"{'retail' if len(a) > len(b) else 'candidate'}: "
                  + " | ".join(longer[n:][:6]))
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
