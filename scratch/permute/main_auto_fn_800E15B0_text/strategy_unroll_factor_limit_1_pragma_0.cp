#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern "C" const f32 lbl_803894F0;

extern "C" f32 fn_800E15B0(f32 *arg0, f64 farg0) {
    f32 sp10;
    f32 spC;
    f32 sp8;
    f32 t;
    s32 var_r0;

    t = (f32) farg0;
    sp8 = farg0;
    spC = t;
    switch ((*(s32 *)(void *)&spC) & 0x7F800000) {
    case 0x7F800000:
        if ((*(s32 *)(void *)&spC) & 0x7FFFFF) {
            var_r0 = 1;
        } else {
            var_r0 = 2;
        }
        break;
    case 0:
        if ((*(s32 *)(void *)&spC) & 0x7FFFFF) {
            var_r0 = 5;
        } else {
            var_r0 = 3;
        }
        break;
    default:
        var_r0 = 4;
        break;
    }
    switch (var_r0) {
    case 1:
    case 3:
        *arg0 = t;
        return sp8;
    case 2:
        *arg0 = t;
        return lbl_803894F0;
    case 5:
        *arg0 = lbl_803894F0;
        return sp8;
    default:
        break;
    }
    sp10 = t - (f32) (s32) t;
    if ((*(s32 *)(void *)&sp10) == 0) {
        goto zero;
    }
    if (((*(s32 *)(void *)&sp8) & 0x7F800000) < 0x4B800000) {
        goto arith;
    }
zero:
    *arg0 = t;
    return lbl_803894F0;
arith:
    *arg0 = (f32) (s32) t;
    return sp10;
}
