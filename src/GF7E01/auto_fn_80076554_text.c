#include "types.h"

typedef struct { f32 x; f32 y; f32 z;
    u8 _pad8[0x8];
} Vec3;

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

extern u8 lbl_802A2B60[];
extern GObj lbl_802BD430;
extern const f32 lbl_80388108;
extern const f32 lbl_8038810C;
extern const f32 lbl_80388110;
extern const f32 lbl_80388114;
extern const f32 lbl_80388150;
extern const f64 lbl_80388100;
extern const f64 lbl_80388118;

extern u32 fn_8015F1BC(f32, f32);
extern f32 fn_80074BDC(void *, f32);
extern void fn_8001295C(void *, void *, u32);
extern void fn_800131C4(void *, void *, void *);

f32 fn_80076554(u32 arg0, f32 x, f32 y) {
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
    volatile f32 dead_t;
    volatile f32 dead_u;
    f32 ang;
    f64 inv;
    s16 id;

    switch (lbl_802A2B60[0x13E]) {
    case 4:
        return lbl_80388150;
    case 8:
        return fn_80074BDC((void *) arg0, x);
    case 7:

    g = &lbl_802BD430;
    id = (s16) fn_8015F1BC(x, y);
    d2 = x * x + y * y;
    inv = (lbl_80388108 == d2) ? lbl_80388100 : (f64) d2 * __frsqrte(d2);
    len = (f32) inv;
    t = len - (f32) (s32) (len / g->f4) * g->f4;
    q = (f32) id / (f32) g->h432;
    frac = q - (f32) (s32) q;
    ang = g->f0 * frac;
    dead_t = len - (f32) (s32) (len / g->f4) * g->f4;
    dead_u = dead_t - lbl_8038810C * g->f4;
    ang = fn_80074BDC(&sp10, ang);
    len = len * g->f484;
    ang = (g->f480 - g->f14) * __fres(len * len + lbl_80388110) + ang;
    sp8 = 0;
    spA = id;
    spC = 0;
    fn_8001295C(&sp1C, &sp8, 0);
    fn_800131C4((void *) arg0, &sp10, &sp1C);
            return ang;
    default:
        return lbl_80388114;
    }
}
