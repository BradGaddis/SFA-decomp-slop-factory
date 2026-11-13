#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern u32 fn_8012D470();
__declspec(section ".data") extern u8 lbl_802FBA80[];
extern u32 lbl_80386A40;
extern s32 fn_80175658(void *, u32, void *);
extern void DCFlushRange(void *, u32);

typedef struct {
    f32 f;
    u32 u;
} Pair;

u32 fn_80176834(u8 *arg0, u32 arg1, u32 arg2, f32 farg0) {
    f32 sp8;
    s32 bits;
    s32 cls;
    s32 mask;
    u32 i;
    u32 orig;
    u8 *p;
    u8 *base;
    u32 idx;
    Pair *e;

    orig = arg2;
    sp8 = farg0;
    bits = *(s32 *)(void *)&sp8;
    mask = bits & 0x7F800000;
    switch (mask) {
    case 0x7F800000:
        if (bits & 0x7FFFFF) {
            cls = 1;
        } else {
            cls = 2;
        }
        break;
    case 0:
        if (bits & 0x7FFFFF) {
            cls = 5;
        } else {
            cls = 3;
        }
        break;
    default:
        cls = 4;
        break;
    }
    if (cls == 1) {
        return -1U;
    }
    if (*(u32 *)lbl_802FBA80 >= lbl_80386A40) {
        return -1U;
    }
    p = arg0;
    i = 0;
    while (i < arg1) {
        if (arg2 & 1) {
            DCFlushRange(*(void **)p, *(u32 *)(p + 4));
        }
        arg2 >>= 1;
        i += 1;
        p += 8;
    }
    if (orig != 0) {
        fn_8012D470();
    }
    idx = *(u32 *)lbl_802FBA80;
    base = *(u8 **)(lbl_802FBA80 + 0x1C);
    ((f32 *) base)[idx * 2] = farg0;
    e = (Pair *)(*(u8 **)(lbl_802FBA80 + 0x1C) + *(u32 *)lbl_802FBA80 * 8);
    e->u = fn_80175658(arg0, arg1, base);
    *(u32 *)lbl_802FBA80 = *(u32 *)lbl_802FBA80 + 1;
    return 0U;
}
