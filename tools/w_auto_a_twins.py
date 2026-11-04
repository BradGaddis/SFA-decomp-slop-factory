#!/usr/bin/env python3
"""Find w_auto_a units that are twins of already-matched functions.

A 500-600 B body that differs from a matched body only in constants and symbols is
the cheapest kind of close: the C already exists in src/GF7E01, so the work is
renaming, not reconstruction. This compares mnemonic sequences (same length, same
opcodes in the same order) between every retail unit and every unit that already has
a source, and reports the pairs for the slice.
"""
from __future__ import annotations

import json
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
ASM = ROOT / "build" / "GF7E01" / "asm"
SRC = ROOT / "src"

INSN = re.compile(r"^\s*/\* [0-9A-F]+ [0-9A-F]+ [0-9A-F ]+ \*/\s+(\S+)", re.M)


def skeleton(path: Path) -> list[str]:
    try:
        text = path.read_text(errors="replace")
    except OSError:
        return []
    _, _, body = text.partition(".text\n")
    return INSN.findall(body)


def main(argv: list[str]) -> int:
    slice_units = [u.split(":", 1)[1] for u in
                   json.load(open("/tmp/opencode/auto_a.json"))["units"]]
    want = set(slice_units)
    matched = {}
    for pat in ("**/*.c", "**/*.cp", "**/*.cpp"):
        for p in SRC.glob(pat):
            matched.setdefault(p.stem, p)
    byske = {}
    for p in ASM.glob("*.s"):
        sk = skeleton(p)
        if sk:
            byske.setdefault(tuple(sk), []).append(p.stem)
    hits = 0
    for unit in slice_units:
        sk = skeleton(ASM / f"{unit}.s")
        if not sk:
            continue
        peers = [u for u in byske.get(tuple(sk), []) if u != unit]
        twins = [u for u in peers if u in matched]
        if twins:
            hits += 1
            print(f"{unit} ({len(sk)} insns) twin of {twins[0]} -> {matched[twins[0]].relative_to(ROOT)}")
    print(f"{hits} of {len(want)} units have an exact-skeleton matched twin")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
