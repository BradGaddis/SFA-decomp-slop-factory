#pragma ppc_unroll_factor_limit 1
#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern const M2C_UNK lbl_80388A80;

s32 fn_8009F84C(void *arg0) {
    s32 temp_r4;
    s32 temp_r4_2;
    s32 var_r4;
    s32 var_r5;
    u8 *temp_r6;
    u8 *var_r3;

    var_r3 = arg0;
    if ((s8) M2C_FIELD(var_r3, u8 *, 0) == (s8) M2C_FIELD(&lbl_80388A80, u8 *, 0)) {
        goto block_2;
    }
    return 0;
block_2:
    temp_r6 = (u8 *)&lbl_80388A80 + 1;
    if ((s8) M2C_FIELD(var_r3, u8 *, 1) == (s8) M2C_FIELD(&lbl_80388A80, u8 *, 1)) {
        goto block_4;
    }
    return 0;
block_4:
    if ((s8) M2C_FIELD(var_r3, u8 *, 2) == (s8) M2C_FIELD(temp_r6, u8 *, 1)) {
        goto block_6;
    }
    return 0;
block_6:
    if ((s8) M2C_FIELD((var_r3 + 2), u8 *, 1) == (s8) M2C_FIELD((temp_r6 + 1), u8 *, 1)) {
        goto block_8;
    }
    return 0;
block_8:
    var_r5 = 0;
    goto loop_14;
block_9:
    if ((u32) (temp_r4 + 0x10000) != 0xFFFF) {
        goto block_13;
    }
    temp_r4_2 = M2C_FIELD(var_r3, s32 *, 8);
    var_r4 = var_r5 + temp_r4_2;
    if ((u32) (temp_r4_2 + 0x10000) != 0xFFFF) {
        goto block_12;
    }
    var_r4 = var_r5 + 1;
block_12:
    *((s32 *) &var_r5) = var_r4;
    var_r3 += 0x20;
    goto loop_14;
block_13:
    var_r3 += temp_r4;
    var_r5 += 1;
loop_14:
    temp_r4 = M2C_FIELD(var_r3, s32 *, 4);
    if (temp_r4 != 0) {
        goto block_9;
    }
    return var_r5;
}

s32 fn_8009F928(void *arg0) {
    s32 temp_r4;
    s32 var_r6;
    u8 *temp_r5;
    u8 *var_r3;

    var_r3 = arg0;
    if ((s8) M2C_FIELD(var_r3, u8 *, 0) == (s8) M2C_FIELD(&lbl_80388A80, u8 *, 0)) {
        goto block_2;
    }
    return 0;
block_2:
    temp_r5 = (u8 *)&lbl_80388A80 + 1;
    if ((s8) M2C_FIELD(var_r3, u8 *, 1) == (s8) M2C_FIELD(&lbl_80388A80, u8 *, 1)) {
        goto block_4;
    }
    return 0;
block_4:
    if ((s8) M2C_FIELD(var_r3, u8 *, 2) == (s8) M2C_FIELD(temp_r5, u8 *, 1)) {
        goto block_6;
    }
    return 0;
block_6:
    if ((s8) M2C_FIELD(var_r3, u8 *, 3) == (s8) M2C_FIELD((temp_r5 + 1), u8 *, 1)) {
        goto block_8;
    }
    return 0;
block_8:
    var_r6 = 0;
    goto loop_14;
block_9:
    if ((u32) (temp_r4 + 0x10000) != 0xFFFF) {
        goto block_13;
    }
    if ((u32) (M2C_FIELD(var_r3, s32 *, 8) + 0x10000) != 0xFFFF) {
        goto block_12;
    }
block_12:
    var_r6 += 0x20;
    var_r3 += 0x20;
    goto loop_14;
block_13:
    var_r6 += temp_r4;
    var_r3 += temp_r4;
loop_14:
    temp_r4 = M2C_FIELD(var_r3, s32 *, 4);
    if (temp_r4 != 0) {
        goto block_9;
    }
    return var_r6 + 0x20;
}
