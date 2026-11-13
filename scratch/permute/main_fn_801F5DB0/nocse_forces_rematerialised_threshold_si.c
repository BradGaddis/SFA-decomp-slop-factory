#include "types.h"


u32 fn_801F5DB0(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6) {
    M2C_UNK sp8;
    s32 temp_r7_2;
    s32 var_r8;
    s32 temp_r4;
    s32 temp_r11;
    s32 var_ctr_2;
    s32 var_ctr_3;
    s32 var_r10;
    s32 var_r29;
    s32 var_r7;
    s32 temp_r30;
    s32 var_r8_2;
    s8 var_r7_2;
    u32 temp_r6;
    u32 temp_r7;
    u32 var_ctr;
    u8 *var_r27;
    u8 *var_r28;
    u8 *var_r5;
    u8 temp_r8;
    u8 temp_r10;
    u8 temp_r10_2;
    u8 temp_r11_2;
    u8 temp_r11_3;
    u8 temp_r12;
    u8 temp_r31;
    u8 temp_r4_2;
    u8 temp_r4_3;
    u8 temp_r5;
    u8 *var_r5_2;
    u8 var_r30;
    u8 *temp_r0;
    u8 *var_r6;

    temp_r12 = M2C_FIELD(arg2, u8 *, 4);
    temp_r31 = M2C_FIELD(arg1, u8 *, 4);
    var_r30 = 0;
    var_r29 = temp_r31 + (temp_r12 - 1);
    var_r6 = (unsigned char *) (&sp8 + (var_r29 + 1));
    M2C_FIELD(arg0, s8 *, 0) = 0;
    temp_r0 = var_r6;
    goto loop_12;
block_1:
    var_r8 = temp_r12 - 1;
    var_r7 = (var_r29 - var_r8) - 1;
    if (var_r7 >= 0) {
        goto block_3;
    }
    var_r7 = 0;
    var_r8 = var_r29 - 1;
block_3:
    var_r10 = var_r8 + 1;
    temp_r11 = temp_r31 - var_r7;
    var_r28 = (unsigned char *) (arg1 + (var_r7 + 5));
    var_r27 = (unsigned char *) (arg2 + (var_r8 + 5));
    if (var_r10 <= temp_r11) {
        goto block_5;
    }
    var_r10 = temp_r11;
block_5:
    var_r8_2 = var_r10;
    if (var_r10 <= 0) {
        goto block_11;
    }
    temp_r7 = (u32) var_r10 >> 3U;
    var_ctr = temp_r7;
    if (temp_r7 == 0) {
        goto block_9;
    }
loop_7:
    temp_r30 = var_r30 + (M2C_FIELD(var_r28, u8 *, 0) * M2C_FIELD(var_r27, u8 *, 0)) + (M2C_FIELD(var_r28, u8 *, 1) * M2C_FIELD(var_r27, u8 *, -1)) + (M2C_FIELD(var_r28, u8 *, 2) * M2C_FIELD(var_r27, u8 *, -2)) + (M2C_FIELD(var_r28, u8 *, 3) * M2C_FIELD(var_r27, u8 *, -3)) + (M2C_FIELD(var_r28, u8 *, 4) * M2C_FIELD(var_r27, u8 *, -4)) + (M2C_FIELD(var_r28, u8 *, 5) * M2C_FIELD(var_r27, u8 *, -5));
    temp_r7_2 = M2C_FIELD(var_r28, u8 *, 6) * M2C_FIELD(var_r27, u8 *, -6);
    temp_r11_2 = M2C_FIELD(var_r28, u8 *, 7);
    temp_r10 = M2C_FIELD(var_r27, u8 *, -7);
    var_r28 += 8;
    var_r27 -= 8;
    var_r30 = temp_r30 + temp_r7_2 + (temp_r11_2 * temp_r10);
    var_ctr -= 1;
    if (var_ctr != 0) {
        goto loop_7;
    }
    var_r8_2 &= 7;
    if (var_r8_2 == 0) {
        goto block_11;
    }
block_9:
    var_ctr_2 = var_r8_2;
loop_10:
    temp_r11_3 = *var_r28;
    var_r28 += 1;
    temp_r10_2 = *var_r27;
    var_r27 -= 1;
    var_r30 += temp_r11_3 * temp_r10_2;
    var_ctr_2 -= 1;
    if (var_ctr_2 != 0) {
        goto loop_10;
    }
block_11:
    var_r29 -= 1;
    temp_r8 = var_r30 % 10;
    var_r30 /= 0xA;
    var_r6 -= 1;
    M2C_FIELD(var_r6, u8 *, -1) = temp_r8;
loop_12:
    if (var_r29 > 0) {
        goto block_1;
    }
    M2C_FIELD(arg0, s16 *, 2) = (s16) (M2C_FIELD(arg1, s16 *, 2) + M2C_FIELD(arg2, s16 *, 2));
    if (var_r30 == 0) {
        goto block_15;
    }
    var_r6 -= 1;
    M2C_FIELD(var_r6, u8 *, -1) = var_r30;
    M2C_FIELD(arg0, s16 *, 2) = (s16) (M2C_FIELD(arg0, s16 *, 2) + 1);
block_15:
    var_r7_2 = 0;
    goto loop_17;
block_16:
    temp_r5 = M2C_FIELD(var_r6, u8 *, 0);
    temp_r4 = var_r7_2 + 5;
    var_r7_2 += 1;
    var_r6 += 1;
    M2C_FIELD(arg0 + temp_r4, M2C_UNK *, 0) = temp_r5;
loop_17:
    if (var_r7_2 >= 0x24) {
        goto block_19;
    }
    if (var_r6 < temp_r0) {
        goto block_16;
    }
block_19:
    M2C_FIELD(arg0, s8 *, 4) = var_r7_2;
    if (var_r6 >= temp_r0) {
        goto block_32;
    }
    temp_r4_2 = M2C_FIELD(var_r6, u8 *, 0);
    if (temp_r4_2 < 5U) {
        goto block_32;
    }
    if (temp_r4_2 != 5) {
        goto block_26;
    }
    var_r5 = var_r6 + 1;
    var_ctr_3 = temp_r0 - var_r5;
    if (var_r5 >= temp_r0) {
        goto block_25;
    }
loop_23:
    if ((u8) *var_r5 != 0) {
        goto block_26;
    }
    var_r5 += 1;
    var_ctr_3 -= 1;
    if (var_ctr_3 != 0) {
        goto loop_23;
    }
block_25:
    if (!(M2C_FIELD(var_r6, u8 *, -1) & 1)) {
        goto block_32;
    }
block_26:
    temp_r6 = arg0 + 5;
    var_r5_2 = (unsigned char *) (temp_r6 + ((u8) M2C_FIELD(arg0, s8 *, 4) - 1));
loop_27:
    temp_r4_3 = *var_r5_2;
    keep the source, add -opt nocse so 9U is reloaded per chain {
        goto block_29;
    }
    *var_r5_2 = temp_r4_3 + 1;
    return arg0;
block_29:
    if ((u32) var_r5_2 != temp_r6) {
        goto block_31;
    }
    *var_r5_2 = 1;
    M2C_FIELD(arg0, s16 *, 2) = (s16) (M2C_FIELD(arg0, s16 *, 2) + 1);
    return arg0;
block_31:
    *var_r5_2 = 0;
    var_r5_2 -= 1;
    goto loop_27;
block_32:
    return arg0;
}
