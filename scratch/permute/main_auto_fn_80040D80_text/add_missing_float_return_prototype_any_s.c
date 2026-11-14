#include "types.h"

extern f32 lbl_80385AA8;
extern const f32 lbl_80387544;
extern f64 lbl_80387578;
extern const f64 lbl_80387580;

u32 fn_80040D80(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, void const *arg1, void const *arg2) {
    f32 sp8;
    f32 temp_f31;
    f32 temp_f30;
    f32 temp_f5;
    f32 var_f2;
    f32 var_f3;
    f64 temp_f1;
    f64 temp_f1_2;
    f64 temp_f1_3;
    s32 temp_r3_2;
    s32 var_r0;
    u32 temp_r3;

    temp_f30 = M2C_FIELD(arg1, f32 *, 8) - M2C_FIELD(arg2, f32 *, 8);
    var_f3 = M2C_FIELD(arg1, f32 *, 4);
    temp_f31 = M2C_FIELD(arg1, f32 *, 0) - M2C_FIELD(arg2, f32 *, 0);
    temp_f5 = var_f3 - M2C_FIELD(arg2, f32 *, 4);
    var_f2 = (temp_f31 * temp_f31) + (temp_f30 * temp_f30);
    if (var_f2 > lbl_80387544) {
        temp_f1 = __frsqrte(var_f2);
        var_f3 = (f32) lbl_80387580;
        temp_f1_2 = lbl_80387578 * temp_f1 * -(((f64) var_f2 * (temp_f1 * temp_f1)) - (f64) var_f3);
        temp_f1_3 = lbl_80387578 * temp_f1_2 * -(((f64) var_f2 * (temp_f1_2 * temp_f1_2)) - (f64) var_f3);
        var_f2 = (f32) ((f64) var_f2 * (lbl_80387578 * temp_f1_3 * -(((f64) var_f2 * (temp_f1_3 * temp_f1_3)) - (f64) var_f3)));
    } else if (var_f2 < lbl_80387544) {
        var_f2 = lbl_80385AA8;
    } else {
        sp8 = var_f2;
        temp_r3_2 = (*( s32 *)(void *)&(sp8)) & 0x7F800000;
        if (temp_r3_2 != 0x7F800000) {
            if ((temp_r3_2 < 0x7F800000) != 0) {
                if (temp_r3_2 != 0) {
                    goto block_14;
                }
                if ((*( s32 *)(void *)&(sp8)) & 0x7FFFFF) {
                    var_r0 = 5;
                } else {
                    var_r0 = 3;
                }
            } else {
block_14:
                var_r0 = 4;
            }
        } else if ((*( s32 *)(void *)&(sp8)) & 0x7FFFFF) {
            var_r0 = 1;
        } else {
            var_r0 = 2;
        }
        if (var_r0 == 1) {
            var_f2 = lbl_80385AA8;
        }
    }
    M2C_FIELD(arg0, u32 *, 0) = fn_8015F1BC(-temp_f5, var_f2, var_f3);
    /* add `extern f32 fn_8015F1BC(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_r3 = fn_8015F1BC(temp_f31, temp_f30);
    M2C_FIELD(arg0, u32 *, 4) = temp_r3;
    return temp_r3;
}
