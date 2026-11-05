#!/usr/bin/env python3
"""Assemble a hand-reconstructed unit source around the shared display-list prelude.

Every unit in the __GDCurrentDL family starts with the same few declarations: the
`Writer` the retail object reads at `+8` for the display-list cursor, and the write
helpers.  Repeating them by hand invites drift between units, so they live here once.

    python3 tools/w_gd_unit.py fn_80171F24 body.c      # writes /var/tmp/w_gd/src/<unit>.c
"""
from __future__ import annotations

import argparse
import sys
from pathlib import Path

SRC = Path("/var/tmp/w_gd/src")

PRELUDE = """\
#include "types.h"

typedef struct {
    u32 unk0;
    u32 unk4;
    u8 *cur;
    u8 *end;
} Writer;

typedef struct {
    u32 unk0;
    u32 unk4;
    u32 *cur;
} Writer32;

typedef struct {
    u32 unk0;
    u32 unk4;
    u16 *cur;
} Writer16;

extern Writer *lbl_80386AF0;

static inline void GDWrite_u8(u8 v) { *lbl_80386AF0->cur++ = v; }

static inline void GDWrite_u16(u16 v) { *((Writer16 *)lbl_80386AF0)->cur++ = v; }

static inline void GDWrite_u32(u32 v) { *((Writer32 *)lbl_80386AF0)->cur++ = v; }

static inline void GDWriteXFCmdHdr(u16 addr, u8 len) {
    GDWrite_u8(0x10);
    GDWrite_u16(len - 1);
    GDWrite_u16(addr);
}

static inline void GDWrite_f32(f32 v) {
    union {
        f32 f;
        u32 u;
    } c;
    c.f = v;
    GDWrite_u32(c.u);
}

static inline void GDWriteBPCmd(u32 v) {
    GDWrite_u8(0x61);
    GDWrite_u32(v);
}
"""


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("unit")
    ap.add_argument("body", help="file holding the function definition(s)")
    ap.add_argument("--no-prelude", action="store_true")
    a = ap.parse_args(argv)
    body = Path(a.body).read_text()
    out = SRC / f"{a.unit}.c"
    out.parent.mkdir(parents=True, exist_ok=True)
    out.write_text(body if a.no_prelude else PRELUDE + "\n" + body)
    print(out)
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
