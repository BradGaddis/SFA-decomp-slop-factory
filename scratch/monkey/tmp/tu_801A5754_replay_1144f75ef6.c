#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80217B48;

u32 fn_801A5754(u32 arg0, u32 arg1, void *arg2, void *arg3, void *arg4, void *arg5, s16 arg6, s16 arg7, s16 *arg_sp8, s16 arg_spC, s16 arg_sp10) {
    s16 temp_r20;
    s16 temp_r21;
    s16 temp_r21_2;
    s16 temp_r23;
    s16 temp_r23_2;
    s16 temp_r23_3;
    s16 temp_r25;
    s16 temp_r28;
    s16 temp_r28_2;
    s16 temp_r29;
    s16 temp_r29_2;
    s16 temp_r30;
    s16 temp_r31;
    s16 temp_r31_2;
    s32 temp_ctr;
    u8 temp_r25_2;
    u8 temp_r26;
    u8 *temp_r3;
    void *temp_r5;
    void *temp_r7;
    s32 phi_r27;
    u8 *phi_r3;
    u8 *phi_r3_2;
    s16 phi_r28;
    s16 phi_r31;
    s16 phi_r29;
    s16 phi_r30;
    s16 phi_r31_2;
    u8 *phi_r5;
    s16 phi_r20;
    u8 *phi_r7;
    s16 phi_r28_2;
    s16 phi_r29_2;
    s32 phi_ctr;
    s16 phi_r28_3;
    s16 phi_r31_3;
    s16 phi_r29_3;
    s16 phi_r30_2;

    temp_r28 = M2C_FIELD(arg3, s16 *, 0);
    temp_r31 = M2C_FIELD(arg3, s16 *, 2);
    temp_r29 = M2C_FIELD(arg5, s16 *, 0);
    temp_r30 = M2C_FIELD(arg5, s16 *, 2);
    phi_r27 = 0;
    phi_r3 = (void *) arg0;
    phi_r28 = temp_r28;
    phi_r31 = temp_r31;
    phi_r29 = temp_r29;
    phi_r30 = temp_r30;
    phi_r5 = arg2;
    phi_r7 = arg4;
    phi_r28_3 = temp_r28;
    phi_r31_3 = temp_r31;
    phi_r29_3 = temp_r29;
    phi_r30_2 = temp_r30;
    goto loop_32;
block_1:
    temp_r21 = M2C_FIELD(phi_r3, s16 *, 0);
    if (!(temp_r21 & 0x8000)) {
        goto block_3;
    }
    return phi_r27 * 2;
block_3:
    temp_r23 = *arg_sp8;
    temp_r21_2 = ((temp_r21 ^ temp_r23) & 0x1FFF) + 1;
    *arg_sp8 = arg_sp10 + (temp_r23 * arg_spC);
    *arg_sp8 &= 0x7FFF;
    temp_r23_2 = M2C_FIELD(phi_r3, s16 *, 0x12);
    if (!(temp_r23_2 & 0x8000)) {
        goto block_5;
    }
    return phi_r27 * 2;
block_5:
    temp_r25 = *arg_sp8;
    temp_r23_3 = ((temp_r23_2 ^ temp_r25) & 0x1FFF) + 1;
    *arg_sp8 = arg_sp10 + (temp_r25 * arg_spC);
    *arg_sp8 &= 0x7FFF;
    phi_r3_2 = phi_r3 + 2;
    phi_ctr = 0x10;
loop_6:
    temp_r26 = M2C_FIELD(phi_r3_2, u8 *, 0);
    temp_r25_2 = M2C_FIELD(phi_r3_2, u8 *, 0x12);
    temp_r3 = phi_r3_2 + 1;
    temp_r31_2 = (((s8) temp_r26 >> 4) * temp_r21_2) + ((s32) ((arg6 * phi_r28) + (arg7 * phi_r31)) >> 0xC);
    phi_r3_2 = temp_r3;
    phi_r31 = temp_r31_2;
    phi_r31 = temp_r31_2;
    phi_r31_2 = temp_r31_2;
    phi_r31_3 = temp_r31_2;
    if (temp_r31_2 > 0x7FFF) {
        goto block_8;
    }
    if (temp_r31_2 >= -0x8000) {
        goto block_12;
    }
block_8:
    if (temp_r31_2 >= -0x8000) {
        goto block_10;
    }
    phi_r31 = -0x8000;
    phi_r31 = -0x8000;
    phi_r31_2 = -0x8000;
    phi_r31_3 = -0x8000;
    goto block_12;
block_10:
    if (temp_r31_2 <= 0x7FFF) {
        goto block_12;
    }
    phi_r31 = 0x7FFF;
    phi_r31 = 0x7FFF;
    phi_r31_2 = 0x7FFF;
    phi_r31_3 = 0x7FFF;
block_12:
    temp_r20 = (((s8) temp_r25_2 >> 4) * temp_r23_3) + ((s32) ((arg6 * phi_r29) + (arg7 * phi_r30)) >> 0xC);
    phi_r20 = temp_r20;
    if (temp_r20 > 0x7FFF) {
        goto block_14;
    }
    if (temp_r20 >= -0x8000) {
        goto block_18;
    }
block_14:
    if (temp_r20 >= -0x8000) {
        goto block_16;
    }
    phi_r20 = -0x8000;
    goto block_18;
block_16:
    if (temp_r20 <= 0x7FFF) {
        goto block_18;
    }
    phi_r20 = 0x7FFF;
block_18:
    M2C_FIELD(phi_r5, s16 *, 0) = phi_r31_2;
    M2C_FIELD(phi_r7, s16 *, 0) = phi_r20;
    temp_r28_2 = (*((u8 *)&lbl_80217B48 + (((s8) temp_r26 * 4) & 0x3C)) * temp_r21_2) + ((s32) ((arg6 * phi_r31_2) + (arg7 * phi_r28)) >> 0xC);
    phi_r28 = temp_r28_2;
    phi_r28 = temp_r28_2;
    phi_r28_2 = temp_r28_2;
    phi_r28_3 = temp_r28_2;
    if (temp_r28_2 > 0x7FFF) {
        goto block_20;
    }
    if (temp_r28_2 >= -0x8000) {
        goto block_24;
    }
block_20:
    if (temp_r28_2 >= -0x8000) {
        goto block_22;
    }
    phi_r28 = -0x8000;
    phi_r28 = -0x8000;
    phi_r28_2 = -0x8000;
    phi_r28_3 = -0x8000;
    goto block_24;
block_22:
    if (temp_r28_2 <= 0x7FFF) {
        goto block_24;
    }
    phi_r28 = 0x7FFF;
    phi_r28 = 0x7FFF;
    phi_r28_2 = 0x7FFF;
    phi_r28_3 = 0x7FFF;
block_24:
    temp_r29_2 = (*((u8 *)&lbl_80217B48 + (((s8) temp_r25_2 * 4) & 0x3C)) * temp_r23_3) + ((s32) ((arg6 * phi_r20) + (arg7 * phi_r29)) >> 0xC);
    phi_r29 = temp_r29_2;
    phi_r29 = temp_r29_2;
    phi_r29_2 = temp_r29_2;
    phi_r29_3 = temp_r29_2;
    if (temp_r29_2 > 0x7FFF) {
        goto block_26;
    }
    if (temp_r29_2 >= -0x8000) {
        goto block_30;
    }
block_26:
    if (temp_r29_2 >= -0x8000) {
        goto block_28;
    }
    phi_r29 = -0x8000;
    phi_r29 = -0x8000;
    phi_r29_2 = -0x8000;
    phi_r29_3 = -0x8000;
    goto block_30;
block_28:
    if (temp_r29_2 <= 0x7FFF) {
        goto block_30;
    }
    phi_r29 = 0x7FFF;
    phi_r29 = 0x7FFF;
    phi_r29_2 = 0x7FFF;
    phi_r29_3 = 0x7FFF;
block_30:
    M2C_FIELD(phi_r5, s16 *, 2) = phi_r28_2;
    temp_r5 = phi_r5 + 4;
    M2C_FIELD(phi_r7, s16 *, 2) = phi_r29_2;
    temp_r7 = phi_r7 + 4;
    temp_ctr = phi_ctr - 1;
    phi_r30 = phi_r20;
    phi_r30 = phi_r20;
    phi_r5 = temp_r5;
    phi_r5 = temp_r5;
    phi_r7 = temp_r7;
    phi_r7 = temp_r7;
    phi_ctr = temp_ctr;
    phi_r30_2 = phi_r20;
    if (temp_ctr != 0) {
        goto loop_6;
    }
    phi_r27 += 1;
    phi_r3 = temp_r3 + 0x12;
loop_32:
    if (phi_r27 < (s32) ((s32) ((arg1 >> 0x1FU) + arg1) >> 1)) {
        goto block_1;
    }
    M2C_FIELD(arg3, s16 *, 0) = phi_r28_3;
    M2C_FIELD(arg3, s16 *, 2) = phi_r31_3;
    M2C_FIELD(arg5, s16 *, 0) = phi_r29_3;
    M2C_FIELD(arg5, s16 *, 2) = phi_r30_2;
    return arg1;
}

u32 fn_801A59B4(u32 arg0, u32 arg1, void *arg2, void *arg3, void *arg4, void *arg5, s16 arg6, s16 arg7, s16 *arg_sp8, s16 arg_spC, s16 arg_sp10) {
    s16 temp_r12;
    s16 temp_r12_2;
    s16 temp_r21;
    s16 temp_r21_2;
    s16 temp_r21_3;
    s16 temp_r21_4;
    s16 temp_r21_5;
    s16 temp_r24;
    s16 temp_r24_2;
    s16 temp_r29;
    s16 temp_r29_2;
    s16 temp_r30;
    s16 temp_r30_2;
    s16 temp_r31;
    s32 temp_ctr;
    u16 temp_r20;
    u16 temp_r21_6;
    u8 temp_r26;
    u8 temp_r27;
    u8 *temp_r3;
    void *temp_r5;
    void *temp_r7;
    s32 phi_r28;
    u8 *phi_r3;
    u8 *phi_r3_2;
    s16 phi_r29;
    s16 phi_r12;
    s16 phi_r30;
    s16 phi_r31;
    s16 phi_r12_2;
    s16 phi_r21;
    u16 phi_r21_2;
    u8 *phi_r7;
    u8 *phi_r5;
    s16 phi_r29_2;
    s16 phi_r30_2;
    u16 phi_r20;
    s32 phi_ctr;
    s16 phi_r29_3;
    s16 phi_r12_3;
    s16 phi_r30_3;
    s16 phi_r31_2;

    temp_r29 = M2C_FIELD(arg3, s16 *, 0);
    temp_r12 = M2C_FIELD(arg3, s16 *, 2);
    temp_r30 = M2C_FIELD(arg5, s16 *, 0);
    temp_r31 = M2C_FIELD(arg5, s16 *, 2);
    phi_r28 = 0;
    phi_r3 = (void *) arg0;
    phi_r29 = temp_r29;
    phi_r12 = temp_r12;
    phi_r30 = temp_r30;
    phi_r31 = temp_r31;
    phi_r7 = arg4;
    phi_r5 = arg2;
    phi_r29_3 = temp_r29;
    phi_r12_3 = temp_r12;
    phi_r30_3 = temp_r30;
    phi_r31_2 = temp_r31;
    goto loop_44;
block_1:
    temp_r21 = M2C_FIELD(phi_r3, s16 *, 0);
    if (!(temp_r21 & 0x8000)) {
        goto block_3;
    }
    return phi_r28 * 2;
block_3:
    temp_r24 = *arg_sp8;
    temp_r21_2 = ((temp_r21 ^ temp_r24) & 0x1FFF) + 1;
    *arg_sp8 = arg_sp10 + (temp_r24 * arg_spC);
    *arg_sp8 &= 0x7FFF;
    temp_r21_3 = M2C_FIELD(phi_r3, s16 *, 0x12);
    if (!(temp_r21_3 & 0x8000)) {
        goto block_5;
    }
    return phi_r28 * 2;
block_5:
    temp_r24_2 = *arg_sp8;
    temp_r21_4 = ((temp_r21_3 ^ temp_r24_2) & 0x1FFF) + 1;
    *arg_sp8 = arg_sp10 + (temp_r24_2 * arg_spC);
    *arg_sp8 &= 0x7FFF;
    phi_r3_2 = phi_r3 + 2;
    phi_ctr = 0x10;
loop_6:
    temp_r27 = M2C_FIELD(phi_r3_2, u8 *, 0);
    temp_r26 = M2C_FIELD(phi_r3_2, u8 *, 0x12);
    temp_r3 = phi_r3_2 + 1;
    temp_r12_2 = (((s8) temp_r27 >> 4) * temp_r21_2) + ((s32) ((arg6 * phi_r29) + (arg7 * phi_r12)) >> 0xC);
    phi_r3_2 = temp_r3;
    phi_r12 = temp_r12_2;
    phi_r12 = temp_r12_2;
    phi_r12_2 = temp_r12_2;
    phi_r12_3 = temp_r12_2;
    if (temp_r12_2 > 0x7FFF) {
        goto block_8;
    }
    if (temp_r12_2 >= -0x8000) {
        goto block_12;
    }
block_8:
    if (temp_r12_2 >= -0x8000) {
        goto block_10;
    }
    phi_r12 = -0x8000;
    phi_r12 = -0x8000;
    phi_r12_2 = -0x8000;
    phi_r12_3 = -0x8000;
    goto block_12;
block_10:
    if (temp_r12_2 <= 0x7FFF) {
        goto block_12;
    }
    phi_r12 = 0x7FFF;
    phi_r12 = 0x7FFF;
    phi_r12_2 = 0x7FFF;
    phi_r12_3 = 0x7FFF;
block_12:
    temp_r21_5 = (((s8) temp_r26 >> 4) * temp_r21_4) + ((s32) ((arg6 * phi_r30) + (arg7 * phi_r31)) >> 0xC);
    phi_r21 = temp_r21_5;
    if (temp_r21_5 > 0x7FFF) {
        goto block_14;
    }
    if (temp_r21_5 >= -0x8000) {
        goto block_18;
    }
block_14:
    if (temp_r21_5 >= -0x8000) {
        goto block_16;
    }
    phi_r21 = -0x8000;
    goto block_18;
block_16:
    if (temp_r21_5 <= 0x7FFF) {
        goto block_18;
    }
    phi_r21 = 0x7FFF;
block_18:
    temp_r21_6 = ((phi_r12_2 + phi_r21) * 7) / 10;
    phi_r31 = phi_r21;
    phi_r31 = phi_r21;
    phi_r21_2 = temp_r21_6;
    phi_r31_2 = phi_r21;
    if ((s32) temp_r21_6 > 0x7FFF) {
        goto block_20;
    }
    if ((s32) temp_r21_6 >= -0x8000) {
        goto block_24;
    }
block_20:
    if ((s32) temp_r21_6 >= -0x8000) {
        goto block_22;
    }
    phi_r21_2 = -0x8000U;
    goto block_24;
block_22:
    if ((s32) temp_r21_6 <= 0x7FFF) {
        goto block_24;
    }
    phi_r21_2 = 0x7FFFU;
block_24:
    M2C_FIELD(phi_r7, u16 *, 0) = phi_r21_2;
    M2C_FIELD(phi_r5, u16 *, 0) = phi_r21_2;
    temp_r29_2 = (*((u8 *)&lbl_80217B48 + (((s8) temp_r27 * 4) & 0x3C)) * temp_r21_2) + ((s32) ((arg6 * phi_r12_2) + (arg7 * phi_r29)) >> 0xC);
    phi_r29 = temp_r29_2;
    phi_r29 = temp_r29_2;
    phi_r29_2 = temp_r29_2;
    phi_r29_3 = temp_r29_2;
    if (temp_r29_2 > 0x7FFF) {
        goto block_26;
    }
    if (temp_r29_2 >= -0x8000) {
        goto block_30;
    }
block_26:
    if (temp_r29_2 >= -0x8000) {
        goto block_28;
    }
    phi_r29 = -0x8000;
    phi_r29 = -0x8000;
    phi_r29_2 = -0x8000;
    phi_r29_3 = -0x8000;
    goto block_30;
block_28:
    if (temp_r29_2 <= 0x7FFF) {
        goto block_30;
    }
    phi_r29 = 0x7FFF;
    phi_r29 = 0x7FFF;
    phi_r29_2 = 0x7FFF;
    phi_r29_3 = 0x7FFF;
block_30:
    temp_r30_2 = (*((u8 *)&lbl_80217B48 + (((s8) temp_r26 * 4) & 0x3C)) * temp_r21_4) + ((s32) ((arg6 * phi_r21) + (arg7 * phi_r30)) >> 0xC);
    phi_r30 = temp_r30_2;
    phi_r30 = temp_r30_2;
    phi_r30_2 = temp_r30_2;
    phi_r30_3 = temp_r30_2;
    if (temp_r30_2 > 0x7FFF) {
        goto block_32;
    }
    if (temp_r30_2 >= -0x8000) {
        goto block_36;
    }
block_32:
    if (temp_r30_2 >= -0x8000) {
        goto block_34;
    }
    phi_r30 = -0x8000;
    phi_r30 = -0x8000;
    phi_r30_2 = -0x8000;
    phi_r30_3 = -0x8000;
    goto block_36;
block_34:
    if (temp_r30_2 <= 0x7FFF) {
        goto block_36;
    }
    phi_r30 = 0x7FFF;
    phi_r30 = 0x7FFF;
    phi_r30_2 = 0x7FFF;
    phi_r30_3 = 0x7FFF;
block_36:
    temp_r20 = ((phi_r29_2 + phi_r30_2) * 7) / 10;
    phi_r20 = temp_r20;
    if ((s32) temp_r20 > 0x7FFF) {
        goto block_38;
    }
    if ((s32) temp_r20 >= -0x8000) {
        goto block_42;
    }
block_38:
    if ((s32) temp_r20 >= -0x8000) {
        goto block_40;
    }
    phi_r20 = -0x8000U;
    goto block_42;
block_40:
    if ((s32) temp_r20 <= 0x7FFF) {
        goto block_42;
    }
    phi_r20 = 0x7FFFU;
block_42:
    M2C_FIELD(phi_r7, u16 *, 2) = phi_r20;
    temp_r7 = phi_r7 + 4;
    M2C_FIELD(phi_r5, u16 *, 2) = phi_r20;
    temp_r5 = phi_r5 + 4;
    temp_ctr = phi_ctr - 1;
    phi_r7 = temp_r7;
    phi_r7 = temp_r7;
    phi_r5 = temp_r5;
    phi_r5 = temp_r5;
    phi_ctr = temp_ctr;
    if (temp_ctr != 0) {
        goto loop_6;
    }
    phi_r28 += 1;
    phi_r3 = temp_r3 + 0x12;
loop_44:
    if (phi_r28 < (s32) ((s32) ((arg1 >> 0x1FU) + arg1) >> 1)) {
        goto block_1;
    }
    M2C_FIELD(arg3, s16 *, 0) = phi_r29_3;
    M2C_FIELD(arg3, s16 *, 2) = phi_r12_3;
    M2C_FIELD(arg5, s16 *, 0) = phi_r30_3;
    M2C_FIELD(arg5, s16 *, 2) = phi_r31_2;
    return arg1;
}

u32 fn_801A5CA4(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6, u32 arg7, s16 arg_sp8) {
    s16 *temp_r3;
    s16 temp_r11;
    s16 temp_r12;
    s16 temp_r12_2;
    s16 temp_r26;
    s16 temp_r27;
    s16 temp_r31;
    s16 temp_r31_2;
    s32 temp_ctr;
    u8 temp_r26_2;
    void *temp_r5;
    s32 phi_r10;
    s16 *phi_r3;
    s16 *phi_r3_2;
    s16 phi_r12;
    s16 phi_r11;
    s16 phi_r27;
    u8 *phi_r5;
    s16 phi_r12_2;
    s32 phi_ctr;
    s16 phi_r12_3;
    s16 phi_r11_2;

    temp_r12 = M2C_FIELD(arg3, s16 *, 0);
    temp_r11 = M2C_FIELD(arg3, s16 *, 2);
    phi_r10 = 0;
    phi_r3 = (s16 *) arg0;
    phi_r12 = temp_r12;
    phi_r11 = temp_r11;
    phi_r5 = (void *) arg2;
    phi_r12_3 = temp_r12;
    phi_r11_2 = temp_r11;
    goto loop_18;
block_1:
    temp_r31 = *phi_r3;
    if (!(temp_r31 & 0x8000)) {
        goto block_3;
    }
    return (u32) phi_r10;
block_3:
    temp_r26 = M2C_FIELD(arg6, M2C_UNK *, 0);
    temp_r31_2 = ((temp_r31 ^ temp_r26) & 0x1FFF) + 1;
    M2C_FIELD(arg6, M2C_UNK *, 0) = (s16) (arg_sp8 + (temp_r26 * (s16) arg7));
    M2C_FIELD(arg6, u8 ***, 0) = (unsigned char **) ((s16) (M2C_FIELD(arg6, M2C_UNK *, 0) & 0x7FFF));
    phi_r3_2 = phi_r3 + 2;
    phi_ctr = 0x10;
loop_4:
    temp_r26_2 = *phi_r3_2;
    temp_r3 = phi_r3_2 + 1;
    temp_r27 = (((s8) temp_r26_2 >> 4) * temp_r31_2) + ((s32) (((s16) arg4 * phi_r12) + ((s16) arg5 * phi_r11)) >> 0xC);
    phi_r3 = temp_r3;
    phi_r3_2 = temp_r3;
    phi_r27 = temp_r27;
    if (temp_r27 > 0x7FFF) {
        goto block_6;
    }
    if (temp_r27 >= -0x8000) {
        goto block_10;
    }
block_6:
    if (temp_r27 >= -0x8000) {
        goto block_8;
    }
    phi_r27 = -0x8000;
    goto block_10;
block_8:
    if (temp_r27 <= 0x7FFF) {
        goto block_10;
    }
    phi_r27 = 0x7FFF;
block_10:
    M2C_FIELD(phi_r5, s16 *, 0) = phi_r27;
    temp_r12_2 = (*((u8 *)&lbl_80217B48 + (((s8) temp_r26_2 * 4) & 0x3C)) * temp_r31_2) + ((s32) (((s16) arg4 * phi_r27) + ((s16) arg5 * phi_r12)) >> 0xC);
    phi_r12 = temp_r12_2;
    phi_r12 = temp_r12_2;
    phi_r12_2 = temp_r12_2;
    phi_r12_3 = temp_r12_2;
    if (temp_r12_2 > 0x7FFF) {
        goto block_12;
    }
    if (temp_r12_2 >= -0x8000) {
        goto block_16;
    }
block_12:
    if (temp_r12_2 >= -0x8000) {
        goto block_14;
    }
    phi_r12 = -0x8000;
    phi_r12 = -0x8000;
    phi_r12_2 = -0x8000;
    phi_r12_3 = -0x8000;
    goto block_16;
block_14:
    if (temp_r12_2 <= 0x7FFF) {
        goto block_16;
    }
    phi_r12 = 0x7FFF;
    phi_r12 = 0x7FFF;
    phi_r12_2 = 0x7FFF;
    phi_r12_3 = 0x7FFF;
block_16:
    M2C_FIELD(phi_r5, s16 *, 2) = phi_r12_2;
    temp_r5 = phi_r5 + 4;
    temp_ctr = phi_ctr - 1;
    phi_r11 = phi_r27;
    phi_r11 = phi_r27;
    phi_r5 = temp_r5;
    phi_r5 = temp_r5;
    phi_ctr = temp_ctr;
    phi_r11_2 = phi_r27;
    if (temp_ctr != 0) {
        goto loop_4;
    }
    phi_r10 += 1;
loop_18:
    if (phi_r10 < (s32) arg1) {
        goto block_1;
    }
    M2C_FIELD(arg3, s16 *, 0) = phi_r12_3;
    M2C_FIELD(arg3, s16 *, 2) = phi_r11_2;
    return arg1;
}
