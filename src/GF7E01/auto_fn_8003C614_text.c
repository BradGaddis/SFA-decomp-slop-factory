#include "types.h"

__declspec(section ".data") extern f32 lbl_80385AA8;
extern const f32 lbl_803874C0;
extern const f64 lbl_803874C8;
extern const f64 lbl_803874D0;
extern u32 fn_8015F1BC(f32, f32);
extern f32 fn_8015ECE4(void *);

void fn_8003C614(u32 arg0, u32 arg1) {
    f32 sp8;
    f32 temp_f1;
    f32 temp_f2;
    f32 var_f2;
    f64 temp_f1_2;
    f64 temp_f1_3;
    f64 temp_f1_4;
    s32 temp_r3;
    s32 var_r0;
    u32 temp_ret_2;

    M2C_FIELD(arg0, u32 *, 0) = fn_8015F1BC(M2C_FIELD(arg1, f32 *, 0), M2C_FIELD(arg1, f32 *, 8));
    temp_f2 = M2C_FIELD(arg1, f32 *, 0);
    temp_f1 = M2C_FIELD(arg1, f32 *, 8);
    temp_f2 = temp_f2 * temp_f2;
    temp_f1 = temp_f1 * temp_f1;
    var_f2 = temp_f2 + temp_f1;
    if (var_f2 > lbl_803874C0) {
        temp_f1_2 = __frsqrte(var_f2);
        temp_f1_3 = lbl_803874C8 * temp_f1_2 * -(((f64) var_f2 * (temp_f1_2 * temp_f1_2)) - lbl_803874D0);
        temp_f1_4 = lbl_803874C8 * temp_f1_3 * -(((f64) var_f2 * (temp_f1_3 * temp_f1_3)) - lbl_803874D0);
        var_f2 = (f32) ((f64) var_f2 * (lbl_803874C8 * temp_f1_4 * -(((f64) var_f2 * (temp_f1_4 * temp_f1_4)) - lbl_803874D0)));
    } else if (var_f2 < lbl_803874C0) {
        var_f2 = lbl_80385AA8;
    } else {
        sp8 = var_f2;
        temp_r3 = *((s32 *) &sp8) & 0x7F800000;
        switch (temp_r3) {                          /* irregular */
        case 0x7F800000:
            if (*((s32 *) &sp8) & 0x7FFFFF) {
                var_r0 = 1;
            } else {
                var_r0 = 2;
            }
            break;
        case 0x0:
            if (*((s32 *) &sp8) & 0x7FFFFF) {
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
            var_f2 = lbl_80385AA8;
        }
    }
    temp_ret_2 = fn_8015F1BC(M2C_FIELD(arg1, f32 *, 4), var_f2);
    M2C_FIELD(arg0, u32 *, 4) = temp_ret_2;
    M2C_FIELD(arg0, f32 *, 8) = fn_8015ECE4((void *) arg1);
}
