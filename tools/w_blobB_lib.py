#!/usr/bin/env python3
"""w_blobB_lib.py - the family's byte-exact lwfree blob and a candidate writer.

The inlined free is solved byte-exactly (finding w_blob-1) and is copied here
verbatim from the 22 hosts that already pass the gate, so no candidate in this
wave retypes it.  `mk()` writes `<cand>/<unit>.<ext>` from a small spec:

    python3 tools/w_blobB_lib.py <unit> <spec.py>      # spec defines DECLS, BODY

`DECLS` are the extra `extern "C"` lines the unit needs (the allocator globals
are always emitted); `BODY` is everything after the inline free.
"""
from __future__ import annotations

import sys
from pathlib import Path

CAND = Path("/var/tmp/w_blobB/cand")

HEAD = '''#include "types.h"

typedef struct Blk Blk;
struct Blk {
    Blk *prev;
    Blk *next;
    u32 idx;
    s32 pool;
};
'''

BASE_DECLS = '''extern "C" void fn_801F75F0(const char *fmt, ...);
extern "C" u32 lbl_8_bss_10[];
extern "C" s32 lbl_8_bss_14;
extern "C" u32 lbl_8_bss_18[];
extern "C" u32 lbl_8_bss_1C[];
extern "C" u32 lbl_8_bss_24[];
extern "C" void *lbl_8_bss_28[];
extern "C" void *lbl_8_bss_2C;
extern "C" u32 lbl_8_bss_30[];
extern "C" u32 lbl_8_bss_34;
extern "C" char lbl_8_rodata_304[];
extern "C" char lbl_8_rodata_330[];
extern "C" char lbl_8_rodata_364[];
'''

FREE = '''static inline void lwfree(void *ptr)
{
    Blk *b;
    u32 idx;
    u32 size;
    u32 end;
    u32 limit;
    if (ptr == NULL) {
        return;
    }
    b = (Blk *)((u8 *)ptr - 16);
    if (((u32)b & 0xf) != 0) {
        fn_801F75F0(lbl_8_rodata_304, ptr);
        return;
    }
    if (b->pool != 0) {
        fn_801F75F0(lbl_8_rodata_330, b->pool, 0);
        return;
    }
    end = lbl_8_bss_10[0] + lbl_8_bss_14;
    if ((u32)ptr < lbl_8_bss_10[0] || (u32)ptr >= end) {
        fn_801F75F0(lbl_8_rodata_364, lbl_8_bss_10[0], ptr, end);
        return;
    }
    if (b->next != NULL) {
        b->next->prev = b->prev;
    }
    if (b->prev != NULL) {
        b->prev->next = b->next;
    }
    if ((Blk *)lbl_8_bss_2C == b) {
        lbl_8_bss_2C = b->prev;
    }
    limit = lbl_8_bss_34;
    idx = b->idx;
    size = (1u << (b->idx + lbl_8_bss_30[0] + 1)) + 16;
    if (idx >= limit) {
        size = ((idx + 0xf) & ~0xfu) + 16;
    }
    if ((Blk *)lbl_8_bss_18[0] == (Blk *)((u8 *)b + size)) {
        lbl_8_bss_18[0] = (u32)b;
        lbl_8_bss_1C[0] += size;
        return;
    }
    if (idx >= limit) {
        if (lbl_8_bss_28[0] != NULL) {
            ((Blk *)lbl_8_bss_28[0])->next = b;
        }
        b->next = (Blk *)NULL;
        b->prev = (Blk *)lbl_8_bss_28[0];
        lbl_8_bss_28[0] = b;
    } else {
        b->prev = ((Blk **)lbl_8_bss_24[0])[b->idx];
        ((Blk **)lbl_8_bss_24[0])[b->idx] = b;
    }
}
'''


def render(unit: str, extra: str, types: str, body: str) -> str:
    link = ("extern \"C\" {\n" + extra.strip() + "\n}\n") if extra.strip() else ""
    # the definition must carry C linkage too: a C++-linkage definition exports a
    # mangled name (fn_8_27240__FP1B) and the link cannot find fn_8_27240 even
    # though every byte of .text matches.
    return (HEAD + "\n" + types.rstrip() + "\n\n" + BASE_DECLS
            + link + "\n" + FREE + "\n" + 'extern "C" {\n\n'
            + body.rstrip() + "\n\n}\n")


def main(argv: list[str]) -> int:
    unit, spec = argv[0], Path(argv[1])
    ns: dict = {}
    exec(compile(spec.read_text(), str(spec), "exec"), ns)
    CAND.mkdir(parents=True, exist_ok=True)
    out = CAND / f"{unit}.cp"
    out.write_text(render(unit, ns.get("DECLS", ""), ns.get("TYPES", ""),
                          ns["BODY"]))
    print(out)
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
