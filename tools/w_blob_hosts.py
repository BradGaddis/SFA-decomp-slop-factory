#!/usr/bin/env python3
"""w_blob_hosts.py - emit standalone sources for m4 blob hosts from data rows.

One row per host: (decls, funcs).  The free body is the byte-exact shape found
in finding w_blob-1 (limit copied to a local before the bin index, size
expression re-reading b->idx), so only the host's own statements are written by
hand.

usage: w_blob_hosts.py <outdir> [unit ...]
"""
import sys
from pathlib import Path

FREE = r'''    Blk *b;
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
        b->next = NULL;
        b->prev = (Blk *)lbl_8_bss_28[0];
        lbl_8_bss_28[0] = b;
    } else {
        b->prev = ((Blk **)lbl_8_bss_24[0])[b->idx];
        ((Blk **)lbl_8_bss_24[0])[b->idx] = b;
    }
'''

HEAD = r'''#include "types.h"

typedef struct Blk Blk;
struct Blk {
    Blk *prev;
    Blk *next;
    u32 idx;
    s32 pool;
};

extern void fn_801F75F0(const char *fmt, ...);
%(decls)s
static inline void lwfree(void *ptr)
{
%(free)s}

%(funcs)s
'''

BASE_DECLS = """extern u32 lbl_8_bss_10[];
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

UNITS = {}


def add(unit, decls, funcs):
    UNITS[unit] = (decls, funcs)


# ---- 444 B: free(ptr) wrappers -------------------------------------------------
add("fn_8_42A3C", BASE_DECLS,
    "void fn_8_42A3C(void *heap, void *ptr)\n{\n    lwfree(ptr);\n}\n")
add("fn_8_A908", BASE_DECLS,
    "void fn_8_A908(void *heap, void *ptr)\n{\n    lwfree(ptr);\n}\n")
add("fn_8_B314", BASE_DECLS,
    "void fn_8_B314(void *heap, void *ptr)\n{\n    lwfree(ptr);\n}\n")
add("fn_8_BF14", BASE_DECLS,
    "void fn_8_BF14(void *heap, void *ptr)\n{\n    lwfree(ptr);\n}\n")
add("fn_8_C690", BASE_DECLS,
    "void fn_8_C690(void *heap, void *ptr)\n{\n    lwfree(ptr);\n}\n")
add("fn_8_A744", BASE_DECLS,
    "void fn_8_A744(void *ptr)\n{\n    lwfree(ptr);\n}\n")
add("fn_8_85F8", BASE_DECLS,
    "void fn_8_85F8(void *self, void *ptr)\n{\n    lwfree((u8 *)ptr - 4);\n}\n")

# ---- 508 B: scalar deleting destructor, free(this - 4) -------------------------
DESTRUCTOR = """extern void fn_801F75F0(const char *fmt, ...);
extern f32 %(cleanup)s(void *self, void *p);
extern u32 %(vtable)s;
""" + BASE_DECLS

DESTRUCTOR_BODY = """void *%(unit)s(void *arg0, s16 arg1)
{
    if (arg0 != NULL) {
        *(u32 **)arg0 = &%(vtable)s;
        %(cleanup)s(arg0, NULL);
        if (arg1 > 0) {
            lwfree((u8 *)arg0 - 4);
        }
    }
    return arg0;
}
"""

for unit, vtable, cleanup in [
        ("fn_8_31D7C", "lbl_8_data_14E0", "fn_8_4414"),
        ("fn_8_34B30", "lbl_8_data_15CC", "fn_8_4414"),
        ("fn_8_352B4", "lbl_8_data_16B8", "fn_8_4414"),
        ("fn_8_5688", "lbl_8_data_E70", "fn_8_5884")]:
    add(unit,
        DESTRUCTOR % {"cleanup": cleanup, "vtable": vtable},
        DESTRUCTOR_BODY % {"unit": unit, "vtable": vtable, "cleanup": cleanup})

# ---- 508 B: destructor that frees a member, then deletes itself ---------------
MEMBER_FREE = """extern void fn_801F75F0(const char *fmt, ...);
extern void %(base)s(void *self);
extern void fn_801778A0(void *self);
typedef struct Obj Obj;
struct Obj { u32 v0; u32 v1; void *blk; };
""" + BASE_DECLS

MEMBER_FREE_BODY = """void *%(unit)s(Obj *arg0, s16 arg1)
{
    if (arg0 != NULL) {
        %(base)s(arg0);
        if (arg0->blk != NULL) {
            lwfree(arg0->blk);
        }
        if (arg1 > 0) {
            fn_801778A0(arg0);
        }
    }
    return arg0;
}
"""

for unit, base in [("fn_8_40AD0", "fn_8_49ED0"),
                   ("fn_8_40CCC", "fn_8_49C7C"),
                   ("fn_8_87C0", "fn_8_40A6C")]:
    add(unit, MEMBER_FREE % {"base": base},
        MEMBER_FREE_BODY % {"unit": unit, "base": base})


# ---- 130 B: three inlined base destructors, then free(this - 4) ---------------
CHAIN = """extern void fn_801F75F0(const char *fmt, ...);
extern u32 %(vt1)s;
extern u32 %(vt2)s;
extern u32 %(vt3)s;
""" + BASE_DECLS

CHAIN_BODY = """void *%(unit)s(void *arg0, s16 arg1)
{
    if (arg0 != NULL) {
        *(u32 **)arg0 = &%(vt1)s;
        if (arg0 != NULL) {
            *(u32 **)arg0 = &%(vt2)s;
        }
        if (arg0 != NULL) {
            *(u32 **)arg0 = &%(vt3)s;
        }
        if (arg1 > 0) {
            lwfree((u8 *)arg0 - 4);
        }
    }
    return arg0;
}
"""

# The null test after each vtable store is the inlined base destructor's own
# guard; retail shares one compare across all of them, which only happens when
# the guards come from nested inline destructor calls, not from sibling `if`s.
CHAIN_INLINE = """static inline void %(unit)s_dtor2(void *p)
{
    if (p != NULL) {
        *(u32 **)p = &%(vt3)s;
    }
}

static inline void %(unit)s_dtor1(void *p)
{
    if (p != NULL) {
        *(u32 **)p = &%(vt2)s;
        %(unit)s_dtor2(p);
    }
}

void *%(unit)s(void *arg0, s16 arg1)
{
    if (arg0 != NULL) {
        *(u32 **)arg0 = &%(vt1)s;
        %(unit)s_dtor1(arg0);
        if (arg1 > 0) {
            lwfree((u8 *)arg0 - 4);
        }
    }
    return arg0;
}
"""

for unit, vt1 in [("fn_8_37BD4", "lbl_8_data_1900"),
                  ("fn_8_3812C", "lbl_8_data_1E2C"),
                  ("fn_8_388B8", "lbl_8_data_19C4"),
                  ("fn_8_38DB0", "lbl_8_data_1BD8"),
                  ("fn_8_390BC", "lbl_8_data_183C"),
                  ("fn_8_393C8", "lbl_8_data_1B14")]:
    add(unit, CHAIN % {"vt1": vt1, "vt2": "lbl_8_data_128C", "vt3": "lbl_8_data_1334"},
        CHAIN_INLINE % {"unit": unit, "vt1": vt1, "vt2": "lbl_8_data_128C",
                        "vt3": "lbl_8_data_1334"})

# ---- 126 B: two inlined base destructors --------------------------------------
CHAIN2_BODY = """static inline void %(unit)s_dtor1(void *p)
{
    if (p != NULL) {
        *(u32 **)p = &%(vt2)s;
    }
}

void *%(unit)s(void *arg0, s16 arg1)
{
    if (arg0 != NULL) {
        *(u32 **)arg0 = &%(vt1)s;
        %(unit)s_dtor1(arg0);
        if (arg1 > 0) {
            lwfree((u8 *)arg0 - 4);
        }
    }
    return arg0;
}
"""

add("fn_8_4874",
    CHAIN % {"vt1": "lbl_8_data_128C", "vt2": "lbl_8_data_1334",
             "vt3": "lbl_8_data_1334"},
    CHAIN2_BODY % {"unit": "fn_8_4874", "vt1": "lbl_8_data_128C",
                   "vt2": "lbl_8_data_1334"})

# ---- 126 B: free a member, then delete this -----------------------------------
add("fn_8_39BB0", MEMBER_FREE % {"base": "fn_801778A0"},
    MEMBER_FREE_BODY.replace("        %(base)s(arg0);\n", "").replace(
        "        if (arg0->blk != NULL) {\n            lwfree(arg0->blk);\n        }\n"
        "        if (arg1 > 0) {\n            fn_801778A0(arg0);\n        }\n",
        "        if (arg0->blk != NULL) {\n            lwfree(arg0->blk);\n        }\n"
        "        if (arg1 > 0) {\n            fn_801778A0(arg0);\n        }\n")
    % {"unit": "fn_8_39BB0", "base": "fn_801778A0"})


def main():
    out = Path(sys.argv[1] if len(sys.argv) > 1 else "/var/tmp/w_blob/hosts")
    out.mkdir(parents=True, exist_ok=True)
    want = sys.argv[2:] or list(UNITS)
    for unit in want:
        decls, funcs = UNITS[unit]
        (out / f"{unit}.c").write_text(HEAD % {"decls": decls, "free": FREE, "funcs": funcs})
    print(f"wrote {len(want)} hosts to {out}")


if __name__ == "__main__":
    main()
