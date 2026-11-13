#include "types.h"

extern "C" {
extern const f32 lbl_80386CB8;
extern const f64 lbl_80386CC0;
extern const f32 lbl_80386CC8;
extern s16 fn_8015F1BC(f32, f32);
}

extern "C" s16 *fn_80011F78(f32 *arg0, s16 *arg1) {
    f32 x;
    f32 s;
    f64 var;
    s16 a;
    s16 b;
    s16 c;
    s16 d;
    s16 t0;
    s16 t1;
    s16 t2;
    s16 na;
    s16 nb;
    s16 nc;

    if ((lbl_80386CB8 != arg0[1]) || (lbl_80386CB8 != arg0[4])) {
        x = -arg0[7];
        s = -(x * x) + lbl_80386CC8;
        if (lbl_80386CB8 == s) {
            var = lbl_80386CC0;
        } else {
            var = (f64) s * __frsqrte(s);
        }
        a = fn_8015F1BC(x, (f32) var);
        b = fn_8015F1BC(arg0[6], arg0[8]);
        c = fn_8015F1BC(arg0[1], arg0[4]);

        na = (s16) (0x8000 - a);
        nb = (s16) (b + 0x8000);
        nc = (s16) (c + 0x8000);
        t0 = arg1[0];
        t1 = arg1[1];
        t2 = arg1[2];
        if ((u32) ((a - t0) * (a - t0) + (b - t1) * (b - t1) + (c - t2) * (c - t2)) <=
            (u32) ((na - t0) * (na - t0) + (nb - t1) * (nb - t1) + (nc - t2) * (nc - t2))) {
            arg1[0] = a;
            arg1[1] = b;
            arg1[2] = c;
        } else {
            arg1[0] = na;
            arg1[1] = nb;
            arg1[2] = nc;
        }
    } else {
        d = arg1[0];
        if ((s32) ((s16) (0x4000 - d) * (s16) (0x4000 - d)) <=
            (s32) ((s16) (0xC000 - d) * (s16) (0xC000 - d))) {
            arg1[0] = 0x4000;
            arg1[1] = (s16) (arg1[2] - fn_8015F1BC(arg0[2], arg0[5]));
        } else {
            arg1[0] = -0x4000;
            arg1[1] = (s16) (-arg1[2] + fn_8015F1BC(-arg0[2], -arg0[5]));
        }
    }
    return arg1;
}
