#include "types.h"


u32 fn_801B6330(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6) {
    M2C_UNK sp8;
    s32 temp_r0;
    s32 temp_r7_2;
    s32 temp_r9;
    s32 var_r7;
    s32 var_r7_2;
    s32 var_r7_3;
    s32 var_r9;
    u32 var_r10;
    u32 var_r3;
    u32 var_r6;
    u32 var_r8;
    u32 var_r8_2;
    void *temp_r3;
    void *temp_r6;
    void *temp_r6_2;
    void *temp_r7;

    M2C_FIELD(arg0, s32 *, 0x1334) = 2;
    M2C_FIELD(arg0, s32 *, 0x200) = (s32) (M2C_FIELD(arg0, s32 *, 0x200) + 1);
    temp_r7 = (void *) (M2C_FIELD(arg1, M2C_UNK *, 0));
    M2C_FIELD(temp_r7, M2C_UNK (**)(u32, M2C_UNK, M2C_UNK, s32, void *), 0x18)(arg1, 1, 0x7FFFFFFF, arg0 + 0x1308, temp_r7);
    temp_r0 = M2C_FIELD(arg0, s32 *, 0x1308);
    temp_r9 = temp_r0 & 0xFFFFFFFC;
    var_r3 = M2C_FIELD(temp_r9, u32 *, 4);
    temp_r7_2 = (temp_r0 - temp_r9) * 8;
    if (temp_r7_2 == 0) {
        goto block_2;
    }
    var_r3 <<= temp_r7_2;
block_2:
    var_r6 = M2C_FIELD(temp_r9, u32 *, 8);
    var_r9 = temp_r9 + 0xC;
    if (temp_r7_2 < 7) {
        goto block_7;
    }
    var_r7 = temp_r7_2 - 7;
    if (var_r7 == 0) {
        goto block_5;
    }
    var_r10 = (u32) (var_r3 | (var_r6 >> (0x19 - var_r7))) >> 7U;
    var_r8 = var_r6 << var_r7;
    goto block_6;
block_5:
    var_r10 = var_r3 >> 7U;
    *((s32 *) &var_r8) = var_r6;
block_6:
    var_r6 = M2C_FIELD(var_r9, u32 *, 0);
    var_r9 += 4;
    goto block_8;
block_7:
    var_r10 = var_r3 >> 7U;
    var_r8 = var_r3 << 0x19;
    var_r7 = temp_r7_2 + 0x19;
block_8:
    M2C_FIELD(arg0, s32 *, 0x1FC) = (s32) (var_r10 & 0x3F);
    M2C_FIELD(arg0, s32 *, 0x1F8) = (s32) ((var_r10 >> 6U) & 0x3F);
    M2C_FIELD(arg0, s32 *, 0x1F4) = (s32) ((var_r10 >> 0xDU) & 0x3F);
    M2C_FIELD(arg0, s32 *, 0x1F0) = (s32) ((var_r10 >> 0x13U) & 0x1F);
    M2C_FIELD(arg0, u32 *, 0x1EC) = (u32) (var_r10 >> 0x18U);
    M2C_FIELD(arg0, u32 *, 0x2B4) = (u32) (var_r8 >> 0x1FU);
    if (var_r7 != 0x1F) {
        goto block_10;
    }
    var_r8_2 = var_r6;
    var_r7_2 = 0;
    var_r9 += 4;
    goto block_11;
block_10:
    var_r8_2 = var_r8 * 2;
    var_r7_2 = var_r7 + 1;
block_11:
    M2C_FIELD(arg0, u32 *, 0x2B8) = (u32) (var_r8_2 >> 0x1FU);
    if (var_r7_2 != 0x1F) {
        goto block_13;
    }
    var_r7_3 = 0;
    var_r9 += 4;
    goto block_14;
block_13:
    var_r7_3 = var_r7_2 + 1;
block_14:
    temp_r3 = (void *) (arg0 + 0x1308);
    fn_801AA83C(temp_r3, ((var_r9 + ((s32) (var_r7_3 + 7) >> 3)) - 8) - M2C_FIELD(arg0, s32 *, 0x1308), temp_r3, &sp8);
    temp_r6 = (void *) (M2C_FIELD(arg1, M2C_UNK *, 0));
    M2C_FIELD(temp_r6, M2C_UNK (**)(u32, M2C_UNK, s32, void *), 0x20)(arg1, 0, arg0 + 0x1308, temp_r6);
    temp_r6_2 = (void *) (M2C_FIELD(arg1, M2C_UNK *, 0));
    M2C_FIELD(temp_r6_2, M2C_UNK (**)(u32, M2C_UNK, M2C_UNK *, void *), 0x1C)(arg1, 1, &sp8, temp_r6_2);
    return 0U;
}
