#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_803358E8;

    extern M2C_UNK fn_80195018;
u32 fn_80195170(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4) {
    s32 temp_r0;
    s32 temp_r6;
    u32 temp_r12;
    u32 var_r4;
    void *temp_r3;
    void *temp_r5;

    var_r4 = 0;
    if (arg0 < 0) {
        goto block_2;
    }
    if ((s32) arg0 < 0x10) {
        goto block_3;
    }
block_2:
    return -1U;
block_3:
    if ((s32) arg2 == 1) {
        goto block_10;
    }
    if ((s32) arg2 >= 1) {
        goto block_7;
    }
    if ((s32) arg2 >= 0) {
        goto block_9;
    }
    goto block_12;
block_7:
    if ((s32) arg2 >= 3) {
        goto block_12;
    }
    goto block_11;
block_9:
    var_r4 = arg1;
    goto block_12;
block_10:
    var_r4 = arg1 + M2C_FIELD(((u8 *)&lbl_803358E8 + (arg0 * 0x5C)), s32 *, 0x48);
    goto block_12;
block_11:
    var_r4 = arg1 + fn_801952E4((s32) arg0);
block_12:
    temp_r6 = arg0 * 0x5C;
    temp_r5 = (u8 *)&lbl_803358E8 + temp_r6;
    temp_r0 = M2C_FIELD(temp_r5, s32 *, 0x58);
    if (temp_r0 == 4) {
        goto block_17;
    }
    if (temp_r0 >= 4) {
        goto block_23;
    }
    if (temp_r0 >= 2) {
        goto block_21;
    }
    if (temp_r0 >= 0) {
        goto block_17;
    }
    goto block_23;
block_17:
    temp_r3 = (u8 *)&lbl_803358E8 + temp_r6;
    M2C_FIELD(temp_r3, u32 *, 0x4C) = arg3;
    M2C_FIELD(temp_r3, u32 *, 0x50) = arg4;
    if ((s32) M2C_FIELD(temp_r3, s32 *, 0x54) == 1) {
        goto block_20;
    }
    M2C_FIELD(temp_r3, s32 *, 0x54) = 1;
    if (fn_8013C8CC(temp_r3, (s32) var_r4, (s32) fn_80195018, M2C_FIELD(temp_r3, s32 *, 0x40)) != 0) {
        goto block_23;
    }
    M2C_FIELD(temp_r3, s32 *, 0x54) = -1;
    return -1U;
block_20:
    return -1U;
block_21:
    M2C_FIELD(temp_r5, u32 *, 0x4C) = arg3;
    M2C_FIELD(temp_r5, u32 *, 0x50) = arg4;
    temp_r12 = M2C_FIELD(temp_r5, u32 *, 0x4C);
    if (temp_r12 == 0) {
        goto block_23;
    }
    ((M2C_UNK (*)(u32, s32, u32)) temp_r12)(arg0, M2C_FIELD(temp_r5, s32 *, 0x48), M2C_FIELD(temp_r5, u32 *, 0x50));
block_23:
    return arg0;
}
