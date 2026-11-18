#include "types.h"












#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

typedef struct S_fn_8_51B44_0 {
    u8 f_000;
    u8 pad_001[0x1F];
    u8 * f_020;
    u8 pad_024[0x94];
    u8 * f_0B8;
} S_fn_8_51B44_0;

class C_51B44 {
public:
    void m(u8 *, u8 *);
};

typedef void (C_51B44::*PMF_51B44)(u8 *, u8 *);

typedef struct PMFW_51B44 {
    u32 __attribute__((aligned(16))) w[3];
} PMFW_51B44;

typedef struct DST_51B44 {
    s32 f00; s32 f04; s32 f08;
    s32 f0C; s32 f10; s32 f14; s32 f18; s32 f1C; s32 f20; s32 f24; s32 f28; s32 f2C;
    s32 f30; s32 f34; s32 f38;
    s32 f3C; s32 f40; s32 f44;
} DST_51B44;

typedef union U_51B44 {
    PMF_51B44 pmf;
    PMFW_51B44 w;
} U_51B44;

extern "C" s32 fn_801EF7D0(PMFW_51B44 *, s32, s32, s32);
extern "C" u8 lbl_8021C890[];
extern "C" u8 lbl_8_bss_4C1[];
extern "C" u8 lbl_8_data_2978[];

extern "C" void fn_8_51B44(S_fn_8_51B44_0 *arg0) {
    U_51B44 u;
    u8 *tbl = lbl_8_data_2978;
    DST_51B44 *d = (DST_51B44 *) (tbl + 0xFC);
    u8 *t7 = arg0->f_020;
    u8 *t30 = arg0->f_0B8;
    u8 *t31 = (u8 *) (*(s32 *) t7 + *(s32 *) (t30 + 4));
    u8 *slot = *(u8 **) (t7 + 0x20) + (*(s32 *) (t31 + 8) * 8);
    u8 *t6;

    if (*(s8 *) lbl_8_bss_4C1 == 0) {
        d->f00 = *(s32 *) (tbl + 0xC0);
        d->f04 = *(s32 *) (tbl + 0xC4);
        d->f08 = *(s32 *) (tbl + 0xC8);
        d->f0C = *(s32 *) (tbl + 0xCC);
        d->f10 = *(s32 *) (tbl + 0xD0);
        d->f14 = *(s32 *) (tbl + 0xD4);
        d->f18 = *(s32 *) (tbl + 0xD8);
        d->f1C = *(s32 *) (tbl + 0xDC);
        d->f20 = *(s32 *) (tbl + 0xE0);
        d->f24 = *(s32 *) (tbl + 0xE4);
        d->f28 = *(s32 *) (tbl + 0xE8);
        d->f2C = *(s32 *) (tbl + 0xEC);
        d->f30 = *(s32 *) (lbl_8021C890 + 0);
        d->f34 = *(s32 *) (lbl_8021C890 + 4);
        d->f38 = *(s32 *) (lbl_8021C890 + 8);
        d->f3C = *(s32 *) (tbl + 0xF0);
        d->f40 = *(s32 *) (tbl + 0xF4);
        d->f44 = *(s32 *) (tbl + 0xF8);
        *lbl_8_bss_4C1 = 1;
    }
    t6 = tbl + 0xFC + (*(s32 *) slot) * 0xC;
    u.w = *(PMFW_51B44 *) t6;
    if (fn_801EF7D0((PMFW_51B44 *)(&u.w),(s32) u.w.w[1],(s32) u.w.w[0],(s32) t6) != 0) {
        (((C_51B44 *) arg0)->*u.pmf)(t31, t30);
    }
    arg0->f_0B8 = t30 + 0x24;
}
