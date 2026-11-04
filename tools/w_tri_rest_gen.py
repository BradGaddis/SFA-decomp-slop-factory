#!/usr/bin/env python3
"""w_tri_rest_gen.py - assemble an mbg unit source from a pool prelude plus a body.

Three of the open mbg triplets address the TU-wide `lbl_19_rodata_E8` pool through a
single base register, so the candidate's private pool has to place every constant at
retail's displacement.  The prelude below reproduces the measured retail layout
(`.rodata:0xE8..`, from build/GF7E01/mbg0/asm/auto_03_00000000_rodata.s) by *using* the
constants in layout order: MWCC appends pool entries in first-use order, pads a double to
8 bytes with a zero word, and dedups repeated float literals, so a body that then writes
`0.125f` gets retail's 0x1C entry instead of a new one.

    python3 tools/w_tri_rest_gen.py --body b/fn_19_8580.body --pool 0x58 -o b/out/fn_19_8580.c
    python3 tools/w_tri_rest_gen.py --body b/fn_19_7E60.body -o b/out/fn_19_7E60.c
"""
from __future__ import annotations

import argparse
import sys
from pathlib import Path

# pool displacement -> how it is forced.  Every entry was measured byte-identical to the
# retail block; `pad` entries come from MWCC's 8-byte double alignment and need no source.
LAYOUT = [
    (0x00, "f32 32768.0f", "seed"),
    (0x04, "f32 0.5f", "seed"),
    (0x08, "f32 1000.875f", "seed"),
    (0x10, "f64 0x4330000080000000 (unsigned int->float bias)", "u32->f32"),
    (0x18, "f32 0.0625f", "tail"),
    (0x1C, "f32 0.125f", "usetail"),
    (0x20, "f32 0.00390625f", "fill"),
    (0x24, "f32 1.0f", "cmp"),
    (0x28, "f32 -0.064103f", "fill"),
    (0x30, "f64 -0.064103", "dbl"),
    (0x38, "f32 4096.0f", "fill"),
    (0x3C, "f32 16.0f", "fill"),
    (0x40, "f32 0.9994586f", "fill"),
    (0x44, "f32 127.0f", "fill"),
    (0x48, "f32 -127.0f", "fill"),
    (0x4C, "f32 0.25f", "fill"),
    (0x50, "f32 216.0f", "fill"),
    (0x54, "f32 262144.0f", "fill"),
    (0x58, "f32 500.4375f", "fill"),
    (0x5C, "f32 1024.0f", "fill"),
    (0x60, "f32 0.0009765625f", "fill"),
    (0x64, "f32 0.0f", "zero"),
    (0x68, "f64 0x4330000000000000 (signed int->double bias)", "s32->f64"),
    (0x70, "f32 0.0f", "zero"),
    (0x74, "f32 0.0f", "zero"),
    (0x78, "f32 1680.0f", "fill"),
    (0x7C, "f32 5.0f", "fill"),
    (0x80, "f32 0.0f", "zero"),
    (0x84, "f32 2.0625f", "fill"),
    (0x88, "f32 0.0f", "zero"),
    (0x8C, "f32 2.5f", "fill"),
]

HEAD = """#include "types.h"

/* ---- TU-wide .rodata:0xE8 pool, reproduced at retail's displacements ---- */
__declspec(section ".data") static f32 seed(s32 n) {
    return 32768.0f * (0.5f / (f32) (n + 1) / 1000.875f);
}

static const u32 tail[1] = { 0x3D800000 };

__declspec(section ".data") static f32 use_tail(u32 i) {
    return *(const f32 *) ((const u8 *) tail + i * 4) + 0.125f;
}
"""


def emit_prelude(maxoff: int) -> str:
    """Force every pool entry with displacement <= maxoff, in layout order."""
    out = [HEAD]
    pad = 0x1F                                     # HEAD covers 0x00..0x1F
    for off, what, kind in LAYOUT:
        if off <= pad:
            continue
        if off > maxoff:
            break
        if kind == "fill":
            lit = what.split(" ", 1)[1]
            # `x * c` keeps the literal in the pool: no constant folding with a runtime x.
            out.append(f'__declspec(section ".data") static f32 fill_{off:02X}(f32 x) '
                       f'{{ return {lit} * x; }}\n')
        elif kind == "zero":
            out.append(f'__declspec(section ".data") static f32 zero_{off:02X}(f32 x) '
                       f'{{ return (x < 0.0f) ? x : -x; }}\n')
        elif kind == "cmp":
            out.append(f'__declspec(section ".data") static f32 one_{off:02X}(f32 x) '
                       f'{{ return (x > 1.0f) ? x : -x; }}\n')
        elif kind == "dbl":
            out.append(f'__declspec(section ".data") static f64 dbl_{off:02X}(f64 x) '
                       f'{{ return -0.064103 - x; }}\n')
        else:
            raise SystemExit(f"no forcing form for {what}")
    return "".join(out)


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--body", required=True)
    ap.add_argument("--pool", default="")
    ap.add_argument("-o", "--out", required=True)
    a = ap.parse_args(argv)
    body = Path(a.body).read_text()
    text = (emit_prelude(int(a.pool, 0)) if a.pool else "#include \"types.h\"\n") + "\n" + body
    Path(a.out).parent.mkdir(parents=True, exist_ok=True)
    Path(a.out).write_text(text)
    print(a.out)
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
