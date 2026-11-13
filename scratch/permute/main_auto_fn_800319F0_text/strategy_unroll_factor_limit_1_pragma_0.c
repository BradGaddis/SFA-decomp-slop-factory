#pragma ppc_unroll_factor_limit 1
#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern f32 lbl_80385AA8;
extern const f32 lbl_80387308;
extern f64 lbl_80387310;
extern const f64 lbl_80387318;
extern f32 lbl_80387350;

u32 fn_800319F0(u32 arg0, u32 arg1, u32 arg2, f32 farg0, f32 farg1, f32 farg2, f32 farg3) {
    f32 spC;
    f32 sp8;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f1;
    f32 temp_f4;
    f32 var_f1;
    f32 var_f1_2;
    f32 var_f2;
    f32 var_f2_2;
    f64 temp_f1_2;
    f64 temp_f1_3;
    f64 temp_f1_4;
    s32 temp_r3;
    s32 temp_r3_2;
    s32 var_r0;
    s32 var_r0_2;
    s32 var_r28;
    s32 var_r28_2;
    u32 var_r3;
    u32 var_r3_2;

    temp_f1 = M2C_FIELD(arg2, f32 *, 0);
    temp_f0 = M2C_FIELD(arg2, f32 *, 8);
    temp_f4 = (temp_f1 * temp_f1) + (temp_f0 * temp_f0);
    spC = temp_f4;
    temp_r3 = M2C_BITWISE(s32, spC) & 0x7F800000;
    switch (temp_r3) {                              /* switch 1; irregular */
    case 0x7F800000:                                /* switch 1 */
        if (M2C_BITWISE(s32, spC) & 0x7FFFFF) {
            var_r0 = 1;
        } else {
            var_r0 = 2;
        }
        break;
    case 0x0:                                       /* switch 1 */
        if (M2C_BITWISE(s32, spC) & 0x7FFFFF) {
            var_r0 = 5;
        } else {
            var_r0 = 3;
        }
        break;
    default:                                        /* switch 1 */
        var_r0 = 4;
        break;
    }
    if (var_r0 == 2) {
        var_f2 = lbl_80387350;
    } else if (temp_f4 > lbl_80387308) {
        temp_f1_2 = __frsqrte(temp_f4);
        temp_f1_3 = lbl_80387310 * temp_f1_2 * -(((f64) temp_f4 * (temp_f1_2 * temp_f1_2)) - lbl_80387318);
        temp_f1_4 = lbl_80387310 * temp_f1_3 * -(((f64) temp_f4 * (temp_f1_3 * temp_f1_3)) - lbl_80387318);
        var_f2 = (f32) ((f64) temp_f4 * (lbl_80387310 * temp_f1_4 * -(((f64) temp_f4 * (temp_f1_4 * temp_f1_4)) - lbl_80387318)));
    } else if (lbl_80387308 > temp_f4) {
        var_f2 = lbl_80385AA8;
    } else {
        sp8 = temp_f4;
        temp_r3_2 = M2C_BITWISE(s32, sp8) & 0x7F800000;
        switch (temp_r3_2) {                        /* switch 2; irregular */
        case 0x7F800000:                            /* switch 2 */
            if (M2C_BITWISE(s32, sp8) & 0x7FFFFF) {
                var_r0_2 = 1;
            } else {
                var_r0_2 = 2;
            }
            break;
        case 0x0:                                   /* switch 2 */
            if (M2C_BITWISE(s32, sp8) & 0x7FFFFF) {
                var_r0_2 = 5;
            } else {
                var_r0_2 = 3;
            }
            break;
        default:                                    /* switch 2 */
            var_r0_2 = 4;
            break;
        }
        if (var_r0_2 == 1) {
            var_f2 = lbl_80385AA8;
        } else {
            var_f2 = temp_f4;
        }
    }
    var_r28 = 0;
    var_f1 = -M2C_FIELD(arg2, f32 *, 4);
    if (var_f2 < lbl_80387308) {
        var_f2 = -var_f2;
        var_r28 = 1;
    }
    if (var_f1 < lbl_80387308) {
        var_f1 = -var_f1;
        var_r28 |= 2;
    }
    if (var_f1 > var_f2) {
        temp_f0_2 = var_f2;
        var_r28 |= 4;
        var_f2 = var_f1;
        var_f1 = temp_f0_2;
    }
    if (lbl_80387308 == var_f2) {
        var_r3_2 = 0;
    } else {
        var_r3_2 = fn_8015F100(var_f1 / var_f2, var_f2);
        if (var_r28 & 4) {
            var_r3_2 = 0x4000 - var_r3_2;
        }
        if (var_r28 & 1) {
            var_r3_2 = 0x8000 - var_r3_2;
        }
        if (var_r28 & 2) {
            var_r3_2 = (u32) -(s32) var_r3_2;
        }
    }
    var_f2_2 = M2C_FIELD(arg2, f32 *, 8);
    var_r28_2 = 0;
    M2C_FIELD(arg0, M2C_UNK *, 0) = var_r3_2;
    var_f1_2 = M2C_FIELD(arg2, f32 *, 0);
    if (var_f2_2 < lbl_80387308) {
        var_f2_2 = -var_f2_2;
        var_r28_2 = 1;
    }
    if (var_f1_2 < lbl_80387308) {
        var_f1_2 = -var_f1_2;
        var_r28_2 |= 2;
    }
    if (var_f1_2 > var_f2_2) {
        temp_f0_3 = var_f2_2;
        var_r28_2 |= 4;
        var_f2_2 = var_f1_2;
        var_f1_2 = temp_f0_3;
    }
    if (lbl_80387308 == var_f2_2) {
        var_r3 = 0;
    } else {
        var_r3 = fn_8015F100(var_f1_2 / var_f2_2, var_f2_2);
        if (var_r28_2 & 4) {
            var_r3 = 0x4000 - var_r3;
        }
        if (var_r28_2 & 1) {
            var_r3 = 0x8000 - var_r3;
        }
        if (var_r28_2 & 2) {
            var_r3 = (u32) -(s32) var_r3;
        }
    }
    M2C_FIELD(arg1, M2C_UNK *, 0) = var_r3;
    return var_r3;
}
