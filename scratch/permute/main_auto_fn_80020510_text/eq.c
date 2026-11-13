#include "types.h"

extern f32 lbl_80385AA8[];
extern const f32 lbl_80386F20;
extern const f64 lbl_80386F28;
extern const f64 lbl_80386F30;

void fn_80020510(f32 *out, const f32 *in) {
    f32 var_f1;
    f32 x2;
    f32 y2;
    f32 z2;
    f32 sp8;
    f64 temp_f2;
    f64 temp_f2_2;
    f64 temp_f2_3;
    s32 var_r0;
    s32 temp_r5;

    x2 = in[0] * in[0];
    y2 = in[1] * in[1];
    z2 = in[2] * in[2];
    var_f1 = z2 + (x2 + y2);
    if (var_f1 > lbl_80386F20) {
        temp_f2 = __frsqrte(var_f1);
        temp_f2_2 = lbl_80386F28 * temp_f2 * -(((f64) var_f1 * (temp_f2 * temp_f2)) - lbl_80386F30);
        temp_f2_3 = lbl_80386F28 * temp_f2_2 * -(((f64) var_f1 * (temp_f2_2 * temp_f2_2)) - lbl_80386F30);
        var_f1 = (f32) ((f64) var_f1 * (lbl_80386F28 * temp_f2_3 * -(((f64) var_f1 * (temp_f2_3 * temp_f2_3)) - lbl_80386F30)));
    } else if (var_f1 == lbl_80386F20) {
        var_f1 = lbl_80385AA8[0];
    } else {
        sp8 = var_f1;
        temp_r5 = M2C_BITWISE(s32, sp8) & 0x7F800000;
        switch (temp_r5) {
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
            var_f1 = lbl_80385AA8[0];
        }
    }
    if (var_f1 <= lbl_80386F20) {
        out[0] = lbl_80386F20;
        out[1] = lbl_80386F20;
        out[2] = lbl_80386F20;
    } else {
        out[0] = in[0] / var_f1;
        out[1] = in[1] / var_f1;
        out[2] = in[2] / var_f1;
    }
}
