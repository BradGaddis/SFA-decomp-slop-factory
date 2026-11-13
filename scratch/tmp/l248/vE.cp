#include "types.h"

extern "C" const f32 lbl_803894F0;

extern "C" f32 fn_800E15B0(f32 * arg0, f64 farg0) {
    f32 sp10;
    f32 spC;
    f32 sp8;
    f32 temp_f1;
    f32 temp_f3;
    s32 temp_r0;
    s32 temp_r4;
    s32 var_r0;

    temp_f3 = (f32) farg0;
    sp8 = farg0;
    spC = temp_f3;
    temp_r4 = (*( s32 *)(void *)&(spC)) & 0x7F800000;
    switch (temp_r4) {
    case 0x7F800000:
        if (M2C_BITWISE(s32, spC) & 0x7FFFFF) {
            var_r0 = 1;
        } else {
            var_r0 = 2;
        }
        break;
    case 0x0:
        if (M2C_BITWISE(s32, spC) & 0x7FFFFF) {
            var_r0 = 5;
        } else {
            var_r0 = 3;
        }
        break;
    default:
        var_r0 = 4;
        break;
    }
    if (var_r0 == 1) {
        *arg0 = temp_f3;
        return lbl_803894F0;
    }
    if (var_r0 == 2) {
        *arg0 = temp_f3;
        return sp8;
    }
    if (var_r0 == 3) {
        *arg0 = temp_f3;
        return sp8;
    }
    if (var_r0 == 5) {
        *arg0 = lbl_803894F0;
        return sp8;
    }
    temp_r0 = (s32) temp_f3;
    temp_f1 = temp_f3 - (f32) temp_r0;
    sp10 = temp_f1;
    if ((*( s32 *)(void *)&(sp10)) == 0) {
        *arg0 = temp_f3;
        return lbl_803894F0;
    }
    if ((s32) ((*( s32 *)(void *)&(sp8)) & 0x7F800000) < 0x4B800000) {
        *arg0 = (f32) temp_r0;
        return temp_f1;
    }
    *arg0 = temp_f3;
    return lbl_803894F0;
}
