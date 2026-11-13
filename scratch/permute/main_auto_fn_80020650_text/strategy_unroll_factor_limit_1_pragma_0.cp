#pragma ppc_unroll_factor_limit 1
#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

extern "C" const f32 lbl_80385AA8;
extern "C" const f32 lbl_80386F20;
extern "C" f64 lbl_80386F28;
extern "C" const f64 lbl_80386F30;

extern "C" f32 fn_80020650(void * __restrict arg0, void * __restrict arg1) {
    void *self = arg0;
    f32 sp8;
    f32 temp_f1;
    f32 temp_f2_2;
    f32 temp_f3;
    f32 var_f1;
    f64 temp_f2;
    f64 temp_f2_3;
    f64 temp_f2_4;
    s32 temp_r3;
    s32 var_r0;

    temp_f1 = M2C_FIELD(arg1, f32 *, 4) - M2C_FIELD(self, f32 *, 4);
    temp_f3 = M2C_FIELD(arg1, f32 *, 0) - M2C_FIELD(self, f32 *, 0);
    temp_f2_2 = M2C_FIELD(arg1, f32 *, 8) - M2C_FIELD(self, f32 *, 8);
    var_f1 = (temp_f2_2 * temp_f2_2) + ((temp_f3 * temp_f3) + (temp_f1 * temp_f1));
    if (!(var_f1 > lbl_80386F20)) {
        goto block_2;
    }
    temp_f2_3 = __frsqrte(var_f1);
    temp_f2_4 = lbl_80386F28 * temp_f2_3 * -(((f64) var_f1 * (temp_f2_3 * temp_f2_3)) - lbl_80386F30);
    temp_f2 = lbl_80386F28 * temp_f2_4 * -(((f64) var_f1 * (temp_f2_4 * temp_f2_4)) - lbl_80386F30);
    return (f32) ((f64) var_f1 * (lbl_80386F28 * temp_f2 * -(((f64) var_f1 * (temp_f2 * temp_f2)) - lbl_80386F30)));
block_2:
    if (!(var_f1 < lbl_80386F20)) {
        goto block_4;
    }
    return lbl_80385AA8;
block_4:
    sp8 = var_f1;
    temp_r3 = (*( s32 *)(void *)&(sp8)) & 0x7F800000;
    if (temp_r3 == 0x7F800000) {
        goto block_8;
    }
    if (temp_r3 >= 0x7F800000) {
        goto block_14;
    }
    if (temp_r3 == 0) {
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
block_17:
    return var_f1;
}
