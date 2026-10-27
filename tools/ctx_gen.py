#!/usr/bin/env python3
"""Generate an m2c context header from the retail assembly.

m2c reconstructs call argument lists from the machine code, but without
prototypes it treats a value that is only set up for a call as dead and drops
the argument. Feeding it the callee signatures recovers those calls (the single
most common repair in this project). The signatures are inferred from each
callee's own assembly: the highest argument register it reads before writing,
plus which floating-point argument registers it consumes.

    python3 tools/ctx_gen.py [--out build/GF7E01/ctx.h]
"""
from __future__ import annotations

import argparse
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
SCRATCH = ROOT / "build" / "scratch" / "ctx"
DEFAULT_OUT = ROOT / "build" / "GF7E01" / "ctx.h"
SYMBOLS = ROOT / "config" / "GF7E01" / "symbols.txt"
BIN = ROOT / "build" / "tools" / "binutils"
UNIT_ASM = ROOT / "build" / "GF7E01" / "asm"

INSN_RE = re.compile(r"/\* [0-9A-F]{8} [0-9A-F]{8}\s+[0-9A-F ]+\*/\s*(.*)")
WRITE_FIRST = {
    "li", "lis", "lwz", "lhz", "lbz", "lha", "lfs", "lfd", "la", "addi",
    "addis", "add", "subf", "mullw", "or", "and", "xor", "mr", "slwi",
    "srwi", "rlwinm", "extsb", "extsh", "lwzu", "stwu", "stw", "stb",
}


def arg_counts(asm: Path, lines: list[str] | None = None) -> tuple[int, int] | None:
    """(gpr_args, fpr_args) inferred from reads before writes."""
    gpr_written: set[int] = set()
    fpr_written: set[int] = set()
    gpr_max = -1
    fpr_max = -1
    source = lines if lines is not None else asm.read_text(errors="replace").splitlines()
    for line in source:
        m = INSN_RE.search(line)
        if not m:
            continue
        text = m.group(1).strip()
        if not text:
            continue
        parts = text.replace(",", " ").split()
        op = parts[0]
        regs = [p for p in parts[1:] if re.fullmatch(r"[rf]\d+", p)]
        if regs and op in WRITE_FIRST:
            dst = regs[0]
            if dst.startswith("r"):
                gpr_written.add(int(dst[1:]))
            else:
                fpr_written.add(int(dst[1:]))
            read = regs[1:]
        else:
            read = regs
        for reg in read:
            n = int(reg[1:])
            if reg.startswith("r") and 3 <= n <= 10 and n not in gpr_written:
                gpr_max = max(gpr_max, n)
            if reg.startswith("f") and 1 <= n <= 8 and n not in fpr_written:
                fpr_max = max(fpr_max, n)
    if gpr_max < 0 and fpr_max < 0:
        return None
    return (max(gpr_max - 2, 0), max(fpr_max, 0))


def build_index() -> dict[str, tuple[Path, int, int, list[str]]]:
    """name -> (asm path, start, size) for single-function units."""
    out = {}
    names = {}
    for line in SYMBOLS.read_text().splitlines():
        m = re.match(r"^(\S+)\s*=\s*\.text:0x([0-9A-Fa-f]+);\s*//(.*)$", line.strip())
        if not m or "type:function" not in m.group(3):
            continue
        sz = re.search(r"size:0x([0-9A-Fa-f]+)", m.group(3))
        if sz:
            names[m.group(1)] = (int(m.group(2), 16), int(sz.group(1), 16))
    for asm in sorted(UNIT_ASM.glob("*.s")):
        text = asm.read_text(errors="replace")
        lines = text.splitlines()
        starts = [i for i, line in enumerate(lines) if line.startswith(".fn ")]
        for pos, start in enumerate(starts):
            name = lines[start][4:].split(",")[0].strip()
            if name not in names:
                continue
            end = starts[pos + 1] if pos + 1 < len(starts) else len(lines)
            addr, size = names[name]
            out[name] = (asm, addr, size, lines[start:end])
    return out


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--out", type=Path, default=DEFAULT_OUT)
    args = ap.parse_args(argv)
    index = build_index()
    lines: list[str] = []
    for name, (asm, _addr, _size, block) in sorted(index.items()):
        counts = arg_counts(asm, block)
        if counts is None:
            continue
        gpr, fpr = counts
        params = ["u32"] * gpr + ["f32"] * fpr
        lines.append(f"extern u32 {name}({', '.join(params)});")
    args.out.parent.mkdir(parents=True, exist_ok=True)
    args.out.write_text("\n".join(lines) + "\n")
    print(f"{len(lines)} prototypes -> {args.out}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
