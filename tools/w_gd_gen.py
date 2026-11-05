#!/usr/bin/env python3
"""Turn each shipped-SDK gd function into a one-function candidate and index its bytes.

The retail image builds its display lists with two different write idioms, and only one
of them is in `include/dolphin/gd/GDBase.h`:

  header  GDWrite_u8/u32 spell out four byte stores behind an overflow compare.
  direct  one `stw` per command and no compare - the shape every `*ptr++ = v` source
          produces.

So a gd function recovered from `src/sdk/gd/*.c` only becomes a unit once it is compiled
against the write path its own retail body uses.  This emits both forms per function and
prints which family unit each one reproduces byte-for-byte.

    python3 tools/w_gd_gen.py --index                 # exact hits per unit
    python3 tools/w_gd_gen.py --emit GDSetZMode       # write one candidate to /var/tmp
"""
from __future__ import annotations

import argparse
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))

import match as M  # noqa: E402
from w_gd_scan import family  # noqa: E402

WORK = Path("/var/tmp/w_gd/gen")

DIRECT_PRELUDE = """\
#include <dolphin/gx/GXCommandList.h>
#include <dolphin/gx/GXEnum.h>
#include <dolphin/gx/GXStruct.h>
/* no GDBase.h: its checked write helpers conflict with the direct path */
#include <dolphin/gd/GDFile.h>
#include <dolphin/gd/GDGeometry.h>
#include <dolphin/gd/GDIndirect.h>
#include <dolphin/gd/GDLight.h>
#include <dolphin/gd/GDPixel.h>
#include <dolphin/gd/GDTev.h>
#include <dolphin/gd/GDTexture.h>
#include <dolphin/gd/GDTransform.h>
#include <dolphin/mtx.h>
#include <dolphin/os.h>

typedef struct {
    u8 unk0[8];
    u8* ptr;
} GDWriteByte;

typedef struct {
    u8 unk0[8];
    u32* ptr;
} GDWriteWord;

typedef struct {
    u32 unk0;
    u32 unk4;
    u16* ptr;
} GDWriteHalf;

extern GDWriteByte* lbl_80386AF0;

static inline void GDWrite_u8(u8 data) {
    *lbl_80386AF0->ptr++ = data;
}

static inline void GDWrite_u16(u16 data) {
    *((GDWriteHalf*)lbl_80386AF0)->ptr++ = data;
}

static inline void GDWrite_u24(u32 data) {
    GDWrite_u8((u8)((data >> 16) & 0xFF));
    GDWrite_u8((u8)((data >> 8) & 0xFF));
    GDWrite_u8((u8)((data >> 0) & 0xFF));
}

static inline void GDWrite_u32(u32 data) {
    *((GDWriteWord*)lbl_80386AF0)->ptr++ = data;
}

static inline void GDWrite_f32(f32 data) {
    union {
        f32 f;
        u32 u;
    } fid;
    fid.f = data;
    GDWrite_u32(fid.u);
}

static inline void GDWriteBPCmd(u32 regval) {
    GDWrite_u8(GX_LOAD_BP_REG);
    GDWrite_u32(regval);
}

static inline void GDWriteCPCmd(u8 addr, u32 val) {
    GDWrite_u8(GX_LOAD_CP_REG);
    GDWrite_u8(addr);
    GDWrite_u32(val);
}

static inline void GDWriteXFCmdHdr(u16 addr, u8 len) {
    GDWrite_u8(GX_LOAD_XF_REG);
    GDWrite_u16(len - 1);
    GDWrite_u16(addr);
}

static inline void GDWriteXFCmd(u16 addr, u32 val) {
    GDWrite_u8(GX_LOAD_XF_REG);
    GDWrite_u16(0);
    GDWrite_u16(addr);
    GDWrite_u32(val);
}
"""

HEADER_PRELUDE = """\
#define __GDCurrentDL lbl_80386AF0

void GDOverflowed_unused(void);
#include <dolphin/gd.h>
"""

HEADER = """\
#ifndef _DOLPHIN_GD_BASE_H
#define _DOLPHIN_GD_BASE_H
#endif
"""


def chunks(path: Path) -> list[tuple[str, str]]:
    """[(name, source text)] for every top-level function definition in `path`."""
    text = path.read_text()
    lines = text.splitlines()
    out = []
    i = 0
    while i < len(lines):
        m = re.match(r"^(?:static\s+)?[A-Za-z_][\w\s\*]*\b(\w+)\s*\(", lines[i])
        if m and not lines[i].startswith(("#", "//", " ", "}", "typedef")):
            start = i
            j = i
            while j < len(lines) and "{" not in lines[j]:
                j += 1
            depth = 0
            k = j
            while k < len(lines):
                depth += lines[k].count("{") - lines[k].count("}")
                if depth == 0 and k > j:
                    break
                k += 1
            out.append((m.group(1), "\n".join(lines[start:k + 1])))
            i = k + 1
            continue
        i += 1
    return out


def emit(func: str, body: str, idiom: str, unit: str | None, keep_names: bool = False) -> str:
    prelude = DIRECT_PRELUDE if idiom == "direct" else HEADER_PRELUDE
    if keep_names and idiom == "direct":
        prelude = prelude.replace("GDWrite_u8(v)", "GDWrite_u8_body(v)")
    head = f"#define {func} {unit}\n" if unit and not keep_names else ""
    body = body
    if keep_names and idiom == "direct":
        body = re.sub(r"\bGDWrite_", "GDWrite_", body)
    return f"/* {func} */\n{prelude}\n{head}{body}\n"


def main(argv: list[str]) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--index", action="store_true")
    ap.add_argument("--emit", default=None)
    ap.add_argument("--idiom", default="direct", choices=["direct", "header", "both"])
    ap.add_argument("--compiler", default="GC/2.6")
    ap.add_argument("--flags", default="-O4,p")
    ap.add_argument("--src", default="src/sdk/gd")
    a = ap.parse_args(argv)
    if a.emit:
        for src in sorted((ROOT / a.src).rglob("*.c")):
            for name, body in chunks(src):
                if name == a.emit:
                    out = Path("/var/tmp/w_gd/gen") / f"{name}.c"
                    out.parent.mkdir(parents=True, exist_ok=True)
                    out.write_text(emit(name, body, "direct", None))
                    print(out)
                    return 0
        print("not found", file=sys.stderr)
        return 1
    # index mode: one compile per function, then look each family unit up
    units = family(ROOT / "scratch/data/project.db")
    retail = {u: M.section_bytes(M.unit_paths(m, u)["retail"]).get(".text", b"")
              for m, u, _ in units}
    idioms = ["direct", "header"] if a.idiom == "both" else [a.idiom]
    hits = 0
    for idiom in idioms:
        for src in sorted((ROOT / a.src).rglob("*.c")):
            for name, body in chunks(src):
                stem = f"{src.stem}__{name}__{idiom}"
                cand = WORK / (stem + ".c")
                cand.parent.mkdir(parents=True, exist_ok=True)
                cand.write_text(emit(name, body, idiom, "w_gd_probe"))
                obj = WORK / (stem + ".o")
                if not M.build(cand, obj, a.compiler, a.flags.split()):
                    continue
                data = M.section_bytes(obj).get(".text", b"")
                for unit, want in retail.items():
                    if data and data == want:
                        print(f"HIT {unit:26s} {src.name}:{name} [{idiom}] "
                              f"{a.compiler} {a.flags}")
                        hits += 1
    print(f"{hits} exact hit(s)", file=sys.stderr)
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
