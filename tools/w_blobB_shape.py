#!/usr/bin/env python3
"""w_blobB_shape.py - classify the m4 lwfree host family by host shape.

Every unit in the family carries the same inlined `lwfree` blob.  The work left
per unit is the host code around it.  This tool finds the blob's instruction
range inside a unit (by matching a fingerprint taken from an already-solved
host), elides it, normalises the remaining instruction stream (hex literals and
symbol names masked), and groups units by that normalised shape.

    python3 tools/w_blobB_shape.py                 # shape census over a unit list
    python3 tools/w_blobB_shape.py --show fn_8_89BC  # full body, blob elided

Unit list defaults to /tmp/opencode/m4_half_b.json.
"""
from __future__ import annotations

import json
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
ASM = ROOT / "build/GF7E01/m4/asm"
DEFAULT_LIST = Path("/tmp/opencode/m4_half_b.json")

# the free blob's first instructions, register-independent
FP_START = [
    r"subi r\d+, r\d+, 0x10",
    r"clrlwi\. r\d+, r\d+, 28",
]
FP_ERR = [
    r"lis r\d+, lbl_8_rodata_304@ha",
]


def insns(unit: str) -> list[str]:
    t = (ASM / f"{unit}.s").read_text()
    out = []
    for m in re.finditer(r"/\* ([0-9A-F]{8}) ([0-9A-F]{8})  ([0-9A-F ]+) \*/\t(.*)", t):
        out.append(m.group(4).strip())
    return out


def blob_range(ins: list[str]) -> tuple[int, int] | None:
    """Return [start, end) of the inlined lwfree body, or None."""
    for i in range(len(ins) - 4):
        if not re.fullmatch(FP_START[0], ins[i]):
            continue
        if not re.fullmatch(FP_START[1], ins[i + 1]):
            continue
        # walk forward to the free-list store that ends the body
        for j in range(i + 1, min(i + 200, len(ins))):
            if re.fullmatch(r"stwx r\d+, r\d+, r\d+", ins[j]):
                return i, j + 1
            if re.fullmatch(r"stw r\d+, r\d+, r\d+", ins[j]) and j > i + 90:
                return i, j + 1
    return None


MASK_SYM = re.compile(r"lbl_8_\w+|fn_[0-9A-Fa-f_]+|__files|abort|_savegpr_\d+|"
                      r"_restgpr_\d+|\.L_[0-9A-F]{8}|R_PPC_\w+")


def norm(s: str) -> str:
    s = MASK_SYM.sub("S", s)
    s = re.sub(r"0x[0-9A-Fa-f]+", "N", s)
    s = re.sub(r"-?[0-9]+", "N", s)
    return re.sub(r"\br\d+\b", "R", s)


def body(unit: str) -> tuple[list[str], tuple[int, int] | None]:
    ins = insns(unit)
    return ins, blob_range(ins)


def main(argv: list[str]) -> int:
    if "--show" in argv:
        for unit in argv[argv.index("--show") + 1:]:
            ins, rng = body(unit)
            print(f"===== {unit} ({len(ins)} words) blob={rng}")
            for i, s in enumerate(ins):
                if rng and rng[0] <= i < rng[1]:
                    if i == rng[0]:
                        print(f"  {i:3d}  <<< inlined lwfree, {rng[1]-rng[0]} words >>>")
                    continue
                print(f"  {i:3d}  {s}")
        return 0
    units = json.loads(DEFAULT_LIST.read_text())
    if not Path(DEFAULT_LIST).exists():
        print("no unit list", file=sys.stderr)
        return 1
    shapes: dict[str, list[str]] = {}
    for u in units:
        ins, rng = body(u)
        if rng is None:
            shapes.setdefault("NOBLOB", []).append(u)
            continue
        rest = ins[:rng[0]] + ["<<FREE>>"] + ins[rng[1]:]
        key = "\n".join(norm(s) for s in rest)
        shapes.setdefault(key, []).append(u)
    order = sorted(shapes.items(), key=lambda kv: -len(kv[1]))
    for key, us in order:
        n = key.count("\n") + 1
        print(f"--- {len(us):2d} unit(s), {n:3d} normalised words: {' '.join(us)}")
    print(f"{len(units)} units, {len(shapes)} distinct host shapes, "
          f"{len(order[0][1])} in the largest")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
