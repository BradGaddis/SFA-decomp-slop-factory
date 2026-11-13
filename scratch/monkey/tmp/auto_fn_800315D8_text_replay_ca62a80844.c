#include "types.h"

extern f32 lbl_80385AF8;
extern f32 lbl_80385B08;
extern const f32 lbl_8038734C;

u32 fn_800315D8(u32 arg0, u32 arg1, u32 arg2, u32 arg3, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6) {
    f32 temp_f4;
    f32 temp_f5;
    f32 temp_f5_2;
    f32 temp_f5_3;
    f32 temp_f6;
    f32 temp_f6_2;
    f32 temp_f6_3;
    f32 temp_f7;
    f32 temp_f7_2;
    f32 var_f1;
    f32 var_f2;
    f32 var_f2_2;
    f32 var_f3;
    f32 var_f3_2;
    f32 var_f3_3;

    var_f3 = M2C_FIELD(arg1, f32 *, 0);
    temp_f6 = M2C_FIELD(arg0, f32 *, 0);
    temp_f5 = var_f3 - temp_f6;
    temp_f7 = farg0 * lbl_80385B08;
    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
    if ((f32) fabs(temp_f5) != temp_f7) {
        goto block_2;
    }
    goto block_7;
block_2:
    var_f2 = ((temp_f5 * (f32) arg2) / lbl_80385AF8) / lbl_8038734C;
    if (!((f32) fabs(var_f2) < temp_f7)) {
        goto block_6;
    }
    if ((s32) ((u32) M2C_ERROR(/* unknown instruction: mfcr $r0 */) >> 0x1FU) == 0) {
        goto block_5;
    }
    var_f2 = -temp_f7;
    goto block_6;
block_5:
    var_f2 = temp_f7;
block_6:
    var_f3 = temp_f6 + var_f2;
block_7:
    M2C_FIELD(arg0, f32 *, 0) = var_f3;
    var_f3_2 = M2C_FIELD(arg1, f32 *, 4);
    temp_f6_2 = M2C_FIELD(arg0, f32 *, 4);
    temp_f5_2 = var_f3_2 - temp_f6_2;
    temp_f7_2 = farg0 * lbl_80385B08;
    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
    if ((f32) fabs(temp_f5_2) != temp_f7_2) {
        goto block_9;
    }
    goto block_14;
block_9:
    var_f2_2 = ((temp_f5_2 * (f32) arg2) / lbl_80385AF8) / lbl_8038734C;
    if (!((f32) fabs(var_f2_2) < temp_f7_2)) {
        goto block_13;
    }
    if ((s32) ((u32) M2C_ERROR(/* unknown instruction: mfcr $r0 */) >> 0x1FU) == 0) {
        goto block_12;
    }
    var_f2_2 = -temp_f7_2;
    goto block_13;
block_12:
    var_f2_2 = temp_f7_2;
block_13:
    var_f3_2 = temp_f6_2 + var_f2_2;
block_14:
    M2C_FIELD(arg0, f32 *, 4) = var_f3_2;
    var_f3_3 = M2C_FIELD(arg1, f32 *, 8);
    temp_f5_3 = M2C_FIELD(arg0, f32 *, 8);
    temp_f4 = var_f3_3 - temp_f5_3;
    temp_f6_3 = farg0 * lbl_80385B08;
    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
    if ((f32) fabs(temp_f4) != temp_f6_3) {
        goto block_16;
    }
    goto block_21;
block_16:
    var_f1 = ((temp_f4 * (f32) arg2) / lbl_80385AF8) / lbl_8038734C;
    if (!((f32) fabs(var_f1) < temp_f6_3)) {
        goto block_20;
    }
    if ((s32) ((u32) M2C_ERROR(/* unknown instruction: mfcr $r0 */) >> 0x1FU) == 0) {
        goto block_19;
    }
    var_f1 = -temp_f6_3;
    goto block_20;
block_19:
    var_f1 = temp_f6_3;
block_20:
    var_f3_3 = temp_f5_3 + var_f1;
block_21:
    M2C_FIELD(arg0, f32 *, 8) = var_f3_3;
    return arg0;
}