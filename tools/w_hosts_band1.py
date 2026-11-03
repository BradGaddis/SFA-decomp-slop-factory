#!/usr/bin/env python3
"""w_hosts_band1.py - emit the smallest unfinished hosts of the lwalloc family.

Band 1 is the 400-600 B units: a scalar deleting destructor in front of the free
blob, i.e. a vtable store plus one or two inlined base destructors and a member
smart-pointer release.  Nothing here is unit-specific except the symbol names and
the member offsets, which are written out per row.

    python3 tools/w_hosts_band1.py /var/tmp/w_hosts/cand
"""
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent
sys.path.insert(0, str(ROOT))
from w_hosts_lib import BASE_DECLS, write  # noqa: E402

FN = "extern void fn_801F75F0(const char *fmt, ...);\n"


def decls(extra=""):
    return FN + extra + BASE_DECLS


ROWS = {}

# --- scalar deleting destructor, base dtor inlined at a member offset ----------
# id, vtable, member offset, member-slot test, callee, callee second arg or None,
# then the base destructor call and the free.
ROWS["fn_8_4414"] = (decls(
    "extern u32 lbl_8_data_1124;\n"
    "extern void fn_8_C300(void *self);\n"
    "extern f32 fn_8_4638(void *self, void *p);\n"
    "typedef struct Obj Obj;\n"
    "struct Obj { u32 vt; u32 f4; u32 f8; u32 fC; u32 f10; u32 f14; u32 f18; void *f1C; };\n"), """\
static inline void fn_8_4414_dtor2(void *p)
{
    if (p != NULL) {
        if (((Obj *)p)->f1C != NULL) {
            fn_8_C300(p);
        }
    }
}

static inline void fn_8_4414_dtor1(void *p)
{
    if (p != NULL) {
        fn_8_4414_dtor2(p);
    }
}

void *fn_8_4414(void *arg0, s16 arg1)
{
    if (arg0 != NULL) {
        *(u32 **)arg0 = &lbl_8_data_1124;
        fn_8_4414_dtor1((u8 *)arg0 + 0x18);
        fn_8_4638(arg0, NULL);
        if (arg1 > 0) {
            lwfree((u8 *)arg0 - 4);
        }
    }
    return arg0;
}
""")

# --- 508 B: same shape, member dtor at +8, then the 128C/1334 vtable chain -----
ROWS["fn_8_4638"] = (decls(
    "extern u32 lbl_8_data_11E4;\n"
    "extern u32 lbl_8_data_128C;\n"
    "extern u32 lbl_8_data_1334;\n"
    "extern void fn_8_B728(void *self);\n"
    "typedef struct Obj Obj;\n"
    "struct Obj { u32 vt; u32 f4; u32 f8; void *fC; };\n"), """\
static inline void fn_8_4638_dtor2(void *p)
{
    if (p != NULL) {
        if (((Obj *)p)->fC != NULL) {
            fn_8_B728(p);
        }
    }
}

static inline void fn_8_4638_dtor1(void *p)
{
    if (p != NULL) {
        fn_8_4638_dtor2(p);
    }
}

static inline void fn_8_4638_base2(void *p)
{
    if (p != NULL) {
        *(u32 **)p = &lbl_8_data_1334;
    }
}

static inline void fn_8_4638_base1(void *p)
{
    if (p != NULL) {
        *(u32 **)p = &lbl_8_data_128C;
        fn_8_4638_base2(p);
    }
}

void *fn_8_4638(void *arg0, s16 arg1)
{
    if (arg0 != NULL) {
        *(u32 **)arg0 = &lbl_8_data_11E4;
        fn_8_4638_dtor1((u8 *)arg0 + 0x08);
        fn_8_4638_base1(arg0);
        if (arg1 > 0) {
            lwfree((u8 *)arg0 - 4);
        }
    }
    return arg0;
}
""")

# --- 540 B: member dtor at +0x18 then the base 4638, no chain -----------------
ROWS["fn_8_37148"] = (decls(
    "extern u32 lbl_8_data_1CA4;\n"
    "extern f32 fn_8_4638(void *self, void *p);\n"
    "extern f32 fn_8_40CCC(void *self, s32 p);\n"), """\
static inline void fn_8_37148_dtor2(void *p)
{
    if (p != NULL) {
        fn_8_40CCC(p, 0);
    }
}

static inline void fn_8_37148_dtor1(void *p)
{
    if (p != NULL) {
        fn_8_37148_dtor2(p);
    }
}

void *fn_8_37148(void *arg0, s16 arg1)
{
    if (arg0 != NULL) {
        *(u32 **)arg0 = &lbl_8_data_1CA4;
        fn_8_37148_dtor1((u8 *)arg0 + 0x18);
        fn_8_4638(arg0, NULL);
        if (arg1 > 0) {
            lwfree((u8 *)arg0 - 4);
        }
    }
    return arg0;
}
""")

# --- 548 B: member dtor at +0x1c with a -1 argument, then the 128C/1334 chain -
ROWS["fn_8_37880"] = (decls(
    "extern u32 lbl_8_data_1D68;\n"
    "extern u32 lbl_8_data_128C;\n"
    "extern u32 lbl_8_data_1334;\n"
    "extern f32 fn_8_39BB0(void *self, s32 p);\n"), """\
static inline void fn_8_37880_base2(void *p)
{
    if (p != NULL) {
        *(u32 **)p = &lbl_8_data_1334;
    }
}

static inline void fn_8_37880_base1(void *p)
{
    if (p != NULL) {
        *(u32 **)p = &lbl_8_data_128C;
        fn_8_37880_base2(p);
    }
}

void *fn_8_37880(void *arg0, s16 arg1)
{
    if (arg0 != NULL) {
        *(u32 **)arg0 = &lbl_8_data_1D68;
        fn_8_39BB0((u8 *)arg0 + 0x1c, -1);
        fn_8_37880_base1(arg0);
        if (arg1 > 0) {
            lwfree((u8 *)arg0 - 4);
        }
    }
    return arg0;
}
""")

# --- smart pointer release: refcount to zero frees the block, then null it -----
ROWS["fn_8_6578"] = (decls(
    "extern void fn_801778A0(void *self);\n"
    "typedef struct Ref Ref;\n"
    "struct Ref { s32 cnt; };\n"
    "typedef struct Obj Obj;\n"
    "struct Obj { void *f0; Ref *f4; };\n"
    "static inline void obj_delete(void *p)\n"
    "{\n"
    "    if (p != NULL) {\n"
    "        (*((void (**)(void *, s32))((u8 *)(*(void ***)p) + 8)))(p, 1);\n"
    "    }\n"
    "}\n"), """\
void fn_8_6578(Obj *arg0, s16 arg1)
{
    if (arg0 != NULL) {
        if (arg0->f4 != NULL) {
            if (--arg0->f4->cnt == 0) {
                lwfree(arg0->f4);
            }
        }
        obj_delete(arg0->f0);
        arg0->f4 = NULL;
        arg0->f0 = NULL;
        if (arg1 > 0) {
            fn_801778A0(arg0);
        }
    }
}
""")

ROWS["fn_8_B0C8"] = (decls(
    "extern void fn_801778A0(void *self);\n"
    "typedef struct Ref Ref;\n"
    "struct Ref { s32 cnt; };\n"
    "typedef struct Obj Obj;\n"
    "struct Obj { u32 f0; u32 f4; u32 f8; u32 fC; u32 f10; void *f14; Ref *f18; };\n"), """\
void fn_8_B0C8(Obj *arg0, s16 arg1)
{
    if (arg0 != NULL) {
        if (arg0->f4 - (u32)arg0 != 4) {
            if (arg0->f14 != NULL) {
                if (arg0->f18 != NULL) {
                    if (--arg0->f18->cnt == 0) {
                        lwfree(arg0->f18);
                    }
                }
            }
        }
        arg0->f18 = NULL;
        arg0->f14 = NULL;
        if (arg1 > 0) {
            fn_801778A0(arg0);
        }
    }
}
""")

ROWS["fn_8_B4D8"] = (decls(
    "typedef struct Ref Ref;\n"
    "struct Ref { s32 cnt; };\n"
    "typedef struct Obj Obj;\n"
    "struct Obj { u32 f0; u32 f4; u32 f8; u32 fC; u32 f10; void *f14; Ref *f18; };\n"), """\
void fn_8_B4D8(void *arg0, Obj *arg1)
{
    if (arg1 != NULL) {
        if (arg1->f14 != NULL) {
            if (arg1->f18 != NULL) {
                if (--arg1->f18->cnt == 0) {
                    lwfree(arg1->f18);
                }
            }
        }
        arg1->f18 = NULL;
        arg1->f14 = NULL;
    }
}
""")

ROWS["fn_8_BCD0"] = (decls(
    "extern void fn_801778A0(void *self);\n"
    "typedef struct Ref Ref;\n"
    "struct Ref { s32 cnt; };\n"
    "typedef struct Obj Obj;\n"
    "struct Obj { u32 f0; u32 f4; u32 f8; u32 fC; void *f10; Ref *f14; };\n"), """\
void fn_8_BCD0(Obj *arg0, s16 arg1)
{
    if (arg0 != NULL) {
        if (arg0->f10 != NULL) {
            if (arg0->f14 != NULL) {
                if (--arg0->f14->cnt == 0) {
                    lwfree(arg0->f14);
                }
            }
        }
        arg0->f14 = NULL;
        arg0->f10 = NULL;
        if (arg1 > 0) {
            fn_801778A0(arg0);
        }
    }
}
""")

ROWS["fn_8_C0D8"] = (decls(
    "typedef struct Ref Ref;\n"
    "struct Ref { s32 cnt; };\n"
    "typedef struct Obj Obj;\n"
    "struct Obj { u32 f0; u32 f4; u32 f8; u32 fC; void *f10; Ref *f14; };\n"
    "typedef struct Sp Sp;\n"
    "struct Sp { void *ptr; Ref *ref; };\n"
    "static inline void obj_delete(void *p)\n"
    "{\n"
    "    if (p != NULL) {\n"
    "        (*((void (**)(void *, s32))((u8 *)(*(void ***)p) + 8)))(p, 1);\n"
    "    }\n"
    "}\n"), """\
static inline void fn_8_C0D8_sp(void *p)
{
    if (p != NULL) {
        if (((Sp *)p)->ref != NULL) {
            if (--((Sp *)p)->ref->cnt == 0) {
                lwfree(((Sp *)p)->ref);
            }
        }
        obj_delete(((Sp *)p)->ptr);
        ((Sp *)p)->ref = NULL;
        ((Sp *)p)->ptr = NULL;
    }
}

void fn_8_C0D8(void *arg0, Obj *arg1)
{
    if (arg1 != NULL) {
        fn_8_C0D8_sp((u8 *)arg1 + 0x10);
    }
}
""")


def main():
    out = sys.argv[1] if len(sys.argv) > 1 else "/var/tmp/w_hosts/cand"
    want = sys.argv[2:] or list(ROWS)
    for unit in want:
        d, f = ROWS[unit]
        print(write(out, unit, d, f))
    print(f"{len(want)} host sources in {out}")


if __name__ == "__main__":
    main()
