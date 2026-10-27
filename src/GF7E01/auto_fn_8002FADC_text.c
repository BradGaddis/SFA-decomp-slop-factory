#include "types.h"

__declspec(section ".data") extern f32 lbl_80385AA8;
extern const f32 lbl_803871EC;
extern f64 lbl_803872E8;
extern const f64 lbl_803872F0;

f32 fn_8002FADC(f32 farg0) {
    f32 sp8;
    f32 var_f1;
    f64 temp_f2;
    f64 temp_f2_2;
    f64 temp_f2_3;
    s32 temp_r3;
    s32 var_r0;

    var_f1 = farg0;
    if (var_f1 > lbl_803871EC) {
        temp_f2_2 = __frsqrte(var_f1);
        temp_f2_3 = lbl_803872E8 * temp_f2_2 * -(((f64) var_f1 * (temp_f2_2 * temp_f2_2)) - lbl_803872F0);
        temp_f2 = lbl_803872E8 * temp_f2_3 * -(((f64) var_f1 * (temp_f2_3 * temp_f2_3)) - lbl_803872F0);
        return (f32) ((f64) var_f1 * (lbl_803872E8 * temp_f2 * -(((f64) var_f1 * (temp_f2 * temp_f2)) - lbl_803872F0)));
    }
    if (var_f1 < lbl_803871EC) {
        return lbl_80385AA8;
    }
    sp8 = var_f1;
    temp_r3 = (*(s32 *) &sp8) & 0x7F800000;
    switch (temp_r3) {                              /* irregular */
    case 0x7F800000:
        if ((*(s32 *) &sp8) & 0x7FFFFF) {
            var_r0 = 1;
        } else {
            var_r0 = 2;
        }
        break;
    case 0x0:
        if ((*(s32 *) &sp8) & 0x7FFFFF) {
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
    return var_f1;
}
