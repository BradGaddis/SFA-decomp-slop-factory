#!/usr/bin/env python3
"""Find the declaration a matched source already uses for a callee.

Byte-exact bodies need the callee's real prototype: the argument count, and which
arguments are float (f1..f8) versus integer (r3..r10), decide the emitted moves. Rather
than guess per unit, look up what the project already established elsewhere.

    python3 tools/w_m8b_decl.py fn_800FE83C fn_11_3D610
    python3 tools/w_m8b_decl.py --unit fn_11_3C04C      # every callee in that unit
"""
from __future__ import annotations

import argparse
import re
import sys
from collections import Counter
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
SRC = ROOT / "src"


def callers(unit: str, module: str) -> list[str]:
    asm = ROOT / "build" / "GF7E01" / module / "asm" / f"{unit}.s"
    names = re.findall(r"\bbl (fn_[0-9A-Fa-f]+)", asm.read_text())
    return sorted(set(names))


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("names", nargs="*")
    ap.add_argument("--unit")
    ap.add_argument("--module", default="m8")
    ap.add_argument("--limit", type=int, default=3)
    args = ap.parse_args(argv)
    names = list(args.names)
    if args.unit:
        names = callers(args.unit, args.module) + names
    files = list(SRC.rglob("*.c")) + list(SRC.rglob("*.cp")) + list(SRC.rglob("*.h"))
    blobs = {}
    for p in files:
        try:
            blobs[p] = p.read_text(errors="replace")
        except OSError:
            continue
    for name in names:
        pat = re.compile(r"^[^\n;{}]*\b" + re.escape(name) + r"\s*\([^;{}]*\)\s*;", re.M)
        found = Counter()
        where = {}
        for p, text in blobs.items():
            for m in pat.finditer(text):
                decl = " ".join(m.group(0).split())
                found[decl] += 1
                where.setdefault(decl, p)
        print(f"== {name}")
        if not found:
            print("   (no declaration found)")
        for decl, n in found.most_common(args.limit):
            print(f"   {n:4d}x {decl}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
