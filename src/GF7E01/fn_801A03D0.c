#include "types.h"

extern M2C_UNK memcpy();                 /* extern */

u32 fn_801A03D0(u32 arg0) {
    volatile u32 sp20;
    volatile s32 sp1C;
    volatile u32 sp18;
    volatile s32 sp14;
    volatile u32 sp10;
    volatile s32 spC;
    volatile s8 sp8;
    s16 var_r3;
    s32 var_r29;
    u32 var_r28;
    u32 var_r30;
    u32 var_r31;
    u8 **temp_r27;
    u8 *temp_r6;
    u8 *temp_r6_2;
    u8 *temp_r6_3;
    u8 *temp_r6_4;
    u8 *temp_r6_5;
    u8 *temp_r6_6;
    u8 *temp_r7;
    u8 *temp_r7_2;
    s16 temp_r5;

    var_r29 = 0;
    var_r28 = 0;
    var_r31 = arg0;
    var_r30 = arg0;
    temp_r27 = M2C_FIELD(arg0, u8 ***, 0xC);
    goto loop_16;
block_1:
    temp_r5 = M2C_FIELD(arg0, s16 *, 0x2D0);
    var_r3 = (s16) (M2C_FIELD(var_r31, s16 *, 0x290) - 1) ^ temp_r5;
    M2C_FIELD(arg0, s16 *, 0x2D0) = (s16) (M2C_FIELD(arg0, s16 *, 0x2D4) + (temp_r5 * M2C_FIELD(arg0, s16 *, 0x2D2)));
    M2C_FIELD(arg0, s16 *, 0x2D0) = (s16) (M2C_FIELD(arg0, s16 *, 0x2D0) & 0x7FFF);
    if ((s32) M2C_FIELD(var_r30, s32 *, 0x2A8) != 0) {
        goto block_6;
    }
    if ((s32) M2C_FIELD(var_r30, s32 *, 0x2AC) != 0) {
        goto block_6;
    }
    if ((s32) M2C_FIELD(var_r30, s32 *, 0x2B0) != 0) {
        goto block_6;
    }
    if ((s32) M2C_FIELD(var_r30, s32 *, 0x2B4) != 0) {
        goto block_6;
    }
    var_r3 = 0;
block_6:
    sp8 = (u8) (var_r3 >> 8);
    temp_r7 = *temp_r27;
    M2C_FIELD(temp_r7, M2C_UNK (**)(u8 **, M2C_UNK, M2C_UNK, s32 *, u8 *), 0x18)(temp_r27, 0, 1, (s32 *) &sp1C, temp_r7);
    if ((s32) sp20 >= 1) {
        goto block_8;
    }
    temp_r6 = *temp_r27;
    M2C_FIELD(temp_r6, M2C_UNK (**)(u8 **, M2C_UNK, s32 *, u8 *), 0x1C)(temp_r27, 0, (s32 *) &sp1C, temp_r6);
    goto block_9;
block_8:
    memcpy(sp1C, (u8 *) &sp8, 1);
    temp_r6_2 = *temp_r27;
    M2C_FIELD(temp_r6_2, M2C_UNK (**)(u8 **, M2C_UNK, s32 *, u8 *), 0x20)(temp_r27, 1, (s32 *) &sp1C, temp_r6_2);
block_9:
    sp8 = (s8) var_r3;
    temp_r7_2 = *temp_r27;
    M2C_FIELD(temp_r7_2, M2C_UNK (**)(u8 **, M2C_UNK, M2C_UNK, s32 *, u8 *), 0x18)(temp_r27, 0, 1, (s32 *) &sp14, temp_r7_2);
    if (!((s32) sp18 < 1)) {
        goto block_11;
    }
    temp_r6_3 = *temp_r27;
    M2C_FIELD(temp_r6_3, M2C_UNK (**)(u8 **, M2C_UNK, s32 *, u8 *), 0x1C)(temp_r27, 0, (s32 *) &sp14, temp_r6_3);
    goto block_12;
block_11:
    memcpy(sp14, (u8 *) &sp8, 1);
    temp_r6_4 = *temp_r27;
    M2C_FIELD(temp_r6_4, M2C_UNK (**)(u8 **, M2C_UNK, s32 *, u8 *), 0x20)(temp_r27, 1, (s32 *) &sp14, temp_r6_4);
block_12:
    M2C_FIELD(*temp_r27, M2C_UNK (**)(), 0x18)(temp_r27, 0, 0x10, (s32 *) &spC);
    if (!((s32) sp10 < 0x10)) {
        goto block_14;
    }
    temp_r6_5 = *temp_r27;
    M2C_FIELD(temp_r6_5, M2C_UNK (**)(u8 **, M2C_UNK, s32 *, u8 *), 0x1C)(temp_r27, 0, (s32 *) &spC, temp_r6_5);
    goto block_15;
block_14:
    memcpy(spC, var_r30 + 0x2A8, 0x10);
    temp_r6_6 = *temp_r27;
    M2C_FIELD(temp_r6_6, M2C_UNK (**)(u8 **, M2C_UNK, s32 *, u8 *), 0x20)(temp_r27, 1, (s32 *) &spC, temp_r6_6);
block_15:
    var_r28 += 0x12;
    var_r31 += 2;
    var_r30 += 0x10;
    var_r29 += 1;
loop_16:
    if (var_r29 < (s32) M2C_FIELD(arg0, s32 *, 0x58)) {
        goto block_1;
    }
    return var_r28;
}
