#include "types.h"

extern "C" {
extern int fn_8015F1BC(f32, f32);
extern const f32 lbl_80386CB8;
extern const f32 lbl_80386CC8;
extern const f64 lbl_80386CC0;
}

extern "C" s16 *fn_80011F78(f32 const *arg0, s16 *arg1) {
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
    s16 d0;
    s16 d1;
    s16 d2;
    s16 e0;
    s16 e1;
    s16 e2;

    if ((arg0[1] != *(volatile const f32 *)&lbl_80386CB8) || (arg0[4] != *(volatile const f32 *)&lbl_80386CB8)) {
        x = -arg0[7];
        s = lbl_80386CC8 - x * x;
        if (*(volatile const f32 *)&lbl_80386CB8 == s) {
            var = lbl_80386CC0;
        } else {
            var = (f64) s * __frsqrte(s);
        }
        a = (s16) fn_8015F1BC(x, (f32) var);
        b = (s16) fn_8015F1BC(arg0[6], arg0[8]);
        c = (s16) fn_8015F1BC(arg0[1], arg0[4]);

        na = (s16) (0x8000 - a);
        nb = (s16) (b + 0x8000);
        nc = (s16) (c + 0x8000);
        t0 = arg1[0];
        t1 = arg1[1];
        t2 = arg1[2];
        d0 = (s16) (na - t0);
        d1 = (s16) (nb - t1);
        d2 = (s16) (nc - t2);
        e0 = (s16) (a - t0);
        e1 = (s16) (b - t1);
        e2 = (s16) (c - t2);
        if ((u32) (e0 * e0 + e1 * e1 + e2 * e2) <= (u32) (d0 * d0 + d1 * d1 + d2 * d2)) {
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
