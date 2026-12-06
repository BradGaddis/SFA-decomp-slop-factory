#include "types.h"

extern const f32 lbl_80217280;
extern const f64 lbl_80217288;
extern const f64 lbl_80217290;
extern const f64 lbl_80217298;
extern const f32 lbl_802172A0;
extern const f32 lbl_802172A4;
extern const f64 lbl_802172A8;
extern const f32 lbl_802172B0;
extern const f32 lbl_802172B4;
extern const f64 lbl_802172B8;
__declspec(section ".data") extern f32 lbl_80385AA8;

extern f64 fn_801FF5C8(f32 x);

s32 fn_8019E244(s32 arg0, s32 arg1, s16 *arg2, s16 *arg3) {
    f32 sp8;
    f32 temp_f1;
    f32 temp_f5;
    f32 temp_f6;
    f32 var_f4;
    f64 temp_f7;
    f64 temp_f10;
    f64 temp_f8;
    f64 temp_f6_2;
    f64 temp_f3;
    f64 temp_f3_2;
    f64 temp_f3_3;
    f64 temp_f3_4;
    s32 var_r0;
    s32 temp_r3;
    s32 temp_r0;

    temp_f3_4 = fn_801FF5C8((lbl_80217280 * (f32) arg0) / (f32) arg1);
    temp_f7 = __frsqrte(lbl_80217288);
    temp_f10 = __frsqrte(lbl_80217288);
    temp_f7 = lbl_80217290 * temp_f7 * (lbl_80217298 - temp_f7 * temp_f7 * lbl_80217288);
    temp_f10 = lbl_80217290 * temp_f10 * (lbl_80217298 - temp_f10 * temp_f10 * lbl_80217288);
    temp_f7 = lbl_80217290 * temp_f7 * (lbl_80217298 - temp_f7 * temp_f7 * lbl_80217288);
    temp_f10 = lbl_80217290 * temp_f10 * (lbl_80217298 - temp_f10 * temp_f10 * lbl_80217288);
    temp_f7 = lbl_80217290 * temp_f7 * (lbl_80217298 - temp_f7 * temp_f7 * lbl_80217288);
    temp_f10 = lbl_80217290 * temp_f10 * (lbl_80217298 - temp_f10 * temp_f10 * lbl_80217288);
    temp_f5 = (f32) (lbl_80217288 * temp_f7) - (f32) temp_f3_4;
    temp_f6 = (f32) (lbl_80217288 * temp_f10) - lbl_802172A0;
    var_f4 = (temp_f5 + temp_f6) * (temp_f5 - temp_f6);

    if (var_f4 > lbl_802172A4) {
        temp_f3 = __frsqrte(var_f4);
        temp_f3_2 = lbl_80217290 * temp_f3 * -(((f64) var_f4 * (temp_f3 * temp_f3)) - lbl_80217298);
        temp_f3_3 = lbl_80217290 * temp_f3_2 * -(((f64) var_f4 * (temp_f3_2 * temp_f3_2)) - lbl_80217298);
        var_f4 = (f32) ((f64) var_f4 * (lbl_80217290 * temp_f3_3 * -(((f64) var_f4 * (temp_f3_3 * temp_f3_3)) - lbl_80217298)));
    } else if (var_f4 < lbl_802172A8) {
        var_f4 = lbl_80385AA8;
    } else {
        sp8 = var_f4;
        temp_r0 = (*(s32 *) &sp8) & 0x7F800000;
        switch (temp_r0) {                              /* irregular */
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
            var_f4 = lbl_80385AA8;
        }
    }

    temp_f1 = (temp_f5 - var_f4) / temp_f6;
    temp_r3 = (s32) (lbl_802172B0 * (lbl_802172B4 * temp_f1));
    *arg2 = (s16) temp_r3;
    *arg3 = (s16) (s32) (lbl_802172B0 * (-temp_f1 * temp_f1));
    return temp_r3;
}
