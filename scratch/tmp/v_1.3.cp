#include "types.h"

extern "C" {
extern const f32 lbl_80387DA0;
extern const f32 lbl_80387DA4;
extern const f32 lbl_80387DB0;
extern const f32 lbl_80387DB4;
void fn_80060AD8(void *, f32 *, s32, s32, s32, f32, f32);
}

extern "C" void fn_80060A38(f32 *a0, f32 *a1, s32 a2, s32 a3, s32 a4, f32 a5) {
    f32 out[3];
    f32 dx;
    f32 dy;
    f32 dz;
    f32 d2;
    f32 r;
    f32 m;

    dx = a1[0] - a0[0];
    dy = a1[1] - a0[1];
    dz = a1[2] - a0[2];
    d2 = dx * dx + dy * dy + dz * dz;
    if (d2 > lbl_80387DB0) {
        r = __frsqrte(d2);
        out[0] = dx * r;
        out[1] = dy * r;
        out[2] = dz * r;
        m = __fres(r);
    } else {
        out[0] = lbl_80387DA4;
        out[1] = lbl_80387DB4;
        out[2] = lbl_80387DA4;
        m = lbl_80387DA0;
    }
    fn_80060AD8(a0, out, a2, a3, a4, a5, m);
}
