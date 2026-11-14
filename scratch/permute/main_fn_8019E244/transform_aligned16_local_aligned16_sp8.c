#include "types.h"

__declspec(section ".data") extern f32 lbl_80217280;
__declspec(section ".data") extern f64 lbl_80217288;
__declspec(section ".data") extern f64 lbl_80217290;
__declspec(section ".data") extern f64 lbl_80217298;
__declspec(section ".data") extern f32 lbl_802172A0;
__declspec(section ".data") extern f32 lbl_802172A4;
__declspec(section ".data") extern f64 lbl_802172A8;
__declspec(section ".data") extern const f32 lbl_802172B0;
__declspec(section ".data") extern const f32 lbl_802172B4;
extern f32 lbl_80385AA8;

u32 fn_8019E244(u32 arg0, u32 arg1, u32 arg2, u32 arg3, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7) {
    f32 __attribute__((aligned(16))) sp8;
    f32 temp_f3_4;
    f32 temp_f5;
    f32 temp_f6_3;
    f32 var_f4;
    f64 temp_f10;
    f64 temp_f3;
    f64 temp_f3_2;
    f64 temp_f3_3;
    f64 temp_f6;
    f64 temp_f6_2;
    f64 temp_f7;
    f64 temp_f8;
    f64 temp_f8_2;
    s16 temp_r3;
    s32 var_r0;
    s32 temp_r3_2;

    temp_f7 = __frsqrte(lbl_80217288);
    temp_f10 = __frsqrte(lbl_80217288);
    temp_f8 = lbl_80217290 * temp_f7 * -((lbl_80217288 * (temp_f7 * temp_f7)) - lbl_80217298);
    temp_f6 = lbl_80217290 * temp_f10 * -((lbl_80217288 * (temp_f10 * temp_f10)) - lbl_80217298);
  temp_f6_2 = temp_f6 * lbl_80217290 * -((lbl_80217288 * (temp_f6 * temp_f6)) - lbl_80217298);
     temp_f8_2 = lbl_80217290 * temp_f8 * -((lbl_80217288 * (temp_f8 * temp_f8)) - lbl_80217298);
    temp_f5 = (f32) (lbl_80217288 * (lbl_80217290 * temp_f8_2 * -((lbl_80217288 * (temp_f8_2 * temp_f8_2)) - lbl_80217298))) - (f32) M2C_BITWISE(f64, fn_801FF5C8((lbl_80217280 * (f32) arg0) / (f32) arg1));
    temp_f6_3 = (f32) (lbl_80217288 * (temp_f6_2 * lbl_80217290 * -((lbl_80217288 * (temp_f6_2 * temp_f6_2)) - lbl_80217298))) - lbl_802172A0;
    var_f4 = (temp_f5 + temp_f6_3) * (temp_f5 - temp_f6_3);
    if (var_f4 > lbl_802172A4) {
        temp_f3 = __frsqrte(var_f4);
        temp_f3_2 = lbl_80217290 * temp_f3 * -(((f64) var_f4 * (temp_f3 * temp_f3)) - lbl_80217298);
        temp_f3_3 = lbl_80217290 * temp_f3_2 * -(((f64) var_f4 * (temp_f3_2 * temp_f3_2)) - lbl_80217298);
        var_f4 = (f32) ((f64) var_f4 * (lbl_80217290 * temp_f3_3 * -(((f64) var_f4 * (temp_f3_3 * temp_f3_3)) - lbl_80217298)));
    } else if (var_f4 < (f32) lbl_802172A8) {
        var_f4 = lbl_80385AA8;
    } else {
        sp8 = var_f4;
        temp_r3_2 = M2C_BITWISE(s32, sp8) & 0x7F800000;
        switch (temp_r3_2) {                        /* irregular */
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
            var_f4 = lbl_80385AA8;
        }
    }
    temp_f3_4 = (temp_f5 - var_f4) / temp_f6_3;
    temp_r3 = (s16) (lbl_802172B0 * (lbl_802172B4 * temp_f3_4));
    M2C_FIELD(arg2, M2C_UNK *, 0) = temp_r3;
    M2C_FIELD(arg3, M2C_UNK *, 0) = (s16) (lbl_802172B0 * (-temp_f3_4 * temp_f3_4));
    return (u32) temp_r3;
}
