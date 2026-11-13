#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80218DA8;
__declspec(section ".data") extern M2C_UNK lbl_80218DF4;

u32 fn_801A8408(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4) {
    s32 temp_cr0_gt;
    s32 temp_r4;
    s32 temp_r4_3;
    s32 temp_r5_3;
    s32 var_ctr_2;
    u32 temp_r0_3;
    u32 temp_r30;
    u32 temp_r3;
    u32 temp_r3_2;
    u32 temp_r3_3;
    u32 temp_r4_2;
    u32 temp_r4_4;
    u32 temp_r5;
    u32 temp_r5_2;
    u32 var_ctr;
    u32 var_r5;
    u8 *temp_r4_5;
    u8 *var_r4;
    u8 temp_r0;
    u8 temp_r0_2;
    void *temp_r31;

    if (arg0 != 0) {
        goto block_2;
    }
    fn_801A8084((u32) &lbl_80218DA8);
    return -1U;
block_2:
    if ((s32) M2C_FIELD(arg0, s32 *, 0x24) < 0x10) {
        goto block_4;
    }
    return -1U;
block_4:
    if (arg1 != 0) {
        goto block_6;
    }
    fn_801A8084((u32) &lbl_80218DF4);
    return -1U;
block_6:
    temp_r4 = M2C_FIELD(arg0, s32 *, 0x1C);
    temp_r5 = temp_r4 + 0xF;
    temp_r5_2 = temp_r5 >> 0x1FU;
    temp_r4_2 = (temp_r5 << 0x1C) - temp_r5_2;
    temp_r31 = (void *) (arg0 + ((temp_r4 << 5) + 0x38));
    temp_r5_3 = M2C_FIELD((arg0 + ((((temp_r4_2 << 4) | (temp_r4_2 >> 0x1CU)) + temp_r5_2) << 5)), s32 *, 0x38);
    temp_r4_3 = (s32) ~((temp_r5_3 - 0x7FFFFFFF) | (0x7FFFFFFF - temp_r5_3)) >> 0x1F;
    temp_r30 = (temp_r5_3 + 1) & ~temp_r4_3;
    M2C_FIELD(temp_r31, u32 *, 0) = temp_r30;
    M2C_FIELD(temp_r31, u32 *, 4) = arg1;
    temp_r3 = strlen((s32) arg1, temp_r4_3);
    temp_cr0_gt = temp_r3 > 0U;
    M2C_FIELD(temp_r31, s32 *, 8) = 0;
    var_r5 = 0U;
    if (temp_cr0_gt == 0) {
        goto block_12;
    }
    temp_r4_4 = temp_r3 - 8;
    if (temp_r3 <= 8U) {
        goto block_10;
    }
    var_ctr = (u32) (temp_r4_4 + 7) >> 3U;
    if (temp_r4_4 <= 0U) {
        goto block_10;
    }
loop_9:
    temp_r4_5 = (unsigned char *) (arg1 + var_r5);
    temp_r0 = M2C_FIELD(temp_r4_5, u8 *, 0);
    var_r5 += 8;
    M2C_FIELD(temp_r31, s32 *, 8) = (s32) (M2C_FIELD(temp_r31, s32 *, 8) + temp_r0);
    M2C_FIELD(temp_r31, s32 *, 8) = (s32) (M2C_FIELD(temp_r31, s32 *, 8) + M2C_FIELD(temp_r4_5, u8 *, 1));
    M2C_FIELD(temp_r31, s32 *, 8) = (s32) (M2C_FIELD(temp_r31, s32 *, 8) + M2C_FIELD(temp_r4_5, u8 *, 2));
    M2C_FIELD(temp_r31, s32 *, 8) = (s32) (M2C_FIELD(temp_r31, s32 *, 8) + M2C_FIELD(temp_r4_5, u8 *, 3));
    M2C_FIELD(temp_r31, s32 *, 8) = (s32) (M2C_FIELD(temp_r31, s32 *, 8) + M2C_FIELD(temp_r4_5, u8 *, 4));
    M2C_FIELD(temp_r31, s32 *, 8) = (s32) (M2C_FIELD(temp_r31, s32 *, 8) + M2C_FIELD(temp_r4_5, u8 *, 5));
    M2C_FIELD(temp_r31, s32 *, 8) = (s32) (M2C_FIELD(temp_r31, s32 *, 8) + M2C_FIELD(temp_r4_5, u8 *, 6));
    M2C_FIELD(temp_r31, s32 *, 8) = (s32) (M2C_FIELD(temp_r31, s32 *, 8) + M2C_FIELD(temp_r4_5, u8 *, 7));
    var_ctr -= 1;
    if (var_ctr != 0) {
        goto loop_9;
    }
block_10:
    var_r4 = (unsigned char *) (arg1 + var_r5);
    var_ctr_2 = temp_r3 - var_r5;
    keep the source, add -opt nocse so temp_r3 is reloaded per chain {
        goto block_12;
    }
loop_11:
    temp_r0_2 = *var_r4;
    var_r4 += 1;
    M2C_FIELD(temp_r31, s32 *, 8) = (s32) (M2C_FIELD(temp_r31, s32 *, 8) + temp_r0_2);
    var_ctr_2 -= 1;
    if (var_ctr_2 != 0) {
        goto loop_11;
    }
block_12:
    M2C_FIELD(temp_r31, u32 *, 0x10) = arg3;
    M2C_FIELD(temp_r31, u32 *, 0x14) = arg4;
    M2C_FIELD(temp_r31, u32 *, 0xC) = arg2;
    M2C_FIELD(temp_r31, s32 *, 0x18) = 0;
    M2C_FIELD(temp_r31, s32 *, 0x1C) = 0;
    M2C_FIELD(arg0, s32 *, 0x24) = (s32) (M2C_FIELD(arg0, s32 *, 0x24) + 1);
    temp_r3_2 = M2C_FIELD(arg0, s32 *, 0x1C) + 1;
    temp_r3_3 = temp_r3_2 >> 0x1FU;
    temp_r0_3 = (temp_r3_2 << 0x1C) - temp_r3_3;
    M2C_FIELD(arg0, s32 *, 0x1C) = (s32) (((temp_r0_3 << 4) | (temp_r0_3 >> 0x1CU)) + temp_r3_3);
    if ((s32) M2C_FIELD(arg0, u8 *, 1) != 1) {
        goto block_14;
    }
    M2C_FIELD(arg0, u8 *, 1) = 2U;
block_14:
    return temp_r30;
}
