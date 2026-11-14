#pragma ppc_unroll_factor_limit 1
#pragma ppc_unroll_factor_limit 1
#include "types.h"




#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

typedef struct { f32 x; f32 y; f32 z; } Vec3;

typedef struct {
    f32 f0;
    f32 f4;
    u8 pad8[0x14 - 0x8];
    f32 f14;
    u8 pad18[0x432 - 0x18];
    s16 h432;
    u8 pad434[0x480 - 0x434];
    f32 f480;
    f32 f484;
} GObj;

extern "C" u8 lbl_802A2B60[];
extern "C" GObj lbl_802BD430;
extern "C" const f32 lbl_80388108;
extern "C" const f32 lbl_8038810C;
extern "C" const f32 lbl_80388110;
extern "C" const f32 lbl_80388114;
extern "C" const f32 lbl_80388150;
extern "C" const f64 lbl_80388100;

extern "C" u32 fn_8015F1BC(f32, f32);
extern "C" f32 fn_80074BDC(void *, f32);
extern "C" void fn_8001295C(void *, void *, u32);
extern "C" void fn_800131C4(void *, void *, void *);

extern "C" f32 fn_80076554(u32 arg0, f32 x, f32 y) {
    s16 spC;
    s16 spA;
    s16 sp8;
    Vec3 sp10;
    Vec3 sp1C;
    GObj *g;
    f32 d2;
    f32 len;
    f32 t;
    f32 q;
    f32 frac;
    f32 ang;
    f64 inv;
    u16 id;

    switch (lbl_802A2B60[0x13E]) {
    case 4:
        return lbl_80388150;
    case 8:
        return fn_80074BDC((void *)((void *)((void *)((void *) arg0))),x);
    case 7:
        break;
    default:
        return lbl_80388114;
    }

    g = &lbl_802BD430;
    id = (u16) fn_8015F1BC(x, y);
    d2 = x * x + y * y;
    inv = (lbl_80388108 == d2) ? 0.0 : (f64) d2 * __frsqrte(d2);
    len = (f32) inv;
    t = len - (f32) (s32) (len / g->f4) * g->f4;
    q = (f32) id / (f32) g->h432;
    frac = q - (f32) (s32) q;
    ang = g->f0 * frac;
    ang = fn_80074BDC((void *)((void *)((void *)(&sp10))),ang);
    len = len * g->f484;
    ang = (g->f480 - g->f14) * __fres(len * len + lbl_80388110) + ang;
    sp8 = 0;
    *((s32 *) &spA) = id;
    spC = 0;
    fn_8001295C((void *)((void *)((void *)(&sp1C))),(void *)((void *)((void *)(&sp8))),0);
    fn_800131C4((void *)((void *)((void *)((void *) arg0))),(void *)((void *)((void *)(&sp10))),(void *)((void *)((void *)(&sp1C))));
    return ang;
}
