#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_803358E8;

u32 fn_80194BD4(u32 arg0, u32 arg1, u32 arg2) {
    s32 temp_cr0_lt;
    s32 temp_r0;
    s32 temp_r31;
    u32 var_r29;
    void *temp_r3;
    void *temp_r3_2;
    void *temp_r4;

    var_r29 = 0;
    if ((s32) arg0 < 0) {
        goto block_2;
    }
    if ((s32) arg0 < 0x10) {
        goto block_3;
    }
block_2:
    return -1U;
block_3:
    temp_r31 = arg0 * 0x5C;
    temp_r4 = (u8 *)&lbl_803358E8 + temp_r31;
    if ((s32) M2C_FIELD(temp_r4, s32 *, 0x3C) != -1) {
        goto block_5;
    }
    return -1U;
block_5:
    if ((s32) arg2 == 1) {
        goto block_12;
    }
    if ((s32) arg2 >= 1) {
        goto block_9;
    }
    if ((s32) arg2 >= 0) {
        goto block_11;
    }
    goto block_14;
block_9:
    if ((s32) arg2 >= 3) {
        goto block_14;
    }
    goto block_13;
block_11:
    var_r29 = arg1;
    goto block_14;
block_12:
    var_r29 = arg1 + M2C_FIELD(temp_r4, s32 *, 0x48);
    goto block_14;
block_13:
    var_r29 = arg1 + fn_801952E4((s32) arg0);
block_14:
    temp_r3_2 = (u8 *)&lbl_803358E8 + temp_r31;
    temp_r0 = M2C_FIELD(temp_r3_2, s32 *, 0x58);
    if (temp_r0 >= 2) {
        goto block_21;
    }
    if (temp_r0 >= 0) {
        goto block_17;
    }
    goto block_21;
block_17:
    if ((s32) M2C_FIELD(temp_r3_2, s32 *, 0x54) == 1) {
        goto block_20;
    }
    M2C_FIELD(temp_r3_2, s32 *, 0x54) = 1;
    temp_cr0_lt = fn_8013C994((u32) temp_r3_2, var_r29, M2C_FIELD(temp_r3_2, u32 *, 0x40)) < 0;
    M2C_FIELD(temp_r3_2, s32 *, 0x54) = 0;
    if (temp_cr0_lt == 0) {
        goto block_21;
    }
    return -1U;
block_20:
    return -1U;
block_21:
    temp_r3 = (u8 *)&temp_r31 + lbl_803358E8;
    M2C_FIELD(temp_r3, u32 *, 0x48) = var_r29;
    return M2C_FIELD(temp_r3, u32 *, 0x48);
}
