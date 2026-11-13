#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern f32 lbl_80385AA8;
extern const f32 lbl_8038AB70;
extern f64 lbl_8038AB78;
extern const f64 lbl_8038AB80;
extern f64 lbl_8038AB88;
extern const f32 lbl_8038AB90;

u32 fn_8015E670(f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4) {
    f32 sp8;
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f2;
    f64 temp_f1_3;
    f32 temp_f5;
    f32 var_f1;
    f32 var_f4;
    f32 temp_f3;
    f64 temp_f1_4;
    f64 temp_f1_5;
    s32 temp_r5;
    s32 var_r0;

    temp_f1_2 = *((u8 *)0);
    temp_f0 = M2C_FIELD(((u8 *)0), f32 *, 4);
    temp_f2 = M2C_FIELD(((u8 *)0), f32 *, 8);
    temp_f3 = M2C_FIELD(((u8 *)0), f32 *, 0xC);
    var_f4 = lbl_8038AB70;
    temp_f5 = (temp_f3 * temp_f3) + ((temp_f2 * temp_f2) + ((temp_f1_2 * temp_f1_2) + (temp_f0 * temp_f0)));
    if (temp_f5 != var_f4) {
        if (temp_f5 > var_f4) {
            temp_f1_3 = __frsqrte(temp_f5);
            temp_f1_4 = lbl_8038AB78 * temp_f1_3 * -(((f64) temp_f5 * (temp_f1_3 * temp_f1_3)) - lbl_8038AB80);
            temp_f1_5 = lbl_8038AB78 * temp_f1_4 * -(((f64) temp_f5 * (temp_f1_4 * temp_f1_4)) - lbl_8038AB80);
            var_f1 = (f32) ((f64) temp_f5 * (lbl_8038AB78 * temp_f1_5 * -(((f64) temp_f5 * (temp_f1_5 * temp_f1_5)) - lbl_8038AB80)));
        } else if (temp_f5 < (f32) lbl_8038AB88) {
            var_f1 = lbl_80385AA8;
        } else {
            sp8 = temp_f5;
            temp_r5 = M2C_BITWISE(s32, sp8) & 0x7F800000;
            switch (temp_r5) {                      /* irregular */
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
            } else {
                var_f1 = temp_f5;
            }
        }
        var_f4 = lbl_8038AB90 / var_f1;
    }
    temp_f1 = M2C_FIELD(((u8 *)0), f32 *, 8) * var_f4;
    *((u8 *)0) = *((u8 *)0) * var_f4;
    M2C_FIELD(((u8 *)0), f32 *, 4) = (f32) (M2C_FIELD(((u8 *)0), f32 *, 4) * var_f4);
    M2C_FIELD(((u8 *)0), f32 *, 8) = temp_f1;
    M2C_FIELD(((u8 *)0), f32 *, 0xC) = (f32) (M2C_FIELD(((u8 *)0), f32 *, 0xC) * var_f4);
    return M2C_BITWISE(u32, temp_f1);
}
