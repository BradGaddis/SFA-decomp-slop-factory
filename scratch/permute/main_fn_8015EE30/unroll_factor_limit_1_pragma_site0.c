#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern f32 lbl_80385AA8;
extern const f32 lbl_8038AB98;
extern f64 lbl_8038ABA0;
extern const f64 lbl_8038ABA8;
extern f64 lbl_8038ABB0;
extern const f32 lbl_8038ABB8;

u32 fn_8015EE30(f32 farg0, f32 farg1, f32 farg2, f32 farg3) {
    f32 sp8;
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f3;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 var_f1;
    f64 temp_f1_3;
    f64 temp_f1_4;
    f64 temp_f1_5;
    s32 temp_r5;
    s32 var_r0;

    temp_f1_2 = *((u8 *)0);
    temp_f0 = M2C_FIELD(((u8 *)0), f32 *, 4);
    temp_f3 = M2C_FIELD(((u8 *)0), f32 *, 8);
    temp_f4 = (temp_f3 * temp_f3) + ((temp_f1_2 * temp_f1_2) + (temp_f0 * temp_f0));
    if (!(temp_f4 > lbl_8038AB98)) {
        goto block_2;
    }
    temp_f1_3 = __frsqrte(temp_f4);
    temp_f1_4 = lbl_8038ABA0 * temp_f1_3 * -(((f64) temp_f4 * (temp_f1_3 * temp_f1_3)) - lbl_8038ABA8);
    temp_f1_5 = lbl_8038ABA0 * temp_f1_4 * -(((f64) temp_f4 * (temp_f1_4 * temp_f1_4)) - lbl_8038ABA8);
    var_f1 = (f32) ((f64) temp_f4 * (lbl_8038ABA0 * temp_f1_5 * -(((f64) temp_f4 * (temp_f1_5 * temp_f1_5)) - lbl_8038ABA8)));
    goto block_18;
block_2:
    if (!(temp_f4 < (f32) lbl_8038ABB0)) {
        goto block_4;
    }
    var_f1 = lbl_80385AA8;
    goto block_18;
block_4:
    sp8 = temp_f4;
    temp_r5 = (*( s32 *)(void *)&(sp8)) & 0x7F800000;
    if (temp_r5 == 0x7F800000) {
        goto block_8;
    }
    if (temp_r5 >= 0x7F800000) {
        goto block_14;
    }
    if (temp_r5 == 0) {
        goto block_11;
    }
    goto block_14;
block_8:
    if (!((*( s32 *)(void *)&(sp8)) & 0x7FFFFF)) {
        goto block_10;
    }
    var_r0 = 1;
    goto block_15;
block_10:
    var_r0 = 2;
    goto block_15;
block_11:
    if (!((*( s32 *)(void *)&(sp8)) & 0x7FFFFF)) {
        goto block_13;
    }
    var_r0 = 5;
    goto block_15;
block_13:
    var_r0 = 3;
    goto block_15;
block_14:
    var_r0 = 4;
block_15:
    if (var_r0 != 1) {
        goto block_17;
    }
    var_f1 = lbl_80385AA8;
    goto block_18;
block_17:
    var_f1 = temp_f4;
block_18:
    temp_f4_2 = lbl_8038ABB8 / var_f1;
    temp_f1 = M2C_FIELD(((u8 *)0), f32 *, 8) * temp_f4_2;
    *((u8 *)0) = *((u8 *)0) * temp_f4_2;
    M2C_FIELD(((u8 *)0), f32 *, 4) = (f32) (M2C_FIELD(((u8 *)0), f32 *, 4) * temp_f4_2);
    M2C_FIELD(((u8 *)0), f32 *, 8) = temp_f1;
    M2C_FIELD(((u8 *)0), f32 *, 0xC) = (f32) (M2C_FIELD(((u8 *)0), f32 *, 0xC) * temp_f4_2);
    return (*( u32 *)(void *)&(temp_f1));
}
