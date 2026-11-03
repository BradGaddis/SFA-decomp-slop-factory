#!/usr/bin/env python3
"""w_hosts_lib.py - source assembly for the m4 lwalloc-host family.

The inlined `lwalloc` free body is solved byte-exact (finding w_blob-1): limit is
copied to a local before the bin index, and the size expression re-reads b->idx so
the front end creates (size, idx, limit) and the allocator homes them r6/r7/r8.
Every host in the family contains that same blob, so a host source is just the
free as a `static inline` callee plus the unit's own statements.

The family is C++: retail's `lwz r12,0(r3) / li r4,1 / lwz r12,8(r12)` sequence
is Metrowerks' scalar deleting destructor call, i.e. plain `delete p`, and a C
spelling of the same virtual call puts the vtable in r5 instead of r12 and never
matches.  So hosts are emitted as `.cp` with every symbol in one `extern "C"`
block (otherwise the variadic printf callee is mangled `fn_801F75F0__FPCce` and
every call relocation differs).

    from w_hosts_lib import write_cpp, BASE_EXTERNS

This module only writes text; scoring lives in w_hosts_bench.py.
"""
from pathlib import Path

FREE = r'''static inline void lwfree(void *ptr)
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

BLK = """typedef struct Blk Blk;
struct Blk {
    Blk *prev;
    Blk *next;
    u32 idx;
    s32 pool;
};

"""

BASE_EXTERNS = """extern void fn_801F75F0(const char *fmt, ...);
extern u32 lbl_8_bss_10[];
extern s32 lbl_8_bss_14;
extern u32 lbl_8_bss_18[];
extern u32 lbl_8_bss_1C[];
extern u32 lbl_8_bss_24[];
extern void *lbl_8_bss_28[];
extern void *lbl_8_bss_2C;
extern u32 lbl_8_bss_30[];
extern u32 lbl_8_bss_34;
extern char lbl_8_rodata_304[];
extern char lbl_8_rodata_330[];
extern char lbl_8_rodata_364[];
"""

HEAD = """#include "types.h"

%(prelude)s
extern "C" {
%(externs)s

%(funcs)s
}
"""


def write_cpp(outdir, unit, externs, funcs, prelude=""):
    """externs: symbol declarations (BASE_EXTERNS + unit specific).
    funcs: the host translation unit body, including the lwfree callee."""
    d = Path(outdir)
    d.mkdir(parents=True, exist_ok=True)
    p = d / f"{unit}.cp"
    p.write_text(HEAD % {"externs": externs, "prelude": BLK + prelude,
                         "funcs": funcs})
    return p


def write(outdir, unit, externs, funcs, prelude=""):
    return write_cpp(outdir, unit, externs, funcs, prelude)


def with_free(funcs, prelude=""):
    """Place the solved free callee in front of the host body."""
    return prelude + FREE + "\n" + funcs


BASE_DECLS = BASE_EXTERNS


def virt_class(name, slots, args="", ret="void"):
    """C++ class whose vtable has `slots` entries.

    A virtual call through `(*(void(**)(...))(*(u32*)p + off))(p, ...)` makes
    Metrowerks materialise the vtable in a scratch register (`lwz r4,0(r3)` then
    `lwz r12,off(r4)`); a real C++ virtual method call loads it straight into r12
    (`lwz r12,0(r3)` / `lwz r12,off(r12)`), which is what retail has.  Declaring
    the class and calling p->vN(...) is therefore the only spelling that matches.
    """
    decls = "\n".join(f"    virtual {ret} v{i}({args});" for i in range(slots))
    return f"class {name} {{\npublic:\n{decls}\n}};\n"
