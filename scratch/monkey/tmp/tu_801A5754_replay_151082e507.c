#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80217B48;

u32 fn_801A5754(u32 arg0, u32 arg1, void *arg2, void *arg3, void *arg4, void *arg5, s16 arg6, s16 arg7, s16 *arg_sp8, s16 arg_spC, s16 arg_sp10) {
    s16 temp_r21;
    s16 temp_r21_2;
    s16 temp_r23;
    s16 temp_r23_2;
    s16 temp_r23_3;
    s16 temp_r25;
    s16 var_r20;
    s16 var_r28;
    s16 var_r29;
    s16 var_r30;
    s16 var_r31;
    s32 var_ctr;
    s32 var_r27;
    u32 *var_r3;
    u8 temp_r25_2;
    u8 temp_r26;
    u8 *var_r3_2;
    u8 *var_r5;
    u8 *var_r7;

    var_r3 = (unsigned int *)(arg0);
    var_r5 = arg2;
    var_r7 = arg4;
    var_r27 = 0;
    var_r28 = M2C_FIELD(arg3, s16 *, 0);
    var_r31 = M2C_FIELD(arg3, s16 *, 2);
    var_r29 = M2C_FIELD(arg5, s16 *, 0);
    var_r30 = M2C_FIELD(arg5, s16 *, 2);
    goto loop_32;
block_1:
    temp_r21 = M2C_FIELD(var_r3, s16 *, 0);
    if (!(temp_r21 & 0x8000)) {
        goto block_3;
    }
    return var_r27 * 2;
block_3:
    temp_r23 = *arg_sp8;
    temp_r21_2 = ((temp_r21 ^ temp_r23) & 0x1FFF) + 1;
    *arg_sp8 = arg_sp10 + (temp_r23 * arg_spC);
    *arg_sp8 &= 0x7FFF;
    temp_r23_2 = M2C_FIELD(var_r3, s16 *, 0x12);
    if (!(temp_r23_2 & 0x8000)) {
        goto block_5;
    }
    return var_r27 * 2;
block_5:
    temp_r25 = *arg_sp8;
    temp_r23_3 = ((temp_r23_2 ^ temp_r25) & 0x1FFF) + 1;
    *arg_sp8 = arg_sp10 + (temp_r25 * arg_spC);
    *arg_sp8 &= 0x7FFF;
    var_ctr = 0x10;
    var_r3_2 = (unsigned char *)(var_r3 + 2);
loop_6:
    temp_r26 = M2C_FIELD(var_r3_2, u8 *, 0);
    temp_r25_2 = M2C_FIELD(var_r3_2, u8 *, 0x12);
    var_r3_2 += 1;
    var_r31 = (((s8) temp_r26 >> 4) * temp_r21_2) + ((s32) ((arg6 * var_r28) + (arg7 * var_r31)) >> 0xC);
    if (var_r31 > 0x7FFF) {
        goto block_8;
    }
    if (var_r31 >= -0x8000) {
        goto block_12;
    }
block_8:
    if (var_r31 >= -0x8000) {
        goto block_10;
    }
    var_r31 = -0x8000;
    goto block_12;
block_10:
    if (var_r31 <= 0x7FFF) {
        goto block_12;
    }
    var_r31 = 0x7FFF;
block_12:
    var_r20 = (((s8) temp_r25_2 >> 4) * temp_r23_3) + ((s32) ((arg6 * var_r29) + (arg7 * var_r30)) >> 0xC);
    if (var_r20 > 0x7FFF) {
        goto block_14;
    }
    if (var_r20 >= -0x8000) {
        goto block_18;
    }
block_14:
    if (var_r20 >= -0x8000) {
        goto block_16;
    }
    var_r20 = -0x8000;
    goto block_18;
block_16:
    if (var_r20 <= 0x7FFF) {
        goto block_18;
    }
    var_r20 = 0x7FFF;
block_18:
    M2C_FIELD(var_r5, s16 *, 0) = var_r31;
    M2C_FIELD(var_r7, s16 *, 0) = var_r20;
    var_r28 = (*((u8 *)&lbl_80217B48 + (((s8) temp_r26 * 4) & 0x3C)) * temp_r21_2) + ((s32) ((arg6 * var_r31) + (arg7 * var_r28)) >> 0xC);
    if (var_r28 > 0x7FFF) {
        goto block_20;
    }
    if (var_r28 >= -0x8000) {
        goto block_24;
    }
block_20:
    if (var_r28 >= -0x8000) {
        goto block_22;
    }
    var_r28 = -0x8000;
    goto block_24;
block_22:
    if (var_r28 <= 0x7FFF) {
        goto block_24;
    }
    var_r28 = 0x7FFF;
block_24:
    var_r29 = (*((u8 *)&lbl_80217B48 + (((s8) temp_r25_2 * 4) & 0x3C)) * temp_r23_3) + ((s32) ((arg6 * var_r20) + (arg7 * var_r29)) >> 0xC);
    if (var_r29 > 0x7FFF) {
        goto block_26;
    }
    if (var_r29 >= -0x8000) {
        goto block_30;
    }
block_26:
    if (var_r29 >= -0x8000) {
        goto block_28;
    }
    var_r29 = -0x8000;
    goto block_30;
block_28:
    if (var_r29 <= 0x7FFF) {
        goto block_30;
    }
    var_r29 = 0x7FFF;
block_30:
    M2C_FIELD(var_r5, s16 *, 2) = var_r28;
    var_r30 = var_r20;
    var_r5 += 4;
    M2C_FIELD(var_r7, s16 *, 2) = var_r29;
    var_r7 += 4;
    var_ctr -= 1;
    if (var_ctr != 0) {
        goto loop_6;
    }
    var_r3 = (unsigned int *)((u32) (var_r3_2 + 0x12));
    var_r27 += 1;
loop_32:
    if (var_r27 < (s32) ((s32) ((arg1 >> 0x1FU) + arg1) >> 1)) {
        goto block_1;
    }
    M2C_FIELD(arg3, s16 *, 0) = var_r28;
    M2C_FIELD(arg3, s16 *, 2) = var_r31;
    M2C_FIELD(arg5, s16 *, 0) = var_r29;
    M2C_FIELD(arg5, s16 *, 2) = var_r30;
    return arg1;
}

u32 fn_801A59B4(u32 arg0, u32 arg1, void *arg2, void *arg3, void *arg4, void *arg5, s16 arg6, s16 arg7, s16 *arg_sp8, s16 arg_spC, s16 arg_sp10) {
    s16 temp_r21;
    s16 temp_r21_2;
    s16 temp_r21_3;
    s16 temp_r21_4;
    s16 temp_r24;
    s16 temp_r24_2;
    s16 var_r12;
    s16 var_r21;
    s16 var_r29;
    s16 var_r30;
    s16 var_r31;
    s32 var_ctr;
    s32 var_r28;
    u16 var_r20;
    u16 var_r21_2;
    u32 var_r3;
    u8 temp_r26;
    u8 temp_r27;
    u8 *var_r3_2;
    u8 *var_r5;
    u8 *var_r7;

    var_r3 = arg0;
    var_r5 = arg2;
    var_r7 = arg4;
    var_r28 = 0;
    var_r29 = M2C_FIELD(arg3, s16 *, 0);
    var_r12 = M2C_FIELD(arg3, s16 *, 2);
    var_r30 = M2C_FIELD(arg5, s16 *, 0);
    var_r31 = M2C_FIELD(arg5, s16 *, 2);
    goto loop_44;
block_1:
    temp_r21 = M2C_FIELD(var_r3, s16 *, 0);
    if (!(temp_r21 & 0x8000)) {
        goto block_3;
    }
    return var_r28 * 2;
block_3:
    temp_r24 = *arg_sp8;
    temp_r21_2 = ((temp_r21 ^ temp_r24) & 0x1FFF) + 1;
    *arg_sp8 = arg_sp10 + (temp_r24 * arg_spC);
    *arg_sp8 &= 0x7FFF;
    temp_r21_3 = M2C_FIELD(var_r3, s16 *, 0x12);
    if (!(temp_r21_3 & 0x8000)) {
        goto block_5;
    }
    return var_r28 * 2;
block_5:
    temp_r24_2 = *arg_sp8;
    temp_r21_4 = ((temp_r21_3 ^ temp_r24_2) & 0x1FFF) + 1;
    *arg_sp8 = arg_sp10 + (temp_r24_2 * arg_spC);
    *arg_sp8 &= 0x7FFF;
    var_ctr = 0x10;
    var_r3_2 = (unsigned char *)(var_r3 + 2);
loop_6:
    temp_r27 = M2C_FIELD(var_r3_2, u8 *, 0);
    temp_r26 = M2C_FIELD(var_r3_2, u8 *, 0x12);
    var_r3_2 += 1;
    var_r12 = (((s8) temp_r27 >> 4) * temp_r21_2) + ((s32) ((arg6 * var_r29) + (arg7 * var_r12)) >> 0xC);
    if (var_r12 > 0x7FFF) {
        goto block_8;
    }
    if (var_r12 >= -0x8000) {
        goto block_12;
    }
block_8:
    if (var_r12 >= -0x8000) {
        goto block_10;
    }
    var_r12 = -0x8000;
    goto block_12;
block_10:
    if (var_r12 <= 0x7FFF) {
        goto block_12;
    }
    var_r12 = 0x7FFF;
block_12:
    var_r21 = (((s8) temp_r26 >> 4) * temp_r21_4) + ((s32) ((arg6 * var_r30) + (arg7 * var_r31)) >> 0xC);
    if (var_r21 > 0x7FFF) {
        goto block_14;
    }
    if (var_r21 >= -0x8000) {
        goto block_18;
    }
block_14:
    if (var_r21 >= -0x8000) {
        goto block_16;
    }
    var_r21 = -0x8000;
    goto block_18;
block_16:
    if (var_r21 <= 0x7FFF) {
        goto block_18;
    }
    var_r21 = 0x7FFF;
block_18:
    var_r31 = var_r21;
    var_r21_2 = ((var_r12 + var_r21) * 7) / 10;
    if ((s32) var_r21_2 > 0x7FFF) {
        goto block_20;
    }
    if ((s32) var_r21_2 >= -0x8000) {
        goto block_24;
    }
block_20:
    if ((s32) var_r21_2 >= -0x8000) {
        goto block_22;
    }
    var_r21_2 = -0x8000U;
    goto block_24;
block_22:
    if ((s32) var_r21_2 <= 0x7FFF) {
        goto block_24;
    }
    var_r21_2 = 0x7FFF;
block_24:
    M2C_FIELD(var_r7, u16 *, 0) = var_r21_2;
    M2C_FIELD(var_r5, u16 *, 0) = var_r21_2;
    var_r29 = (*((u8 *)&lbl_80217B48 + (((s8) temp_r27 * 4) & 0x3C)) * temp_r21_2) + ((s32) ((arg6 * var_r12) + (arg7 * var_r29)) >> 0xC);
    if (var_r29 > 0x7FFF) {
        goto block_26;
    }
    if (var_r29 >= -0x8000) {
        goto block_30;
    }
block_26:
    if (var_r29 >= -0x8000) {
        goto block_28;
    }
    var_r29 = -0x8000;
    goto block_30;
block_28:
    if (var_r29 <= 0x7FFF) {
        goto block_30;
    }
    var_r29 = 0x7FFF;
block_30:
    var_r30 = (*((u8 *)&lbl_80217B48 + (((s8) temp_r26 * 4) & 0x3C)) * temp_r21_4) + ((s32) ((arg6 * var_r31) + (arg7 * var_r30)) >> 0xC);
    if (var_r30 > 0x7FFF) {
        goto block_32;
    }
    if (var_r30 >= -0x8000) {
        goto block_36;
    }
block_32:
    if (var_r30 >= -0x8000) {
        goto block_34;
    }
    var_r30 = -0x8000;
    goto block_36;
block_34:
    if (var_r30 <= 0x7FFF) {
        goto block_36;
    }
    var_r30 = 0x7FFF;
block_36:
    var_r20 = ((var_r29 + var_r30) * 7) / 10;
    if ((s32) var_r20 > 0x7FFF) {
        goto block_38;
    }
    if ((s32) var_r20 >= -0x8000) {
        goto block_42;
    }
block_38:
    if ((s32) var_r20 >= -0x8000) {
        goto block_40;
    }
    var_r20 = -0x8000U;
    goto block_42;
block_40:
    if ((s32) var_r20 <= 0x7FFF) {
        goto block_42;
    }
    var_r20 = 0x7FFF;
block_42:
    M2C_FIELD(var_r7, u16 *, 2) = var_r20;
    var_r7 += 4;
    M2C_FIELD(var_r5, u16 *, 2) = var_r20;
    var_r5 += 4;
    var_ctr -= 1;
    if (var_ctr != 0) {
        goto loop_6;
    }
    var_r3 = (u32) (var_r3_2 + 0x12);
    var_r28 += 1;
loop_44:
    if (var_r28 < (s32) ((s32) ((arg1 >> 0x1FU) + arg1) >> 1)) {
        goto block_1;
    }
    M2C_FIELD(arg3, s16 *, 0) = var_r29;
    M2C_FIELD(arg3, s16 *, 2) = var_r12;
    M2C_FIELD(arg5, s16 *, 0) = var_r30;
    M2C_FIELD(arg5, s16 *, 2) = var_r31;
    return arg1;
}

u32 fn_801A5CA4(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6, u32 arg7, s16 arg_sp8) {
    s16 temp_r26;
    s16 temp_r31;
    s16 temp_r31_2;
    s16 var_r11;
    s16 var_r12;
    s16 var_r27;
    s32 var_ctr;
    s32 var_r10;
    u32 var_r3;
    u32 var_r5;
    u8 temp_r26_2;

    var_r3 = arg0;
    var_r5 = arg2;
    var_r10 = 0;
    var_r12 = M2C_FIELD(arg3, s16 *, 0);
    var_r11 = M2C_FIELD(arg3, s16 *, 2);
    goto loop_18;
block_1:
    temp_r31 = M2C_FIELD(var_r3, M2C_UNK *, 0);
    if (!(temp_r31 & 0x8000)) {
        goto block_3;
    }
    return (u32) var_r10;
block_3:
    temp_r26 = M2C_FIELD(arg6, M2C_UNK *, 0);
    temp_r31_2 = ((temp_r31 ^ temp_r26) & 0x1FFF) + 1;
    M2C_FIELD(arg6, M2C_UNK *, 0) = (s16) (arg_sp8 + (temp_r26 * (s16) arg7));
    M2C_FIELD(arg6, u8 ***, 0) = (unsigned char **) ((s16) (M2C_FIELD(arg6, M2C_UNK *, 0) & 0x7FFF));
    var_ctr = 0x10;
    var_r3 += 2;
loop_4:
    temp_r26_2 = M2C_FIELD(var_r3, M2C_UNK *, 0);
    var_r3 += 1;
    var_r27 = (((s8) temp_r26_2 >> 4) * temp_r31_2) + ((s32) (((s16) arg4 * var_r12) + ((s16) arg5 * var_r11)) >> 0xC);
    if (var_r27 > 0x7FFF) {
        goto block_6;
    }
    if (var_r27 >= -0x8000) {
        goto block_10;
    }
block_6:
    if (var_r27 >= -0x8000) {
        goto block_8;
    }
    var_r27 = -0x8000;
    goto block_10;
block_8:
    if (var_r27 <= 0x7FFF) {
        goto block_10;
    }
    var_r27 = 0x7FFF;
block_10:
    M2C_FIELD(var_r5, s16 *, 0) = var_r27;
    var_r12 = (*((u8 *)&lbl_80217B48 + (((s8) temp_r26_2 * 4) & 0x3C)) * temp_r31_2) + ((s32) (((s16) arg4 * var_r27) + ((s16) arg5 * var_r12)) >> 0xC);
    if (var_r12 > 0x7FFF) {
        goto block_12;
    }
    if (var_r12 >= -0x8000) {
        goto block_16;
    }
block_12:
    if (var_r12 >= -0x8000) {
        goto block_14;
    }
    var_r12 = -0x8000;
    goto block_16;
block_14:
    if (var_r12 <= 0x7FFF) {
        goto block_16;
    }
    var_r12 = 0x7FFF;
block_16:
    M2C_FIELD(var_r5, s16 *, 2) = var_r12;
    var_r11 = var_r27;
    var_r5 += 4;
    var_ctr -= 1;
    if (var_ctr != 0) {
        goto loop_4;
    }
    var_r10 += 1;
loop_18:
    if (var_r10 < (s32) arg1) {
        goto block_1;
    }
    M2C_FIELD(arg3, s16 *, 0) = var_r12;
    M2C_FIELD(arg3, s16 *, 2) = var_r11;
    return arg1;
}
