#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern f32 lbl_80385AA8;
extern const f32 lbl_8038AB70;
extern f64 lbl_8038AB78;
extern const f64 lbl_8038AB80;
extern f64 lbl_8038AB88;

u32 fn_8015ECE4(f32 farg0, f32 farg1, f32 farg2, f32 farg3) {
    f32 sp8;
    f32 temp_f0;
    f32 temp_f1_2;
    f32 temp_f3;
    f32 temp_f4;
    f64 temp_f1;
    f64 temp_f1_3;
    f64 temp_f1_4;
    s32 temp_r3;
    s32 var_r0;

    temp_f1_2 = *((u8 *)0);
    temp_f0 = M2C_FIELD(((u8 *)0), f32 *, 4);
    temp_f3 = M2C_FIELD(((u8 *)0), f32 *, 8);
    temp_f4 = (temp_f3 * temp_f3) + ((temp_f1_2 * temp_f1_2) + (temp_f0 * temp_f0));
    if (temp_f4 > lbl_8038AB70) {
        temp_f1_3 = __frsqrte(temp_f4);
        temp_f1_4 = lbl_8038AB78 * temp_f1_3 * -(((f64) temp_f4 * (temp_f1_3 * temp_f1_3)) - lbl_8038AB80);
        temp_f1 = lbl_8038AB78 * temp_f1_4 * -(((f64) temp_f4 * (temp_f1_4 * temp_f1_4)) - lbl_8038AB80);
        return M2C_BITWISE(u32, (f32) ((f64) temp_f4 * (lbl_8038AB78 * temp_f1 * -(((f64) temp_f4 * (temp_f1 * temp_f1)) - lbl_8038AB80))));
    }
    if (temp_f4 < (f32) lbl_8038AB88) {
        return M2C_BITWISE(u32, lbl_80385AA8);
    }
    sp8 = temp_f4;
    temp_r3 = M2C_BITWISE(s32, sp8) & 0x7F800000;
    if (temp_r3 != 0x7F800000) {
        if (temp_r3 < 0x7F800000) {
            if (temp_r3 != 0) {
                goto block_14;
            }
            if (M2C_BITWISE(s32, sp8) & 0x7FFFFF) {
                var_r0 = 5;
            } else {
                var_r0 = 3;
            }
        } else {
block_14:
            var_r0 = 4;
        }
    } else if (M2C_BITWISE(s32, sp8) & 0x7FFFFF) {
        var_r0 = 1;
    } else {
        var_r0 = 2;
    }
    if (var_r0 == 1) {
        return M2C_BITWISE(u32, lbl_80385AA8);
    }
    return M2C_BITWISE(u32, temp_f4);
}
