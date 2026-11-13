#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern const f32 lbl_80385AA8;
extern volatile f32 lbl_80386F20;
extern f64 lbl_80386F28;
extern const f64 lbl_80386F30;

u32 fn_80020510(f32 farg0, f32 farg1) {
    f32 sp8;
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f3;
    f32 var_f1;
    f64 temp_f2;
    f64 temp_f2_2;
    f64 temp_f2_3;
    s32 temp_r5;
    s32 var_r0;

    temp_f1 = *((u8 *)0);
    temp_f0 = M2C_FIELD(((u8 *)0), f32 *, 4);
    temp_f3 = M2C_FIELD(((u8 *)0), f32 *, 8);
    var_f1 = (temp_f3 * temp_f3) + ((temp_f1 * temp_f1) + (temp_f0 * temp_f0));
    if ((var_f1 > lbl_80386F20) != 0) {
        temp_f2 = __frsqrte(var_f1);
        temp_f2_2 = lbl_80386F28 * temp_f2 * -(((f64) var_f1 * (temp_f2 * temp_f2)) - lbl_80386F30);
        temp_f2_3 = lbl_80386F28 * temp_f2_2 * -(((f64) var_f1 * (temp_f2_2 * temp_f2_2)) - lbl_80386F30);
        var_f1 = (f32) ((f64) var_f1 * (lbl_80386F28 * temp_f2_3 * -(((f64) var_f1 * (temp_f2_3 * temp_f2_3)) - lbl_80386F30)));
    } else if (lbl_80386F20 > var_f1) {
        var_f1 = lbl_80385AA8;
    } else {
        sp8 = var_f1;
        temp_r5 = M2C_BITWISE(s32, sp8) & 0x7F800000;
        switch (temp_r5) {                          /* irregular */
        case 0x7F800000:
            if (M2C_BITWISE(s32, sp8) & 0x7FFFFF) {
                var_r0 = 1;
            } else {
                var_r0 = 2;
            }
            break;
        case 0x0:
            if (M2C_BITWISE(s32, sp8) & 0x7FFFFF) {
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
            var_f1 = lbl_80385AA8;
        }
    }
    ((s32)0);
    if (var_f1 == lbl_80386F20) {
        *((u8 *)0) = lbl_80386F20;
        M2C_FIELD(((u8 *)0), f32 *, 4) = (f32) lbl_80386F20;
        M2C_FIELD(((u8 *)0), f32 *, 8) = (f32) lbl_80386F20;
        return M2C_BITWISE(u32, var_f1);
    }
    *((u8 *)0) = *((u8 *)0) / var_f1;
    M2C_FIELD(((u8 *)0), f32 *, 4) = (f32) (M2C_FIELD(((u8 *)0), f32 *, 4) / var_f1);
    M2C_FIELD(((u8 *)0), f32 *, 8) = (f32) (M2C_FIELD(((u8 *)0), f32 *, 8) / var_f1);
    return M2C_BITWISE(u32, var_f1);
}
