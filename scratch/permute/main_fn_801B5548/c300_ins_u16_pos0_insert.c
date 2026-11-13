#include "types.h"


u32 fn_801B5548(u32 arg0, u32 arg1) {
    u16 s0;
    M2C_UNK sp8;
    s32 temp_r0;
    s32 temp_r28;
    s32 temp_r29;
    s32 temp_r4_2;
    s32 var_r29;
    s32 var_r29_2;
    u32 *var_r28;
    u32 temp_r4;
    u32 var_r30;
    u32 var_r31;
    u32 var_r31_2;
    u8 temp_r3_2;
    u8 var_r0;
    u8 *temp_r3;
    void *temp_r3_3;
    void *temp_r6;
    void *temp_r6_2;

    M2C_FIELD(M2C_FIELD(arg1, M2C_UNK *, 0), M2C_UNK (**)(u32, M2C_UNK, M2C_UNK, s32), 0x18)(arg1, 1, 0x7FFFFFFF, arg0 + 0x1308);
    temp_r0 = M2C_FIELD(arg0, s32 *, 0x1308);
    temp_r28 = temp_r0 & 0xFFFFFFFC;
    temp_r29 = (temp_r0 - temp_r28) * 8;
    temp_r4 = M2C_FIELD(temp_r28, u32 *, 4);
    temp_r3_2 = M2C_FIELD(temp_r28, s32 *, 0) << temp_r29;
    if (temp_r29 == 0) {
        goto block_2;
    }
    var_r31 = temp_r4 << temp_r29;
    var_r0 = temp_r3_2 | (temp_r4 >> (0x20 - temp_r29));
    goto block_3;
block_2:
    var_r0 = temp_r3_2;
    var_r31 = temp_r4;
block_3:
    temp_r4_2 = var_r0 - 1;
    var_r30 = M2C_FIELD(temp_r28, u32 *, 8);
    var_r28 = (unsigned int *) (temp_r28 + 0xC);
    M2C_FIELD(arg0, s32 *, 0x334) = (s32) ((temp_r4_2 * M2C_FIELD(arg0, s32 *, 0x1D8)) - 1);
    M2C_FIELD(arg0, s32 *, 0x338) = temp_r4_2;
    M2C_FIELD(arg0, s32 *, 0x33C) = -1;
    if (temp_r29 < 0x1B) {
        goto block_8;
    }
    var_r29 = temp_r29 - 0x1B;
    if (var_r29 == 0) {
        goto block_6;
    }
    M2C_FIELD(arg0, u32 *, 0x2E8) = (u32) ((u32) (var_r31 | (var_r30 >> (5 - var_r29))) >> 0x1BU);
    var_r31_2 = var_r30 << var_r29;
    goto block_7;
block_6:
    var_r31_2 = var_r30;
    M2C_FIELD(arg0, u32 *, 0x2E8) = (u32) (var_r31 >> 0x1BU);
block_7:
    var_r30 = M2C_FIELD(temp_r28, u32 *, 0xC);
    var_r28 += 4;
    goto block_9;
block_8:
    var_r31_2 = var_r31 << 5;
    M2C_FIELD(arg0, u32 *, 0x2E8) = (u32) (var_r31 >> 0x1BU);
    var_r29 = temp_r29 + 5;
block_9:
    fn_801B3C60(arg0 + 0x2EC);
    fn_801B3C60(arg0 + 0x310);
    fn_801B3C4C((void *) arg0);
loop_10:
    if ((var_r31_2 >> 0x1FU) != 0) {
        goto block_13;
    }
    var_r29_2 = var_r29 + 1;
    if (var_r29_2 < 0x20) {
        goto block_18;
    }
    var_r29_2 -= 0x20;
    var_r28 += 4;
    goto block_18;
block_13:
    var_r29 += 9;
    if (var_r29 < 0x20) {
        goto block_15;
    }
    var_r29 -= 0x20;
    var_r31_2 = var_r30 << var_r29;
    var_r30 = *var_r28;
    var_r28 += 4;
    goto block_16;
block_15:
    var_r31_2 <<= 9;
block_16:
    temp_r3 = (unsigned char *) (var_r28 + ((s32) (var_r29 + 7) >> 3));
    if ((s32) M2C_FIELD(arg0, s32 *, 0x130C) > (s32) ((temp_r3 - 8) - M2C_FIELD(arg0, s32 *, 0x1308))) {
        goto loop_10;
    }
    return (u32) temp_r3;
block_18:
    temp_r3_3 = (void *) (arg0 + 0x1308);
    M2C_FIELD(arg0, s32 *, 0x1310) = (s32) (var_r29_2 & 7);
    fn_801AA83C(temp_r3_3, ((var_r28 + ((s32) ((var_r29_2 - M2C_FIELD(arg0, s32 *, 0x1310)) + 7) >> 3)) - 8) - M2C_FIELD(arg0, s32 *, 0x1308), temp_r3_3, &sp8);
    temp_r6 = (void *) (M2C_FIELD(arg1, M2C_UNK *, 0));
    M2C_FIELD(temp_r6, M2C_UNK (**)(u32, M2C_UNK, s32, void *), 0x20)(arg1, 0, arg0 + 0x1308, temp_r6);
    temp_r6_2 = (void *) (M2C_FIELD(arg1, M2C_UNK *, 0));
    M2C_FIELD(temp_r6_2, M2C_UNK (**)(u32, M2C_UNK, M2C_UNK *, void *), 0x1C)(arg1, 1, &sp8, temp_r6_2);
    return M2C_FIELD(arg0, u32 (**)(u32, u32), 0x2C0)(arg0, arg1);
}
