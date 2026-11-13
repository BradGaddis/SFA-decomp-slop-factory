#include "types.h"

extern f32 lbl_802FA2B0[];
extern f32 fn_8015F068(void *);
extern f32 fn_8015EFD0(void *);

void fn_80180A2C(void * __restrict param_1) {
    void *self = param_1;
    f32 s = fn_8015F068(self);
    f32 c = fn_8015EFD0(self);
    f32 m0 = lbl_802FA2B0[0];
    f32 m1 = lbl_802FA2B0[1];
    f32 m2 = lbl_802FA2B0[2];
    f32 m3 = lbl_802FA2B0[3];
    f32 m4 = lbl_802FA2B0[8];
    f32 m5 = lbl_802FA2B0[9];
    f32 m6 = lbl_802FA2B0[10];
    f32 m7 = lbl_802FA2B0[11];
    f32 q0 = m0 * c;
    f32 p0 = m4 * c;
    f32 q1 = m1 * c;
    f32 p1 = m5 * c;
    f32 q2 = m2 * c;
    f32 p2 = m6 * c;
    f32 q3 = m3 * c;
    f32 p3 = m7 * c;
    lbl_802FA2B0[2] = q2 + m6 * s;
    lbl_802FA2B0[3] = q3 + m7 * s;
    lbl_802FA2B0[0] = q0 + m4 * s;
    lbl_802FA2B0[1] = q1 + m5 * s;
    lbl_802FA2B0[8] = p0 - m0 * s;
    lbl_802FA2B0[9] = p1 - m1 * s;
    lbl_802FA2B0[10] = p2 - m2 * s;
    lbl_802FA2B0[11] = p3 - m3 * s;
}
