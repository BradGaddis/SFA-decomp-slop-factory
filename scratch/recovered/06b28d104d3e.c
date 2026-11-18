#include "types.h"

extern u8 *lbl_80386450;

void fn_11_31560(void) {
    s32 *var_r3;
    s32 *var_r4;
    s32 *var_r4_2;
    s32 *var_r5_2;
    s32 *var_r6_2;
    s32 *var_r6_4;
    s32 temp_r0_10;
    s32 temp_r0_17;
    s32 temp_r0_18;
    s32 temp_r0_19;
    s32 temp_r0_20;
    s32 temp_r0_21;
    s32 temp_r0_7;
    s32 temp_r0_8;
    s32 temp_r0_9;
    s32 var_ctr;
    s32 var_ctr_2;
    s32 var_ctr_3;
    s32 var_ctr_4;
    s32 var_ctr_5;
    s32 var_r3_2;
    s32 var_r4_3;
    s32 var_r6;
    s32 var_r8;
    s32 var_r8_2;
    u32 temp_r0;
    u32 temp_r0_11;
    u32 temp_r0_12;
    u32 temp_r0_13;
    u32 temp_r0_14;
    u32 temp_r0_15;
    u32 temp_r0_16;
    u32 temp_r0_2;
    u32 temp_r0_3;
    u32 temp_r0_4;
    u32 temp_r0_5;
    u32 temp_r0_6;
    u8 temp_r3_2;
    void *temp_r3;
    void *temp_r4;
    void *temp_r5;
    void *temp_r5_10;
    void *temp_r5_11;
    void *temp_r5_12;
    void *temp_r5_13;
    void *temp_r5_14;
    void *temp_r5_15;
    void *temp_r5_16;
    void *temp_r5_2;
    void *temp_r5_3;
    void *temp_r5_4;
    void *temp_r5_5;
    void *temp_r5_6;
    void *temp_r5_7;
    void *temp_r5_8;
    void *temp_r5_9;
    u8 *var_r5;
    u8 *var_r6_3;
    void *var_r7;
    void *var_r7_2;

    if ((void *) lbl_80386450 == NULL) {
        goto block_91;
    }
    if ((u32) M2C_FIELD(lbl_80386450, u32 *, 0) != 0U) {
        goto block_3;
    }
    var_r5 = lbl_80386450;
    goto block_18;
block_3:
    var_r5 = lbl_80386450 + 0x18;
    if ((u32) M2C_FIELD(lbl_80386450, u32 *, 0x18) != 0U) {
        goto block_5;
    }
    goto block_18;
block_5:
    temp_r0 = M2C_FIELD(var_r5, u32 *, 0x18);
    var_r5 += 0x18;
    if (temp_r0 != 0U) {
        goto block_7;
    }
    goto block_18;
block_7:
    temp_r0_2 = M2C_FIELD(var_r5, u32 *, 0x18);
    var_r5 += 0x18;
    if (temp_r0_2 != 0U) {
        goto block_9;
    }
    goto block_18;
block_9:
    temp_r0_3 = M2C_FIELD(var_r5, u32 *, 0x18);
    var_r5 += 0x18;
    if (temp_r0_3 != 0U) {
        goto block_11;
    }
    goto block_18;
block_11:
    temp_r0_4 = M2C_FIELD(var_r5, u32 *, 0x18);
    var_r5 += 0x18;
    if (temp_r0_4 != 0U) {
        goto block_13;
    }
    goto block_18;
block_13:
    temp_r0_5 = M2C_FIELD(var_r5, u32 *, 0x18);
    var_r5 += 0x18;
    if (temp_r0_5 != 0U) {
        goto block_15;
    }
    goto block_18;
block_15:
    temp_r0_6 = M2C_FIELD(var_r5, u32 *, 0x18);
    var_r5 += 0x18;
    if (temp_r0_6 != 0U) {
        goto block_17;
    }
    goto block_18;
block_17:
    var_r5 = NULL;
block_18:
    var_r7 = NULL;
    if ((u32) M2C_FIELD(lbl_80386450, u32 *, 0) != 0U) {
        goto block_20;
    }
    var_r7 = M2C_FIELD(lbl_80386450, void **, 4);
    goto block_34;
block_20:
    if ((u32) M2C_FIELD(lbl_80386450, u32 *, 0x18) != 0U) {
        goto block_22;
    }
    var_r7 = M2C_FIELD(lbl_80386450, void **, 0x1C);
    goto block_34;
block_22:
    temp_r3 = lbl_80386450 + 0x30;
    if ((u32) M2C_FIELD(lbl_80386450, u32 *, 0x30) != 0U) {
        goto block_24;
    }
    var_r7 = M2C_FIELD(temp_r3, void **, 4);
    goto block_34;
block_24:
    if ((u32) M2C_FIELD(temp_r3, u32 *, 0x18) != 0U) {
        goto block_26;
    }
    var_r7 = M2C_FIELD(temp_r3, void **, 0x1C);
    goto block_34;
block_26:
    if ((u32) M2C_FIELD(temp_r3, u32 *, 0x30) != 0U) {
        goto block_28;
    }
    var_r7 = M2C_FIELD(temp_r3, void **, 0x34);
    goto block_34;
block_28:
    if ((u32) M2C_FIELD(temp_r3, u32 *, 0x48) != 0U) {
        goto block_30;
    }
    var_r7 = M2C_FIELD(temp_r3, void **, 0x4C);
    goto block_34;
block_30:
    if ((u32) M2C_FIELD(temp_r3, u32 *, 0x60) != 0U) {
        goto block_32;
    }
    var_r7 = M2C_FIELD(temp_r3, void **, 0x64);
    goto block_34;
block_32:
    if ((u32) M2C_FIELD(temp_r3, u32 *, 0x78) != 0U) {
        goto block_34;
    }
    var_r7 = M2C_FIELD(temp_r3, void **, 0x7C);
block_34:
    if (var_r7 == NULL) {
        goto block_44;
    }
    var_r3 = M2C_FIELD(var_r5, s32 **, 8);
    temp_r0_7 = M2C_FIELD(var_r7, s32 *, 4) * 0xC;
    var_r4 = M2C_FIELD(var_r5, s32 **, 0xC);
    var_r6 = temp_r0_7 / 4;
    if (var_r6 <= 0) {
        goto block_41;
    }
    temp_r0_8 = temp_r0_7 / 32;
    var_ctr = temp_r0_8;
    if (temp_r0_8 == 0) {
        goto block_39;
    }
loop_37:
    M2C_FIELD(var_r3, s32 *, 0) = M2C_FIELD(var_r4, s32 *, 0);
    M2C_FIELD(var_r3, s32 *, 4) = (s32) M2C_FIELD(var_r4, s32 *, 4);
    M2C_FIELD(var_r3, s32 *, 8) = (s32) M2C_FIELD(var_r4, s32 *, 8);
    M2C_FIELD(var_r3, s32 *, 0xC) = (s32) M2C_FIELD(var_r4, s32 *, 0xC);
    M2C_FIELD(var_r3, s32 *, 0x10) = (s32) M2C_FIELD(var_r4, s32 *, 0x10);
    M2C_FIELD(var_r3, s32 *, 0x14) = (s32) M2C_FIELD(var_r4, s32 *, 0x14);
    M2C_FIELD(var_r3, s32 *, 0x18) = (s32) M2C_FIELD(var_r4, s32 *, 0x18);
    temp_r0_9 = M2C_FIELD(var_r4, s32 *, 0x1C);
    var_r4 += 0x20;
    M2C_FIELD(var_r3, s32 *, 0x1C) = temp_r0_9;
    var_r3 += 0x20;
    var_ctr -= 1;
    if (var_ctr != 0) {
        goto loop_37;
    }
    var_r6 &= 7;
    if (var_r6 == 0) {
        goto block_41;
    }
block_39:
    var_ctr_2 = var_r6;
loop_40:
    temp_r0_10 = *var_r4;
    var_r4 += 4;
    *var_r3 = temp_r0_10;
    var_r3 += 4;
    var_ctr_2 -= 1;
    if (var_ctr_2 != 0) {
        goto loop_40;
    }
block_41:
    var_r8 = 0;
    var_r6_2 = M2C_FIELD(var_r5, s32 **, 8);
    goto loop_43;
block_42:
    var_r8 += 1;
    M2C_FIELD(var_r6_2, s16 *, 2) = (s16) ((s8) M2C_FIELD(var_r6_2, u8 *, 9) + ((s8) M2C_FIELD(var_r6_2, u8 *, 8) + M2C_FIELD(var_r6_2, s16 *, 2)));
    M2C_FIELD(var_r6_2, u8 *, 9) = 0U;
    M2C_FIELD(var_r6_2, u8 *, 8) = 0U;
    M2C_FIELD(var_r6_2, s16 *, 0) = 0;
    M2C_FIELD(var_r6_2, s8 *, 0xA) = 0;
    M2C_FIELD(var_r6_2, u8 *, 4) = (u8) (M2C_FIELD(var_r6_2, u8 *, 4) & 0xFFFFFFFB);
    M2C_FIELD(var_r6_2, s8 *, 6) = 0;
    var_r6_2 += 0xC;
loop_43:
    if (var_r8 < (s32) M2C_FIELD(var_r7, s32 *, 4)) {
        goto block_42;
    }
block_44:
    temp_r3_2 = M2C_FIELD(lbl_80386450, u8 *, 0xC4);
    if ((u32) M2C_FIELD(lbl_80386450, u32 *, 0) != temp_r3_2) {
        goto block_46;
    }
    var_r6_3 = lbl_80386450;
    goto block_61;
block_46:
    var_r6_3 = lbl_80386450 + 0x18;
    if ((u32) M2C_FIELD(lbl_80386450, u32 *, 0x18) != temp_r3_2) {
        goto block_48;
    }
    goto block_61;
block_48:
    temp_r0_11 = M2C_FIELD(var_r6_3, u32 *, 0x18);
    var_r6_3 += 0x18;
    if (temp_r0_11 != temp_r3_2) {
        goto block_50;
    }
    goto block_61;
block_50:
    temp_r0_12 = M2C_FIELD(var_r6_3, u32 *, 0x18);
    var_r6_3 += 0x18;
    if (temp_r0_12 != temp_r3_2) {
        goto block_52;
    }
    goto block_61;
block_52:
    temp_r0_13 = M2C_FIELD(var_r6_3, u32 *, 0x18);
    var_r6_3 += 0x18;
    if (temp_r0_13 != temp_r3_2) {
        goto block_54;
    }
    goto block_61;
block_54:
    temp_r0_14 = M2C_FIELD(var_r6_3, u32 *, 0x18);
    var_r6_3 += 0x18;
    if (temp_r0_14 != temp_r3_2) {
        goto block_56;
    }
    goto block_61;
block_56:
    temp_r0_15 = M2C_FIELD(var_r6_3, u32 *, 0x18);
    var_r6_3 += 0x18;
    if (temp_r0_15 != temp_r3_2) {
        goto block_58;
    }
    goto block_61;
block_58:
    temp_r0_16 = M2C_FIELD(var_r6_3, u32 *, 0x18);
    var_r6_3 += 0x18;
    if (temp_r0_16 != temp_r3_2) {
        goto block_60;
    }
    goto block_61;
block_60:
    var_r6_3 = NULL;
block_61:
    var_r7_2 = NULL;
    if ((u32) M2C_FIELD(lbl_80386450, u32 *, 0) != temp_r3_2) {
        goto block_63;
    }
    var_r7_2 = M2C_FIELD(lbl_80386450, void **, 4);
    goto block_77;
block_63:
    if ((u32) M2C_FIELD(lbl_80386450, u32 *, 0x18) != temp_r3_2) {
        goto block_65;
    }
    var_r7_2 = M2C_FIELD(lbl_80386450, void **, 0x1C);
    goto block_77;
block_65:
    temp_r4 = lbl_80386450 + 0x30;
    if ((u32) M2C_FIELD(lbl_80386450, u32 *, 0x30) != temp_r3_2) {
        goto block_67;
    }
    var_r7_2 = M2C_FIELD(temp_r4, void **, 4);
    goto block_77;
block_67:
    if ((u32) M2C_FIELD(temp_r4, u32 *, 0x18) != temp_r3_2) {
        goto block_69;
    }
    var_r7_2 = M2C_FIELD(temp_r4, void **, 0x1C);
    goto block_77;
block_69:
    if ((u32) M2C_FIELD(temp_r4, u32 *, 0x30) != temp_r3_2) {
        goto block_71;
    }
    var_r7_2 = M2C_FIELD(temp_r4, void **, 0x34);
    goto block_77;
block_71:
    if ((u32) M2C_FIELD(temp_r4, u32 *, 0x48) != temp_r3_2) {
        goto block_73;
    }
    var_r7_2 = M2C_FIELD(temp_r4, void **, 0x4C);
    goto block_77;
block_73:
    if ((u32) M2C_FIELD(temp_r4, u32 *, 0x60) != temp_r3_2) {
        goto block_75;
    }
    var_r7_2 = M2C_FIELD(temp_r4, void **, 0x64);
    goto block_77;
block_75:
    if ((u32) M2C_FIELD(temp_r4, u32 *, 0x78) != temp_r3_2) {
        goto block_77;
    }
    var_r7_2 = M2C_FIELD(temp_r4, void **, 0x7C);
block_77:
    if (var_r7_2 == NULL) {
        goto block_87;
    }
    var_r4_2 = M2C_FIELD(var_r6_3, s32 **, 8);
    temp_r0_17 = M2C_FIELD(var_r7_2, s32 *, 4) * 0xC;
    var_r5_2 = M2C_FIELD(var_r6_3, s32 **, 0xC);
    temp_r0_18 = temp_r0_17 / 4;
    var_r3_2 = temp_r0_18;
    if (temp_r0_18 <= 0) {
        goto block_84;
    }
    temp_r0_19 = temp_r0_17 / 32;
    var_ctr_3 = temp_r0_19;
    if (temp_r0_19 == 0) {
        goto block_82;
    }
loop_80:
    M2C_FIELD(var_r4_2, s32 *, 0) = M2C_FIELD(var_r5_2, s32 *, 0);
    M2C_FIELD(var_r4_2, s32 *, 4) = (s32) M2C_FIELD(var_r5_2, s32 *, 4);
    M2C_FIELD(var_r4_2, s32 *, 8) = (s32) M2C_FIELD(var_r5_2, s32 *, 8);
    M2C_FIELD(var_r4_2, s32 *, 0xC) = (s32) M2C_FIELD(var_r5_2, s32 *, 0xC);
    M2C_FIELD(var_r4_2, s32 *, 0x10) = (s32) M2C_FIELD(var_r5_2, s32 *, 0x10);
    M2C_FIELD(var_r4_2, s32 *, 0x14) = (s32) M2C_FIELD(var_r5_2, s32 *, 0x14);
    M2C_FIELD(var_r4_2, s32 *, 0x18) = (s32) M2C_FIELD(var_r5_2, s32 *, 0x18);
    temp_r0_20 = M2C_FIELD(var_r5_2, s32 *, 0x1C);
    var_r5_2 += 0x20;
    M2C_FIELD(var_r4_2, s32 *, 0x1C) = temp_r0_20;
    var_r4_2 += 0x20;
    var_ctr_3 -= 1;
    if (var_ctr_3 != 0) {
        goto loop_80;
    }
    var_r3_2 &= 7;
    if (var_r3_2 == 0) {
        goto block_84;
    }
block_82:
    var_ctr_4 = var_r3_2;
loop_83:
    temp_r0_21 = *var_r5_2;
    var_r5_2 += 4;
    *var_r4_2 = temp_r0_21;
    var_r4_2 += 4;
    var_ctr_4 -= 1;
    if (var_ctr_4 != 0) {
        goto loop_83;
    }
block_84:
    var_r8_2 = 0;
    var_r6_4 = M2C_FIELD(var_r6_3, s32 **, 8);
    goto loop_86;
block_85:
    var_r8_2 += 1;
    M2C_FIELD(var_r6_4, s16 *, 2) = (s16) ((s8) M2C_FIELD(var_r6_4, u8 *, 9) + ((s8) M2C_FIELD(var_r6_4, u8 *, 8) + M2C_FIELD(var_r6_4, s16 *, 2)));
    M2C_FIELD(var_r6_4, u8 *, 9) = 0U;
    M2C_FIELD(var_r6_4, u8 *, 8) = 0U;
    M2C_FIELD(var_r6_4, s16 *, 0) = 0;
    M2C_FIELD(var_r6_4, s8 *, 0xA) = 0;
    M2C_FIELD(var_r6_4, u8 *, 4) = (u8) (M2C_FIELD(var_r6_4, u8 *, 4) & 0xFFFFFFFB);
    M2C_FIELD(var_r6_4, s8 *, 6) = 0;
    var_r6_4 += 0xC;
loop_86:
    if (var_r8_2 < (s32) M2C_FIELD(var_r7_2, s32 *, 4)) {
        goto block_85;
    }
block_87:
    var_r4_3 = 0;
    var_ctr_5 = 0x24;
loop_88:
    temp_r5 = lbl_80386450 + var_r4_3;
    M2C_FIELD(temp_r5, u8 *, 0x250) = (u8) M2C_FIELD(temp_r5, u8 *, 0x498);
    temp_r5_2 = lbl_80386450 + var_r4_3;
    M2C_FIELD(temp_r5_2, u8 *, 0x370) = (u8) M2C_FIELD(temp_r5_2, u8 *, 0x5B8);
    temp_r5_3 = lbl_80386450 + var_r4_3;
    M2C_FIELD(temp_r5_3, u8 *, 0x251) = (u8) M2C_FIELD(temp_r5_3, u8 *, 0x499);
    temp_r5_4 = lbl_80386450 + var_r4_3;
    M2C_FIELD(temp_r5_4, u8 *, 0x371) = (u8) M2C_FIELD(temp_r5_4, u8 *, 0x5B9);
    temp_r5_5 = lbl_80386450 + var_r4_3;
    M2C_FIELD(temp_r5_5, u8 *, 0x252) = (u8) M2C_FIELD(temp_r5_5, u8 *, 0x49A);
    temp_r5_6 = lbl_80386450 + var_r4_3;
    M2C_FIELD(temp_r5_6, u8 *, 0x372) = (u8) M2C_FIELD(temp_r5_6, u8 *, 0x5BA);
    temp_r5_7 = lbl_80386450 + var_r4_3;
    M2C_FIELD(temp_r5_7, u8 *, 0x253) = (u8) M2C_FIELD(temp_r5_7, u8 *, 0x49B);
    temp_r5_8 = lbl_80386450 + var_r4_3;
    M2C_FIELD(temp_r5_8, u8 *, 0x373) = (u8) M2C_FIELD(temp_r5_8, u8 *, 0x5BB);
    temp_r5_9 = lbl_80386450 + var_r4_3;
    M2C_FIELD(temp_r5_9, u8 *, 0x254) = (u8) M2C_FIELD(temp_r5_9, u8 *, 0x49C);
    temp_r5_10 = lbl_80386450 + var_r4_3;
    M2C_FIELD(temp_r5_10, u8 *, 0x374) = (u8) M2C_FIELD(temp_r5_10, u8 *, 0x5BC);
    temp_r5_11 = lbl_80386450 + var_r4_3;
    M2C_FIELD(temp_r5_11, u8 *, 0x255) = (u8) M2C_FIELD(temp_r5_11, u8 *, 0x49D);
    temp_r5_12 = lbl_80386450 + var_r4_3;
    M2C_FIELD(temp_r5_12, u8 *, 0x375) = (u8) M2C_FIELD(temp_r5_12, u8 *, 0x5BD);
    temp_r5_13 = lbl_80386450 + var_r4_3;
    M2C_FIELD(temp_r5_13, u8 *, 0x256) = (u8) M2C_FIELD(temp_r5_13, u8 *, 0x49E);
    temp_r5_14 = lbl_80386450 + var_r4_3;
    M2C_FIELD(temp_r5_14, u8 *, 0x376) = (u8) M2C_FIELD(temp_r5_14, u8 *, 0x5BE);
    temp_r5_15 = lbl_80386450 + var_r4_3;
    M2C_FIELD(temp_r5_15, u8 *, 0x257) = (u8) M2C_FIELD(temp_r5_15, u8 *, 0x49F);
    temp_r5_16 = lbl_80386450 + var_r4_3;
    var_r4_3 += 8;
    M2C_FIELD(temp_r5_16, u8 *, 0x377) = (u8) M2C_FIELD(temp_r5_16, u8 *, 0x5BF);
    var_ctr_5 -= 1;
    if (var_ctr_5 != 0) {
        goto loop_88;
    }
    M2C_FIELD(lbl_80386450, s32 *, 0x490) = (s32) M2C_FIELD(lbl_80386450, s32 *, 0x6D8);
    return;
block_91:
    return;
}