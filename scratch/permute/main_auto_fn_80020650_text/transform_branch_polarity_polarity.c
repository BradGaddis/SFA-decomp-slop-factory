#include "types.h"

__declspec(section ".data") extern f32 lbl_80385AA8;
extern const f32 lbl_80386F20;
extern f64 lbl_80386F28;
extern const f64 lbl_80386F30;

f32 fn_80020650(void *arg0, void *arg1) {
    f32 sp8;
    f32 var_f1;
    f64 temp_f2;
    f64 temp_f2_3;
    f64 temp_f2_4;
    s32 temp_r3;
    s32 var_r0;
    f32 t0, t1, t2;
    t0 = (*(f32 *)((u8 *)arg1 + 0)) - (*(f32 *)((u8 *)arg0 + 0));
    t1 = (*(f32 *)((u8 *)arg1 + 4)) - (*(f32 *)((u8 *)arg0 + 4));
    t2 = (*(f32 *)((u8 *)arg1 + 8)) - (*(f32 *)((u8 *)arg0 + 8));
    var_f1 = ((t0 * t0) + (t1 * t1)) + (t2 * t2);
    if (!(var_f1 > lbl_80386F20)) {
        return var_f1;
    }
        temp_f2_4 = __frsqrte(var_f1);
        temp_f2_3 = lbl_80386F28 * temp_f2_4 * -(((f64) var_f1 * (temp_f2_4 * temp_f2_4)) - lbl_80386F30);
        temp_f2 = lbl_80386F28 * temp_f2_3 * -(((f64) var_f1 * (temp_f2_3 * temp_f2_3)) - lbl_80386F30);
        return (f32) ((f64) var_f1 * (lbl_80386F28 * temp_f2 * -(((f64) var_f1 * (temp_f2 * temp_f2)) - lbl_80386F30)));
        }
        if (var_f1 < lbl_80386F20) {
        return lbl_80385AA8;
        }
        sp8 = var_f1;
        temp_r3 = (*(s32 *) &sp8) & 0x7F800000;
        switch (temp_r3) {
        case 0x7F800000:
        if ((*(s32 *) &sp8) & 0x7FFFFF) { var_r0 = 1; } else { var_r0 = 2; }
        break;
        case 0x0:
        if ((*(s32 *) &sp8) & 0x7FFFFF) { var_r0 = 5; } else { var_r0 = 3; }
        break;
        default:
        var_r0 = 4;
        break;
        }
        if (var_r0 == 1) {
        var_f1 = lbl_80385AA8;
}
