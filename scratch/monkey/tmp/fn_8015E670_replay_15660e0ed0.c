#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern f32 lbl_80385AA8;
extern const f32 lbl_8038AB70;
extern f64 lbl_8038AB78;
extern const f64 lbl_8038AB80;
extern f64 lbl_8038AB88;
extern const f32 lbl_8038AB90;

u32 fn_8015E670(f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, void *arg0, void *arg1) {
    f32 sp8;
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f3;
    f32 temp_f5;
    f32 var_f1;
    f32 var_f4;
    f64 temp_f1_2;
    f64 temp_f1_3;
    f64 temp_f1_4;
    s32 temp_r5;
    s32 var_r0;

    temp_f1 = M2C_FIELD(arg1, f32 *, 0);
    temp_f0 = M2C_FIELD(arg1, f32 *, 4);
    temp_f2 = M2C_FIELD(arg1, f32 *, 8);
    temp_f3 = M2C_FIELD(arg1, f32 *, 0xC);
    var_f4 = lbl_8038AB70;
    temp_f5 = (temp_f3 * temp_f3) + ((temp_f2 * temp_f2) + ((temp_f1 * temp_f1) + (temp_f0 * temp_f0)));
    if (temp_f5 == var_f4) {
        goto block_20;
    }
    if (!(temp_f5 > var_f4)) {
        goto block_3;
    }
    temp_f1_2 = __frsqrte(temp_f5);
    temp_f1_3 = lbl_8038AB78 * temp_f1_2 * -(((f64) temp_f5 * (temp_f1_2 * temp_f1_2)) - lbl_8038AB80);
    temp_f1_4 = lbl_8038AB78 * temp_f1_3 * -(((f64) temp_f5 * (temp_f1_3 * temp_f1_3)) - lbl_8038AB80);
    var_f1 = (f32) ((f64) temp_f5 * (lbl_8038AB78 * temp_f1_4 * -(((f64) temp_f5 * (temp_f1_4 * temp_f1_4)) - lbl_8038AB80)));
    goto block_19;
block_3:
    if (!(temp_f5 < (f32) lbl_8038AB88)) {
        goto block_5;
    }
    var_f1 = lbl_80385AA8;
    goto block_19;
block_5:
    sp8 = temp_f5;
    temp_r5 = (*( s32 *)(void *)&(sp8)) & 0x7F800000;
    if (temp_r5 == 0x7F800000) {
        goto block_9;
    }
    if (temp_r5 >= 0x7F800000) {
        goto block_15;
    }
    if (temp_r5 == 0) {
        goto block_12;
    }
    goto block_15;
block_9:
    if (!((*( s32 *)(void *)&(sp8)) & 0x7FFFFF)) {
        goto block_11;
    }
    var_r0 = 1;
    goto block_16;
block_11:
    var_r0 = 2;
    goto block_16;
block_12:
    if (!((*( s32 *)(void *)&(sp8)) & 0x7FFFFF)) {
        goto block_14;
    }
    var_r0 = 5;
    goto block_16;
block_14:
    var_r0 = 3;
    goto block_16;
block_15:
    var_r0 = 4;
block_16:
    if (var_r0 != 1) {
        goto block_18;
    }
    var_f1 = lbl_80385AA8;
    goto block_19;
block_18:
    var_f1 = temp_f5;
block_19:
    var_f4 = lbl_8038AB90 / var_f1;
block_20:
    M2C_FIELD(arg0, f32 *, 0) = (f32) (M2C_FIELD(arg1, f32 *, 0) * var_f4);
    M2C_FIELD(arg0, f32 *, 4) = (f32) (M2C_FIELD(arg1, f32 *, 4) * var_f4);
    M2C_FIELD(arg0, f32 *, 8) = (f32) (M2C_FIELD(arg1, f32 *, 8) * var_f4);
    M2C_FIELD(arg0, f32 *, 0xC) = (f32) (M2C_FIELD(arg1, f32 *, 0xC) * var_f4);
    return (u32) arg0;
}
