#!/usr/bin/env python3
"""Emit m2c DATA declarations, typed from each symbol's SIZE in the split object.

Why this exists: `build/GF7E01/ctx.h` carries callee PROTOTYPES only - it declares no data
symbol at all (checked: zero `lbl_*` externs for any module). m2c therefore types every unknown
address operand as `int *`, and the body it prints mixes pointers with integers:
`*(M2C_FIELD(p, s32 *, 0x28) + i * 4)` -> "pointer/array required", and
`x < (u32) lbl_8_bss_10` -> "type mismatch 'int *' and 'unsigned int'". Of the 45 open units with
no compiling body, 21 fail in exactly that family.

A symbol's size in the split object IS its storage class: 1/2/4/8 bytes is u8/u16/u32/f64 (or
u64), and anything larger is an array of the element size it is aligned to. Emitting that
declaration makes m2c's arithmetic integer arithmetic, which is what the original source had.

    python3 tools/ctx_data.py                      # report the census
    python3 tools/ctx_data.py --write               # write build/GF7E01/ctx_data.h
    python3 tools/ctx_data.py --merge               # write ctx_merged.h = ctx.h + data decls
"""
from __future__ import annotations

import argparse
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
NM = ROOT / "build" / "tools" / "binutils" / "powerpc-eabi-nm"
OBJ = ROOT / "build" / "GF7E01"

_TYPE = {1: "u8", 2: "u16", 4: "u32", 8: "f64"}


def symbols() -> dict[str, int]:
    """name -> byte size for every DATA symbol in every split object."""
    out: dict[str, int] = {}
    for obj in OBJ.rglob("obj/*.o"):
        try:
            text = subprocess.run([str(NM), "-S", "--defined-only", str(obj)],
                                  capture_output=True, text=True, timeout=60).stdout
        except (OSError, subprocess.SubprocessError):
            continue
        for line in text.splitlines():
            f = line.split()
            if len(f) < 4:
                continue
            try:
                size = int(f[1], 16)
            except ValueError:
                continue
            kind, name = f[2], f[3]
            if kind.lower() in ("t", "d", "b", "r", "s") or kind in ("T", "D", "B", "R", "S"):
                if name.startswith("lbl_") or name.startswith("jumptable_"):
                    if size:
                        out[name] = max(out.get(name, 0), size)
    return out


def declaration(name: str, size: int) -> str:
    if size in _TYPE:
        return f"extern {_TYPE[size]} {name};"
    # Larger: an array of the largest scalar that divides the size, which is what a
    # multi-element table looks like to the arithmetic that indexes it.
    for elem, ty in ((8, "f64"), (4, "u32"), (2, "u16"), (1, "u8")):
        if size % elem == 0:
            return f"extern {ty} {name}[{size // elem}];"
    return f"extern u8 {name}[{size}];"


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--write", action="store_true")
    ap.add_argument("--merge", action="store_true")
    a = ap.parse_args()
    syms = symbols()
    if not syms:
        print("ctx_data: no data symbols found (is build/GF7E01/obj populated?)", file=sys.stderr)
        return 2
    lines = [f"/* data declarations from the split objects: {len(syms)} symbol(s) */"]
    lines += [declaration(n, s) for n, s in sorted(syms.items())]
    body = "\n".join(lines) + "\n"
    print(f"ctx_data: {len(syms)} data symbol(s); sizes "
          f"{ {k: sum(1 for v in syms.values() if v == k) for k in sorted(set(syms.values()))} }")
    if a.write:
        out = OBJ / "ctx_data.h"
        out.write_text(body)
        print(f"wrote {out.relative_to(ROOT)}")
    if a.merge:
        base = (OBJ / "ctx.h").read_text(errors="replace") if (OBJ / "ctx.h").is_file() else ""
        merged = OBJ / "ctx_merged.h"
        merged.write_text(base + "\n" + body)
        print(f"wrote {merged.relative_to(ROOT)} ({len(body.splitlines())} data decls)")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
