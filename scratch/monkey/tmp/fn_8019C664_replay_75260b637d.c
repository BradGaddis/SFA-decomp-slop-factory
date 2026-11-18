#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802169E8;
__declspec(section ".data") extern M2C_UNK lbl_8034C550;

u32 fn_8019C664(u32 arg0, u32 arg1, u32 arg2) {
    u8 sp34;
    u8 sp24;
    s16 sp22;
    s16 sp20;
    s16 sp1E;
    s16 sp1C;
    M2C_UNK sp18;
    M2C_UNK sp14;
    s16 sp12;
    u8 sp11;
    u8 sp10;
    s32 spC;
    s32 sp8;
    s16 temp_r10;
    s16 temp_r10_2;
    s16 temp_r11;
    s16 temp_r11_2;
    s16 temp_r12_25;
    s16 temp_r4_2;
    s16 temp_r5;
    s16 temp_r5_16;
    s16 temp_r6;
    s16 temp_r6_2;
    s16 temp_r7;
    s16 temp_r7_2;
    s16 temp_r8;
    s16 temp_r8_2;
    s16 temp_r9;
    s16 temp_r9_3;
    s16 var_r4;
    s16 var_r5;
    s16 var_r6;
    u32 temp_r0;
    u32 temp_r0_10;
    u32 temp_r0_11;
    u32 temp_r0_12;
    u32 temp_r0_13;
    u32 temp_r0_14;
    u32 temp_r0_15;
    u32 temp_r0_16;
    u32 temp_r0_17;
    u32 temp_r0_18;
    u32 temp_r0_19;
    u32 temp_r0_20;
    u32 temp_r0_21;
    u32 temp_r0_22;
    u32 temp_r0_23;
    u32 temp_r0_24;
    u32 temp_r0_25;
    u32 temp_r0_26;
    u32 temp_r0_27;
    u32 temp_r0_28;
    u32 temp_r0_29;
    u32 temp_r0_2;
    u32 temp_r0_30;
    u32 temp_r0_31;
    u32 temp_r0_3;
    u32 temp_r0_4;
    u32 temp_r0_5;
    u32 temp_r0_6;
    u32 temp_r0_7;
    u32 temp_r0_8;
    u32 temp_r0_9;
    u32 temp_r12;
    u32 temp_r12_10;
    u32 temp_r12_11;
    u32 temp_r12_12;
    u32 temp_r12_13;
    u32 temp_r12_14;
    u32 temp_r12_15;
    u32 temp_r12_16;
    u32 temp_r12_17;
    u32 temp_r12_18;
    u32 temp_r12_19;
    u32 temp_r12_20;
    u32 temp_r12_21;
    u32 temp_r12_22;
    u32 temp_r12_23;
    u32 temp_r12_24;
    u32 temp_r12_2;
    u32 temp_r12_3;
    u32 temp_r12_4;
    u32 temp_r12_5;
    u32 temp_r12_6;
    u32 temp_r12_7;
    u32 temp_r12_8;
    u32 temp_r12_9;
    u32 temp_r26;
    u32 temp_r26_10;
    u32 temp_r26_11;
    u32 temp_r26_12;
    u32 temp_r26_13;
    u32 temp_r26_14;
    u32 temp_r26_15;
    u32 temp_r26_16;
    u32 temp_r26_17;
    u32 temp_r26_2;
    u32 temp_r26_3;
    u32 temp_r26_4;
    u32 temp_r26_5;
    u32 temp_r26_6;
    u32 temp_r26_7;
    u32 temp_r26_8;
    u32 temp_r26_9;
    u32 temp_r27;
    u32 temp_r27_10;
    u32 temp_r27_11;
    u32 temp_r27_12;
    u32 temp_r27_13;
    u32 temp_r27_14;
    u32 temp_r27_15;
    u32 temp_r27_16;
    u32 temp_r27_17;
    u32 temp_r27_2;
    u32 temp_r27_3;
    u32 temp_r27_4;
    u32 temp_r27_5;
    u32 temp_r27_6;
    u32 temp_r27_7;
    u32 temp_r27_8;
    u32 temp_r27_9;
    u32 temp_r28;
    u32 temp_r28_10;
    u32 temp_r28_11;
    u32 temp_r28_12;
    u32 temp_r28_13;
    u32 temp_r28_14;
    u32 temp_r28_2;
    u32 temp_r28_3;
    u32 temp_r28_4;
    u32 temp_r28_5;
    u32 temp_r28_6;
    u32 temp_r28_7;
    u32 temp_r28_8;
    u32 temp_r28_9;
    u32 temp_r30;
    u32 temp_r4_10;
    u32 temp_r4_11;
    u32 temp_r4_12;
    u32 temp_r4_13;
    u32 temp_r4_14;
    u32 temp_r4_3;
    u32 temp_r4_4;
    u32 temp_r4_6;
    u32 temp_r4_7;
    u32 temp_r4_8;
    u32 temp_r4_9;
    u32 temp_r5_10;
    u32 temp_r5_11;
    u32 temp_r5_12;
    u32 temp_r5_13;
    u32 temp_r5_14;
    u32 temp_r5_15;
    u32 temp_r5_2;
    u32 temp_r5_3;
    u32 temp_r5_4;
    u32 temp_r5_5;
    u32 temp_r5_6;
    u32 temp_r5_7;
    u32 temp_r5_8;
    u32 temp_r5_9;
    u32 temp_r6_10;
    u32 temp_r6_11;
    u32 temp_r6_12;
    u32 temp_r6_13;
    u32 temp_r6_14;
    u32 temp_r6_15;
    u32 temp_r6_16;
    u32 temp_r6_3;
    u32 temp_r6_4;
    u32 temp_r6_5;
    u32 temp_r6_6;
    u32 temp_r6_7;
    u32 temp_r6_8;
    u32 temp_r6_9;
    u32 temp_r9_2;
    u8 *temp_r3;
    u8 *temp_r3_2;
    u8 *temp_r4;
    u8 *temp_r4_5;

    u8 *sp27;
    u8 *sp26;
    u8 *sp25;
    u8 *sp3B;
    u8 *sp3A;
    u8 *sp39;
    u8 *sp38;
    u8 *sp37;
    u8 *sp36;
    u8 *sp35;
    u8 *sp2B;
    u8 *sp2A;
    u8 *sp29;
    u8 *sp28;
    M2C_FIELD(arg0, s16 *, 2) = 1;
    sp8 = arg0 + 0x18;
    spC = arg0 + 0x10;
    if (fn_8019E0D8((void *) arg1, (s32) arg2, &sp12, arg0 + 0xC, arg0 + 0xD, arg0 + 0xF, arg0 + 0xE, arg0 + 0x14, ((s32)0), ((s32)0)) >= 0) {
        goto block_2;
    }
    return 0U;
block_2:
    if ((s8) M2C_FIELD(arg0, u8 *, 0xC) <= 4) {
        goto block_24;
    }
    if ((u32) M2C_FIELD(arg0, u32 *, 0xB4) != 0U) {
        goto block_5;
    }
    fn_8019E988((u32) ((u8 *)&lbl_802169E8 + 0x838), (u32) ((u8 *)&lbl_802169E8 + 0x858));
    return -1U;
block_5:
    M2C_FIELD(arg0, s8 *, 0xD) = 8;
    M2C_FIELD(arg0, u8 *, 0xF) = (u8) (M2C_FIELD(arg0, u8 *, 0xE) * 0xC0);
    M2C_FIELD(arg0, s32 *, 0x10) = 0x60;
    M2C_FIELD(arg0, s16 *, 0x98) = 0xA;
    M2C_FIELD(arg0, s16 *, 0x1C) = 0;
    M2C_FIELD(arg0, s16 *, 0x24) = 0;
    M2C_FIELD(arg0, s16 *, 0x26) = 0;
    M2C_FIELD(arg0, s32 *, 0x20) = 0;
    M2C_FIELD(arg0, s32 *, 0x28) = 0;
    M2C_FIELD(arg0, s32 *, 0x2C) = 0;
    M2C_FIELD(arg0, s32 *, 0x30) = 0;
    M2C_FIELD(arg0, s32 *, 0x34) = 0;
    M2C_FIELD(arg0, s32 *, 0x88) = 0;
    if (fn_8019E040((void *) arg1, (s32) arg2, &sp11, &sp10) >= 0) {
        goto block_7;
    }
    return 0U;
block_7:
    sp1C = 0;
    if (sp11 >= 4U) {
        goto block_9;
    }
    sp1E = 0;
    sp20 = 0;
    sp22 = 0;
    goto block_20;
block_9:
    if (sp10 < 0x10U) {
        goto block_13;
    }
    fn_801F7320((u32) &sp34, (u32) ((u8 *)&lbl_802169E8 + 0x830));
    if ((s32) M2C_FIELD(&lbl_8034C550, s32 *, 0) != 0) {
        goto block_12;
    }
    M2C_FIELD(&lbl_8034C550, s32 *, 0) = (s32) (M2C_FIELD(&lbl_8034C550, s32 *, 0) + 1);
block_12:
    temp_r3 = (u8 *)&lbl_802169E8 + 0x30;
    temp_r4 = temp_r3 + 0x100;
    temp_r5 = *(temp_r4 + ((s8) sp34 * 2));
    temp_r26 = M2C_FIELD(temp_r3, s16 *, 0x200) * temp_r5;
    temp_r27 = temp_r26 >> 0x1FU;
    temp_r26_2 = (temp_r26 << 0x16) - temp_r27;
    temp_r6 = *(temp_r4 + ((s8) sp35 * 2));
    temp_r26_3 = *(temp_r3 + ((((temp_r26_2 << 0xA) | (temp_r26_2 >> 0x16U)) + temp_r27) * 2)) * temp_r6;
    temp_r7 = *(temp_r4 + ((s8) sp36 * 2));
    temp_r8 = *(temp_r4 + ((s8) sp37 * 2));
    temp_r9 = *(temp_r4 + ((s8) sp38 * 2));
    temp_r10 = *(temp_r4 + ((s8) sp39 * 2));
    temp_r26_4 = temp_r26_3 >> 0x1FU;
    temp_r12 = (temp_r26_3 << 0x16) - temp_r26_4;
    temp_r11 = *(temp_r4 + ((s8) sp3A * 2));
    sp1E = 0;
    sp20 = 0;
    sp22 = 0;
    temp_r12_2 = *(temp_r3 + ((((temp_r12 << 0xA) | (temp_r12 >> 0x16U)) + temp_r26_4) * 2)) * temp_r7;
    temp_r12_3 = temp_r12_2 >> 0x1FU;
    temp_r0 = (temp_r12_2 << 0x16) - temp_r12_3;
    temp_r12_4 = *(temp_r3 + ((((temp_r0 << 0xA) | (temp_r0 >> 0x16U)) + temp_r12_3) * 2)) * temp_r8;
    temp_r12_5 = temp_r12_4 >> 0x1FU;
    temp_r0_2 = (temp_r12_4 << 0x16) - temp_r12_5;
    temp_r12_6 = *(temp_r3 + ((((temp_r0_2 << 0xA) | (temp_r0_2 >> 0x16U)) + temp_r12_5) * 2)) * temp_r9;
    temp_r12_7 = temp_r12_6 >> 0x1FU;
    temp_r0_3 = (temp_r12_6 << 0x16) - temp_r12_7;
    temp_r12_8 = *(temp_r3 + ((((temp_r0_3 << 0xA) | (temp_r0_3 >> 0x16U)) + temp_r12_7) * 2)) * temp_r10;
    temp_r12_9 = temp_r12_8 >> 0x1FU;
    temp_r0_4 = (temp_r12_8 << 0x16) - temp_r12_9;
    temp_r12_10 = *(temp_r3 + ((((temp_r0_4 << 0xA) | (temp_r0_4 >> 0x16U)) + temp_r12_9) * 2)) * temp_r11;
    temp_r12_11 = temp_r12_10 >> 0x1FU;
    temp_r0_5 = (temp_r12_10 << 0x16) - temp_r12_11;
    temp_r26_5 = M2C_FIELD(temp_r3, s16 *, 0x400) * temp_r5;
    temp_r4_2 = *(temp_r4 + ((s8) sp3B * 2));
    temp_r26_6 = temp_r26_5 >> 0x1FU;
    temp_r0_6 = (temp_r26_5 << 0x16) - temp_r26_6;
    temp_r27_2 = (s16) *(temp_r3 + ((((temp_r0_5 << 0xA) | (temp_r0_5 >> 0x16U)) + temp_r12_11) * 2)) * temp_r4_2;
    temp_r26_7 = *(temp_r3 + ((((temp_r0_6 << 0xA) | (temp_r0_6 >> 0x16U)) + temp_r26_6) * 2)) * temp_r6;
    temp_r30 = temp_r27_2 >> 0x1FU;
    temp_r27_3 = (temp_r27_2 << 0x16) - temp_r30;
    temp_r26_8 = temp_r26_7 >> 0x1FU;
    temp_r0_7 = (temp_r26_7 << 0x16) - temp_r26_8;
    temp_r27_4 = *(temp_r3 + ((((temp_r0_7 << 0xA) | (temp_r0_7 >> 0x16U)) + temp_r26_8) * 2)) * temp_r7;
    temp_r27_5 = temp_r27_4 >> 0x1FU;
    temp_r26_9 = (temp_r27_4 << 0x16) - temp_r27_5;
    temp_r27_6 = *(temp_r3 + ((((temp_r26_9 << 0xA) | (temp_r26_9 >> 0x16U)) + temp_r27_5) * 2)) * temp_r8;
    temp_r27_7 = temp_r27_6 >> 0x1FU;
    temp_r26_10 = (temp_r27_6 << 0x16) - temp_r27_7;
    temp_r27_8 = *(temp_r3 + ((((temp_r26_10 << 0xA) | (temp_r26_10 >> 0x16U)) + temp_r27_7) * 2)) * temp_r9;
    temp_r27_9 = temp_r27_8 >> 0x1FU;
    temp_r26_11 = (temp_r27_8 << 0x16) - temp_r27_9;
    temp_r27_10 = *(temp_r3 + ((((temp_r26_11 << 0xA) | (temp_r26_11 >> 0x16U)) + temp_r27_9) * 2)) * temp_r10;
    temp_r27_11 = temp_r27_10 >> 0x1FU;
    temp_r26_12 = (temp_r27_10 << 0x16) - temp_r27_11;
    temp_r27_12 = *(temp_r3 + ((((temp_r26_12 << 0xA) | (temp_r26_12 >> 0x16U)) + temp_r27_11) * 2)) * temp_r11;
    temp_r27_13 = temp_r27_12 >> 0x1FU;
    temp_r26_13 = (temp_r27_12 << 0x16) - temp_r27_13;
    temp_r27_14 = *(temp_r3 + ((((temp_r26_13 << 0xA) | (temp_r26_13 >> 0x16U)) + temp_r27_13) * 2)) * temp_r4_2;
    temp_r27_15 = temp_r27_14 >> 0x1FU;
    temp_r26_14 = (temp_r27_14 << 0x16) - temp_r27_15;
    sp1E = *(temp_r3 + ((((temp_r27_3 << 0xA) | (temp_r27_3 >> 0x16U)) + temp_r30) * 2));
    temp_r5_2 = (s16) M2C_FIELD(temp_r3, s16 *, 0x600) * temp_r5;
    sp20 = *(temp_r3 + ((((temp_r26_14 << 0xA) | (temp_r26_14 >> 0x16U)) + temp_r27_15) * 2));
    temp_r5_3 = temp_r5_2 >> 0x1FU;
    temp_r0_8 = (temp_r5_2 << 0x16) - temp_r5_3;
    temp_r5_4 = *(temp_r3 + ((((temp_r0_8 << 0xA) | (temp_r0_8 >> 0x16U)) + temp_r5_3) * 2)) * temp_r6;
    temp_r5_5 = temp_r5_4 >> 0x1FU;
    temp_r0_9 = (temp_r5_4 << 0x16) - temp_r5_5;
    temp_r5_6 = *(temp_r3 + ((((temp_r0_9 << 0xA) | (temp_r0_9 >> 0x16U)) + temp_r5_5) * 2)) * temp_r7;
    temp_r5_7 = temp_r5_6 >> 0x1FU;
    temp_r0_10 = (temp_r5_6 << 0x16) - temp_r5_7;
    temp_r5_8 = *(temp_r3 + ((((temp_r0_10 << 0xA) | (temp_r0_10 >> 0x16U)) + temp_r5_7) * 2)) * temp_r8;
    temp_r5_9 = temp_r5_8 >> 0x1FU;
    temp_r0_11 = (temp_r5_8 << 0x16) - temp_r5_9;
    temp_r5_10 = *(temp_r3 + ((((temp_r0_11 << 0xA) | (temp_r0_11 >> 0x16U)) + temp_r5_9) * 2)) * temp_r9;
    temp_r5_11 = temp_r5_10 >> 0x1FU;
    temp_r0_12 = (temp_r5_10 << 0x16) - temp_r5_11;
    temp_r5_12 = *(temp_r3 + ((((temp_r0_12 << 0xA) | (temp_r0_12 >> 0x16U)) + temp_r5_11) * 2)) * temp_r10;
    temp_r5_13 = temp_r5_12 >> 0x1FU;
    temp_r0_13 = (temp_r5_12 << 0x16) - temp_r5_13;
    temp_r5_14 = *(temp_r3 + ((((temp_r0_13 << 0xA) | (temp_r0_13 >> 0x16U)) + temp_r5_13) * 2)) * temp_r11;
    temp_r5_15 = temp_r5_14 >> 0x1FU;
    temp_r0_14 = (temp_r5_14 << 0x16) - temp_r5_15;
    temp_r4_3 = *(temp_r3 + ((((temp_r0_14 << 0xA) | (temp_r0_14 >> 0x16U)) + temp_r5_15) * 2)) * temp_r4_2;
    temp_r4_4 = temp_r4_3 >> 0x1FU;
    temp_r0_15 = (temp_r4_3 << 0x16) - temp_r4_4;
    sp22 = *(temp_r3 + ((((temp_r0_15 << 0xA) | (temp_r0_15 >> 0x16U)) + temp_r4_4) * 2));
    goto block_20;
block_13:
    if (sp10 < 8U) {
        goto block_19;
    }
    if ((s16) M2C_FIELD(arg0, s16 *, 0xA0) != 0) {
        goto block_18;
    }
    if ((s16) M2C_FIELD(arg0, s16 *, 0xA2) != 0) {
        goto block_18;
    }
    if ((s16) M2C_FIELD(arg0, s16 *, 0xA4) != 0) {
        goto block_18;
    }
    M2C_FIELD(arg0, s16 *, 0xA0) = (s16) M2C_FIELD(&lbl_8034C550, s16 *, 0x18);
    M2C_FIELD(arg0, s16 *, 0xA2) = (s16) M2C_FIELD(&lbl_8034C550, s16 *, 0x1A);
    M2C_FIELD(arg0, s16 *, 0xA4) = (s16) M2C_FIELD(&lbl_8034C550, s16 *, 0x1C);
block_18:
    sp1E = M2C_FIELD(arg0, s16 *, 0xA0);
    sp20 = M2C_FIELD(arg0, s16 *, 0xA2);
    sp22 = M2C_FIELD(arg0, s16 *, 0xA4);
    goto block_20;
block_19:
    sp1E = 0;
    sp20 = 0;
    sp22 = 0;
block_20:
    if (0 >= 0) {
        goto block_22;
    }
    return -1U;
block_22:
    if (((M2C_UNK (*)(u32, s16 *)) M2C_FIELD(&lbl_8034C550, M2C_UNK (**)(u32, s16 *), 0xC)) == NULL) {
        goto block_46;
    }
    M2C_FIELD(&lbl_8034C550, M2C_UNK (**)(u32, s16 *), 0xC)(M2C_FIELD(arg0, u32 *, 0xB4), &sp1C);
    goto block_46;
block_24:
    if (fn_8019E040((void *) arg1, (s32) arg2, &sp11, &sp10) >= 0) {
        goto block_26;
    }
    return 0U;
block_26:
    if (sp11 >= 4U) {
        goto block_28;
    }
    var_r4 = 0;
    var_r5 = 0;
    var_r6 = 0;
    goto block_39;
block_28:
    if (sp10 < 0x10U) {
        goto block_32;
    }
    fn_801F7320((u32) &sp24, (u32) ((u8 *)&lbl_802169E8 + 0x830));
    if ((s32) M2C_FIELD(&lbl_8034C550, s32 *, 0) != 0) {
        goto block_31;
    }
    M2C_FIELD(&lbl_8034C550, s32 *, 0) = (s32) (M2C_FIELD(&lbl_8034C550, s32 *, 0) + 1);
block_31:
    temp_r3_2 = (u8 *)&lbl_802169E8 + 0x30;
    temp_r4_5 = temp_r3_2 + 0x100;
    temp_r5_16 = *(temp_r4_5 + ((s8) sp24 * 2));
    temp_r12_12 = M2C_FIELD(temp_r3_2, s16 *, 0x200) * temp_r5_16;
    temp_r26_15 = temp_r12_12 >> 0x1FU;
    temp_r9_2 = (temp_r12_12 << 0x16) - temp_r26_15;
    temp_r6_2 = *(temp_r4_5 + ((s8) sp25 * 2));
    temp_r7_2 = *(temp_r4_5 + ((s8) sp26 * 2));
    temp_r12_13 = *(temp_r3_2 + ((((temp_r9_2 << 0xA) | (temp_r9_2 >> 0x16U)) + temp_r26_15) * 2)) * temp_r6_2;
    temp_r8_2 = *(temp_r4_5 + ((s8) sp27 * 2));
    temp_r9_3 = *(temp_r4_5 + ((s8) sp28 * 2));
    temp_r10_2 = *(temp_r4_5 + ((s8) sp29 * 2));
    temp_r11_2 = *(temp_r4_5 + ((s8) sp2A * 2));
    temp_r12_14 = temp_r12_13 >> 0x1FU;
    temp_r0_16 = (temp_r12_13 << 0x16) - temp_r12_14;
    temp_r12_15 = *(temp_r3_2 + ((((temp_r0_16 << 0xA) | (temp_r0_16 >> 0x16U)) + temp_r12_14) * 2)) * temp_r7_2;
    temp_r12_16 = temp_r12_15 >> 0x1FU;
    temp_r0_17 = (temp_r12_15 << 0x16) - temp_r12_16;
    temp_r12_17 = *(temp_r3_2 + ((((temp_r0_17 << 0xA) | (temp_r0_17 >> 0x16U)) + temp_r12_16) * 2)) * temp_r8_2;
    temp_r12_18 = temp_r12_17 >> 0x1FU;
    temp_r0_18 = (temp_r12_17 << 0x16) - temp_r12_18;
    temp_r12_19 = *(temp_r3_2 + ((((temp_r0_18 << 0xA) | (temp_r0_18 >> 0x16U)) + temp_r12_18) * 2)) * temp_r9_3;
    temp_r12_20 = temp_r12_19 >> 0x1FU;
    temp_r0_19 = (temp_r12_19 << 0x16) - temp_r12_20;
    temp_r12_21 = *(temp_r3_2 + ((((temp_r0_19 << 0xA) | (temp_r0_19 >> 0x16U)) + temp_r12_20) * 2)) * temp_r10_2;
    temp_r12_22 = temp_r12_21 >> 0x1FU;
    temp_r0_20 = (temp_r12_21 << 0x16) - temp_r12_22;
    temp_r12_23 = *(temp_r3_2 + ((((temp_r0_20 << 0xA) | (temp_r0_20 >> 0x16U)) + temp_r12_22) * 2)) * temp_r11_2;
    temp_r12_24 = temp_r12_23 >> 0x1FU;
    temp_r0_21 = (temp_r12_23 << 0x16) - temp_r12_24;
    temp_r28 = M2C_FIELD(temp_r3_2, s16 *, 0x400) * temp_r5_16;
    temp_r12_25 = *(temp_r4_5 + ((s8) sp2B * 2));
    temp_r4_6 = temp_r28 >> 0x1FU;
    temp_r0_22 = (temp_r28 << 0x16) - temp_r4_6;
    temp_r26_16 = (s16) *(temp_r3_2 + ((((temp_r0_21 << 0xA) | (temp_r0_21 >> 0x16U)) + temp_r12_24) * 2)) * temp_r12_25;
    temp_r4_7 = *(temp_r3_2 + ((((temp_r0_22 << 0xA) | (temp_r0_22 >> 0x16U)) + temp_r4_6) * 2)) * temp_r6_2;
    temp_r26_17 = temp_r26_16 >> 0x1FU;
    temp_r28_2 = (temp_r26_16 << 0x16) - temp_r26_17;
    temp_r4_8 = temp_r4_7 >> 0x1FU;
    temp_r0_23 = (temp_r4_7 << 0x16) - temp_r4_8;
    temp_r28_3 = *(temp_r3_2 + ((((temp_r0_23 << 0xA) | (temp_r0_23 >> 0x16U)) + temp_r4_8) * 2)) * temp_r7_2;
    temp_r28_4 = temp_r28_3 >> 0x1FU;
    temp_r4_9 = (temp_r28_3 << 0x16) - temp_r28_4;
    temp_r28_5 = *(temp_r3_2 + ((((temp_r4_9 << 0xA) | (temp_r4_9 >> 0x16U)) + temp_r28_4) * 2)) * temp_r8_2;
    temp_r28_6 = temp_r28_5 >> 0x1FU;
    temp_r4_10 = (temp_r28_5 << 0x16) - temp_r28_6;
    temp_r28_7 = *(temp_r3_2 + ((((temp_r4_10 << 0xA) | (temp_r4_10 >> 0x16U)) + temp_r28_6) * 2)) * temp_r9_3;
    temp_r28_8 = temp_r28_7 >> 0x1FU;
    temp_r4_11 = (temp_r28_7 << 0x16) - temp_r28_8;
    temp_r28_9 = *(temp_r3_2 + ((((temp_r4_11 << 0xA) | (temp_r4_11 >> 0x16U)) + temp_r28_8) * 2)) * temp_r10_2;
    temp_r28_10 = temp_r28_9 >> 0x1FU;
    temp_r4_12 = (temp_r28_9 << 0x16) - temp_r28_10;
    temp_r28_11 = *(temp_r3_2 + ((((temp_r4_12 << 0xA) | (temp_r4_12 >> 0x16U)) + temp_r28_10) * 2)) * temp_r11_2;
    temp_r28_12 = temp_r28_11 >> 0x1FU;
    temp_r4_13 = (temp_r28_11 << 0x16) - temp_r28_12;
    temp_r28_13 = *(temp_r3_2 + ((((temp_r4_13 << 0xA) | (temp_r4_13 >> 0x16U)) + temp_r28_12) * 2)) * temp_r12_25;
    temp_r28_14 = temp_r28_13 >> 0x1FU;
    temp_r4_14 = (temp_r28_13 << 0x16) - temp_r28_14;
    var_r4 = *(temp_r3_2 + ((((temp_r28_2 << 0xA) | (temp_r28_2 >> 0x16U)) + temp_r26_17) * 2));
    temp_r27_16 = (s16) M2C_FIELD(temp_r3_2, s16 *, 0x600) * temp_r5_16;
    var_r5 = *(temp_r3_2 + ((((temp_r4_14 << 0xA) | (temp_r4_14 >> 0x16U)) + temp_r28_14) * 2));
    temp_r27_17 = temp_r27_16 >> 0x1FU;
    temp_r0_24 = (temp_r27_16 << 0x16) - temp_r27_17;
    temp_r6_3 = *(temp_r3_2 + ((((temp_r0_24 << 0xA) | (temp_r0_24 >> 0x16U)) + temp_r27_17) * 2)) * temp_r6_2;
    temp_r6_4 = temp_r6_3 >> 0x1FU;
    temp_r0_25 = (temp_r6_3 << 0x16) - temp_r6_4;
    temp_r6_5 = *(temp_r3_2 + ((((temp_r0_25 << 0xA) | (temp_r0_25 >> 0x16U)) + temp_r6_4) * 2)) * temp_r7_2;
    temp_r6_6 = temp_r6_5 >> 0x1FU;
    temp_r0_26 = (temp_r6_5 << 0x16) - temp_r6_6;
    temp_r6_7 = *(temp_r3_2 + ((((temp_r0_26 << 0xA) | (temp_r0_26 >> 0x16U)) + temp_r6_6) * 2)) * temp_r8_2;
    temp_r6_8 = temp_r6_7 >> 0x1FU;
    temp_r0_27 = (temp_r6_7 << 0x16) - temp_r6_8;
    temp_r6_9 = *(temp_r3_2 + ((((temp_r0_27 << 0xA) | (temp_r0_27 >> 0x16U)) + temp_r6_8) * 2)) * temp_r9_3;
    temp_r6_10 = temp_r6_9 >> 0x1FU;
    temp_r0_28 = (temp_r6_9 << 0x16) - temp_r6_10;
    temp_r6_11 = *(temp_r3_2 + ((((temp_r0_28 << 0xA) | (temp_r0_28 >> 0x16U)) + temp_r6_10) * 2)) * temp_r10_2;
    temp_r6_12 = temp_r6_11 >> 0x1FU;
    temp_r0_29 = (temp_r6_11 << 0x16) - temp_r6_12;
    temp_r6_13 = *(temp_r3_2 + ((((temp_r0_29 << 0xA) | (temp_r0_29 >> 0x16U)) + temp_r6_12) * 2)) * temp_r11_2;
    temp_r6_14 = temp_r6_13 >> 0x1FU;
    temp_r0_30 = (temp_r6_13 << 0x16) - temp_r6_14;
    temp_r6_15 = *(temp_r3_2 + ((((temp_r0_30 << 0xA) | (temp_r0_30 >> 0x16U)) + temp_r6_14) * 2)) * temp_r12_25;
    temp_r6_16 = temp_r6_15 >> 0x1FU;
    temp_r0_31 = (temp_r6_15 << 0x16) - temp_r6_16;
    var_r6 = *(temp_r3_2 + ((((temp_r0_31 << 0xA) | (temp_r0_31 >> 0x16U)) + temp_r6_16) * 2));
    goto block_39;
block_32:
    if (sp10 < 8U) {
        goto block_38;
    }
    if ((s16) M2C_FIELD(arg0, s16 *, 0xA0) != 0) {
        goto block_37;
    }
    if ((s16) M2C_FIELD(arg0, s16 *, 0xA2) != 0) {
        goto block_37;
    }
    if ((s16) M2C_FIELD(arg0, s16 *, 0xA4) != 0) {
        goto block_37;
    }
    M2C_FIELD(arg0, s16 *, 0xA0) = (s16) M2C_FIELD(&lbl_8034C550, s16 *, 0x18);
    M2C_FIELD(arg0, s16 *, 0xA2) = (s16) M2C_FIELD(&lbl_8034C550, s16 *, 0x1A);
    M2C_FIELD(arg0, s16 *, 0xA4) = (s16) M2C_FIELD(&lbl_8034C550, s16 *, 0x1C);
block_37:
    var_r4 = M2C_FIELD(arg0, s16 *, 0xA0);
    var_r5 = M2C_FIELD(arg0, s16 *, 0xA2);
    var_r6 = M2C_FIELD(arg0, s16 *, 0xA4);
    goto block_39;
block_38:
    var_r4 = 0;
    var_r5 = 0;
    var_r6 = 0;
block_39:
    if (0 >= 0) {
        goto block_41;
    }
    return -1U;
block_41:
    fn_801A4B38(M2C_FIELD(arg0, s32 *, 8), (s32) var_r4, (s32) var_r5, (s32) var_r6);
    if (fn_8019E090((void *) arg1, (s32) arg2, arg0 + 0x1C) >= 0) {
        goto block_43;
    }
    return 0U;
block_43:
    if (fn_8019DF70((void *) arg1, (s32) arg2, &sp18, &sp14) >= 0) {
        goto block_45;
    }
    return 0U;
block_45:
    fn_801A4B90(M2C_FIELD(arg0, s32 *, 8), M2C_FIELD(arg0, s32 *, 0x14), (s32) M2C_FIELD(arg0, s16 *, 0x1C));
    fn_801A4B6C((void *) M2C_FIELD(arg0, s32 *, 8), &sp18, &sp14);
    sp8 = arg0 + 0x34;
    fn_8019DE54(arg1, arg2);
    fn_8019DCD4(arg1, arg2, arg0 + 0xC0, arg0 + 0xC4, arg0 + 0xD4, arg0 + 0xD6);
    M2C_FIELD(arg0, s16 *, 0x98) = 0;
block_46:
    M2C_FIELD(arg0, s32 *, 0x50) = (s32) (s8) M2C_FIELD(arg0, u8 *, 0xE);
    M2C_FIELD(arg0, s32 *, 0x54) = (s32) (s8) M2C_FIELD(arg0, u8 *, 0xF);
    M2C_FIELD(arg0, s32 *, 0x58) = (s32) M2C_FIELD(arg0, s32 *, 0x10);
    M2C_FIELD(arg0, s32 *, 0x5C) = (s32) M2C_FIELD(arg0, s32 *, 0x3C);
    M2C_FIELD(arg0, s32 *, 0x60) = (s32) M2C_FIELD(arg0, s32 *, 0x40);
    M2C_FIELD(arg0, s32 *, 0x64) = (s32) M2C_FIELD(arg0, s32 *, 0x44);
    M2C_FIELD(arg0, s32 *, 0x8C) = 0;
    return (u32) sp12;
}
