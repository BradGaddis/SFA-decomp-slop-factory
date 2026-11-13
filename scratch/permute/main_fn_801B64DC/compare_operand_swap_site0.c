#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8036A4F0;
__declspec(section ".data") extern M2C_UNK lbl_8036A530;

u32 fn_801B64DC(u32 arg0, u32 arg1, u32 arg2) {
    M2C_UNK sp8;
    M2C_UNK *var_r4;
    M2C_UNK *var_r4_2;
    s32 temp_r0;
    s32 temp_r28;
    s32 temp_r30;
    s32 var_ctr;
    s32 var_ctr_2;
    s32 var_r30;
    s32 var_r30_10;
    s32 var_r30_11;
    s32 var_r30_12;
    s32 var_r30_2;
    s32 var_r30_3;
    s32 var_r30_4;
    s32 var_r30_5;
    s32 var_r30_6;
    s32 var_r30_7;
    s32 var_r30_8;
    s32 var_r30_9;
    u32 *var_r28;
    u32 var_r0;
    u32 var_r29;
    u32 var_r29_10;
    u32 var_r29_11;
    u32 var_r29_12;
    u32 var_r29_2;
    u32 var_r29_3;
    u32 var_r29_4;
    u32 var_r29_5;
    u32 var_r29_6;
    u32 var_r29_7;
    u32 var_r29_8;
    u32 var_r29_9;
    u32 var_r31;
    u32 var_r3;
    u32 var_r5;
    u32 var_r5_2;
    u32 var_r5_3;
    u32 var_r5_4;
    u8 temp_r0_2;
    u8 temp_r0_3;
    void *temp_r3;
    void *temp_r6;
    void *temp_r6_2;
    void *temp_r7;

    M2C_FIELD(arg0, s32 *, 0x1334) = 1;
    M2C_FIELD(arg0, s32 *, 0x204) = (s32) (M2C_FIELD(arg0, s32 *, 0x204) + 1);
    temp_r7 = (void *) (M2C_FIELD(arg1, M2C_UNK *, 0));
    M2C_FIELD(temp_r7, M2C_UNK (**)(u32, M2C_UNK, M2C_UNK, s32, void *), 0x18)(arg1, 1, 0x7FFFFFFF, arg0 + 0x1308, temp_r7);
    temp_r0 = M2C_FIELD(arg0, s32 *, 0x1308);
    temp_r28 = temp_r0 & 0xFFFFFFFC;
    var_r3 = M2C_FIELD(temp_r28, u32 *, 4);
    temp_r30 = (temp_r0 - temp_r28) * 8;
    if (temp_r30 == 0) {
        goto block_2;
    }
    var_r3 <<= temp_r30;
block_2:
    var_r31 = M2C_FIELD(temp_r28, u32 *, 8);
    var_r28 = (unsigned int *) (temp_r28 + 0xC);
    if (0x14 > temp_r30) {
        goto block_7;
    }
    var_r30 = temp_r30 - 0x14;
    if (var_r30 == 0) {
        goto block_5;
    }
    M2C_FIELD(arg0, u32 *, 0x1D0) = (u32) ((u32) (var_r3 | (var_r31 >> (0xC - var_r30))) >> 0x14U);
    var_r29 = var_r31 << var_r30;
    goto block_6;
block_5:
    var_r29 = var_r31;
    M2C_FIELD(arg0, u32 *, 0x1D0) = (u32) (var_r3 >> 0x14U);
block_6:
    var_r31 = M2C_FIELD(temp_r28, u32 *, 0xC);
    var_r28 += 4;
    goto block_8;
block_7:
    var_r29 = var_r3 << 0xC;
    M2C_FIELD(arg0, u32 *, 0x1D0) = (u32) (var_r3 >> 0x14U);
    var_r30 = temp_r30 + 0xC;
block_8:
    if (var_r30 < 0x14) {
        goto block_13;
    }
    var_r30_2 = var_r30 - 0x14;
    if (var_r30_2 == 0) {
        goto block_11;
    }
    M2C_FIELD(arg0, u32 *, 0x1D4) = (u32) ((u32) (var_r29 | (var_r31 >> (0xC - var_r30_2))) >> 0x14U);
    var_r29_2 = var_r31 << var_r30_2;
    goto block_12;
block_11:
    var_r29_2 = var_r31;
    M2C_FIELD(arg0, u32 *, 0x1D4) = (u32) (var_r29 >> 0x14U);
block_12:
    var_r31 = *var_r28;
    var_r28 += 4;
    goto block_14;
block_13:
    var_r29_2 = var_r29 << 0xC;
    M2C_FIELD(arg0, u32 *, 0x1D4) = (u32) (var_r29 >> 0x14U);
    var_r30_2 = var_r30 + 0xC;
block_14:
    if (var_r30_2 < 0x1C) {
        goto block_19;
    }
    var_r30_3 = var_r30_2 - 0x1C;
    if (var_r30_3 == 0) {
        goto block_17;
    }
    M2C_FIELD(arg0, u32 *, 0x2A4) = (u32) ((u32) (var_r29_2 | (var_r31 >> (4 - var_r30_3))) >> 0x1CU);
    var_r29_3 = var_r31 << var_r30_3;
    goto block_18;
block_17:
    var_r29_3 = var_r31;
    M2C_FIELD(arg0, u32 *, 0x2A4) = (u32) (var_r29_2 >> 0x1CU);
block_18:
    var_r31 = *var_r28;
    var_r28 += 4;
    goto block_20;
block_19:
    var_r29_3 = var_r29_2 * 0x10;
    M2C_FIELD(arg0, u32 *, 0x2A4) = (u32) (var_r29_2 >> 0x1CU);
    var_r30_3 = var_r30_2 + 4;
block_20:
    if (var_r30_3 < 0x1C) {
        goto block_25;
    }
    var_r30_4 = var_r30_3 - 0x1C;
    if (var_r30_4 == 0) {
        goto block_23;
    }
    var_r0 = (u32) (var_r29_3 | (var_r31 >> (4 - var_r30_4))) >> 0x1CU;
    var_r29_4 = var_r31 << var_r30_4;
    goto block_24;
block_23:
    var_r0 = var_r29_3 >> 0x1CU;
    var_r29_4 = var_r31;
block_24:
    var_r31 = *var_r28;
    var_r28 += 4;
    goto block_26;
block_25:
    var_r0 = var_r29_3 >> 0x1CU;
    var_r29_4 = var_r29_3 * 0x10;
    var_r30_4 = var_r30_3 + 4;
block_26:
    M2C_FIELD(arg0, u32 *, 0x1E0) = var_r0;
    if (var_r30_4 < 0xE) {
        goto block_31;
    }
    var_r30_5 = var_r30_4 - 0xE;
    if (var_r30_5 == 0) {
        goto block_29;
    }
    M2C_FIELD(arg0, u32 *, 0x2A8) = (u32) ((u32) (var_r29_4 | (var_r31 >> (0x12 - var_r30_5))) >> 0xEU);
    var_r29_5 = var_r31 << var_r30_5;
    goto block_30;
block_29:
    var_r29_5 = var_r31;
    M2C_FIELD(arg0, u32 *, 0x2A8) = (u32) (var_r29_4 >> 0xEU);
block_30:
    var_r31 = *var_r28;
    var_r28 += 4;
    goto block_32;
block_31:
    var_r29_5 = var_r29_4 << 0x12;
    M2C_FIELD(arg0, u32 *, 0x2A8) = (u32) (var_r29_4 >> 0xEU);
    var_r30_5 = var_r30_4 + 0x12;
block_32:
    var_r30_6 = var_r30_5 + 1;
    if (var_r30_6 < 0x20) {
        goto block_34;
    }
    var_r30_6 -= 0x20;
    var_r29_6 = var_r31 << var_r30_6;
    var_r31 = *var_r28;
    var_r28 += 4;
    goto block_35;
block_34:
    var_r29_6 = var_r29_5 * 2;
block_35:
    if (var_r30_6 < 0x16) {
        goto block_40;
    }
    var_r30_7 = var_r30_6 - 0x16;
    if (var_r30_7 == 0) {
        goto block_38;
    }
    M2C_FIELD(arg0, u32 *, 0x2AC) = (u32) ((u32) (var_r29_6 | (var_r31 >> (0xA - var_r30_7))) >> 0x16U);
    var_r29_7 = var_r31 << var_r30_7;
    goto block_39;
block_38:
    var_r29_7 = var_r31;
    M2C_FIELD(arg0, u32 *, 0x2AC) = (u32) (var_r29_6 >> 0x16U);
block_39:
    var_r31 = *var_r28;
    var_r28 += 4;
    goto block_41;
block_40:
    var_r29_7 = var_r29_6 << 0xA;
    M2C_FIELD(arg0, u32 *, 0x2AC) = (u32) (var_r29_6 >> 0x16U);
    var_r30_7 = var_r30_6 + 0xA;
block_41:
    M2C_FIELD(arg0, u32 *, 0x2B0) = (u32) (var_r29_7 >> 0x1FU);
    if (var_r30_7 != 0x1F) {
        goto block_43;
    }
    var_r29_8 = var_r31;
    var_r31 = *var_r28;
    var_r30_8 = 0;
    var_r28 += 4;
    goto block_44;
block_43:
    var_r29_8 = var_r29_7 * 2;
    var_r30_8 = var_r30_7 + 1;
block_44:
    if (var_r30_8 != 0x1F) {
        goto block_46;
    }
    var_r29_9 = var_r31;
    var_r31 = *var_r28;
    var_r30_9 = 0;
    var_r28 += 4;
    goto block_47;
block_46:
    var_r29_9 = var_r29_8 * 2;
    var_r30_9 = var_r30_8 + 1;
block_47:
    if ((u32) (var_r29_8 >> 0x1FU) == 0) {
        goto block_63;
    }
    var_r4 = &lbl_8036A530;
    var_ctr = 0x20;
loop_49:
    if (var_r30_9 < 0x18) {
        goto block_54;
    }
    var_r30_10 = var_r30_9 - 0x18;
    if (var_r30_10 == 0) {
        goto block_52;
    }
    var_r5 = (u32) (var_r29_9 | (var_r31 >> (8 - var_r30_10))) >> 0x18U;
    var_r29_10 = var_r31 << var_r30_10;
    goto block_53;
block_52:
    var_r5 = var_r29_9 >> 0x18U;
    var_r29_10 = var_r31;
block_53:
    var_r31 = *var_r28;
    var_r28 += 4;
    goto block_55;
block_54:
    var_r5 = var_r29_9 >> 0x18U;
    var_r29_10 = var_r29_9 << 8;
    var_r30_10 = var_r30_9 + 8;
block_55:
    M2C_FIELD(arg0 + ((s8) M2C_FIELD(var_r4, u8 ***, 0) + 0xC80), M2C_UNK *, 0) = (s8) var_r5;
    if (var_r30_10 < 0x18) {
        goto block_60;
    }
    var_r30_9 = var_r30_10 - 0x18;
    if (var_r30_9 == 0) {
        goto block_58;
    }
    var_r5_2 = (u32) (var_r29_10 | (var_r31 >> (8 - var_r30_9))) >> 0x18U;
    var_r29_9 = var_r31 << var_r30_9;
    goto block_59;
block_58:
    var_r5_2 = var_r29_10 >> 0x18U;
    var_r29_9 = var_r31;
block_59:
    var_r31 = *var_r28;
    var_r28 += 4;
    goto block_61;
block_60:
    var_r5_2 = var_r29_10 >> 0x18U;
    var_r29_9 = var_r29_10 << 8;
    var_r30_9 = var_r30_10 + 8;
block_61:
    temp_r0_2 = M2C_FIELD(var_r4, u8 *, 1);
    var_r4 = var_r4 + 1 + 1;
    M2C_FIELD(arg0 + ((s8) temp_r0_2 + 0xC80), M2C_UNK *, 0) = (s8) var_r5_2;
    var_ctr -= 1;
    if (var_ctr != 0) {
        goto loop_49;
    }
    goto block_64;
block_63:
    fn_801DF4C0(arg0 + 0xC80, (u32) &lbl_8036A4F0, 0x10U, ((s32)0));
block_64:
    if (var_r30_9 != 0x1F) {
        goto block_66;
    }
    var_r29_11 = var_r31;
    var_r31 = *var_r28;
    var_r30_11 = 0;
    var_r28 += 4;
    goto block_67;
block_66:
    var_r29_11 = var_r29_9 * 2;
    var_r30_11 = var_r30_9 + 1;
block_67:
    if ((u32) (var_r29_9 >> 0x1FU) == 0) {
        goto block_83;
    }
    var_r4_2 = &lbl_8036A530;
    var_ctr_2 = 0x20;
loop_69:
    if (var_r30_11 < 0x18) {
        goto block_74;
    }
    var_r30_12 = var_r30_11 - 0x18;
    if (var_r30_12 == 0) {
        goto block_72;
    }
    var_r5_3 = (u32) (var_r29_11 | (var_r31 >> (8 - var_r30_12))) >> 0x18U;
    var_r29_12 = var_r31 << var_r30_12;
    goto block_73;
block_72:
    var_r5_3 = var_r29_11 >> 0x18U;
    var_r29_12 = var_r31;
block_73:
    var_r31 = *var_r28;
    var_r28 += 4;
    goto block_75;
block_74:
    var_r5_3 = var_r29_11 >> 0x18U;
    var_r29_12 = var_r29_11 << 8;
    var_r30_12 = var_r30_11 + 8;
block_75:
    M2C_FIELD(arg0 + ((s8) M2C_FIELD(var_r4_2, u8 ***, 0) + 0xCC0), M2C_UNK *, 0) = (s8) var_r5_3;
    if (var_r30_12 < 0x18) {
        goto block_80;
    }
    var_r30_11 = var_r30_12 - 0x18;
    if (var_r30_11 == 0) {
        goto block_78;
    }
    var_r5_4 = (u32) (var_r29_12 | (var_r31 >> (8 - var_r30_11))) >> 0x18U;
    var_r29_11 = var_r31 << var_r30_11;
    goto block_79;
block_78:
    var_r5_4 = var_r29_12 >> 0x18U;
    var_r29_11 = var_r31;
block_79:
    var_r31 = *var_r28;
    var_r28 += 4;
    goto block_81;
block_80:
    var_r5_4 = var_r29_12 >> 0x18U;
    var_r29_11 = var_r29_12 << 8;
    var_r30_11 = var_r30_12 + 8;
block_81:
    temp_r0_3 = M2C_FIELD(var_r4_2, u8 *, 1);
    var_r4_2 = var_r4_2 + 1 + 1;
    M2C_FIELD(arg0 + ((s8) temp_r0_3 + 0xCC0), M2C_UNK *, 0) = (s8) var_r5_4;
    var_ctr_2 -= 1;
    if (var_ctr_2 != 0) {
        goto loop_69;
    }
    goto block_84;
block_83:
    fn_801DF584(arg0 + 0xCC0, 0x10101010, 0x10);
block_84:
    temp_r3 = (void *) (arg0 + 0x1308);
    M2C_FIELD(arg0, s32 *, 0x1D8) = (s32) ((s32) (M2C_FIELD(arg0, u32 *, 0x1D0) + 0xF) >> 4);
    M2C_FIELD(arg0, s32 *, 0x1DC) = (s32) ((s32) (M2C_FIELD(arg0, u32 *, 0x1D4) + 0xF) >> 4);
    M2C_FIELD(arg0, s32 *, 0x340) = (s32) ((M2C_FIELD(arg0, s32 *, 0x1DC) * M2C_FIELD(arg0, s32 *, 0x1D8)) - 1);
    M2C_FIELD(arg0, u32 *, 0x218) = (u32) M2C_FIELD(arg0, u32 *, 0x2A8);
    M2C_FIELD(arg0, u32 *, 0x21C) = (u32) M2C_FIELD(arg0, u32 *, 0x2AC);
    M2C_FIELD(arg0, s8 *, 0x229) = (s8) M2C_FIELD(arg0, u32 *, 0x2A4);
    M2C_FIELD(arg0, s8 *, 0x22A) = (s8) M2C_FIELD(arg0, u32 *, 0x2B0);
    fn_801AA83C(temp_r3, ((var_r28 + ((s32) (var_r30_11 + 7) >> 3)) - 8) - M2C_FIELD(arg0, s32 *, 0x1308), temp_r3, &sp8);
    temp_r6 = (void *) (M2C_FIELD(arg1, M2C_UNK *, 0));
    M2C_FIELD(temp_r6, M2C_UNK (**)(u32, M2C_UNK, s32, void *), 0x20)(arg1, 0, arg0 + 0x1308, temp_r6);
    temp_r6_2 = (void *) (M2C_FIELD(arg1, M2C_UNK *, 0));
    M2C_FIELD(temp_r6_2, M2C_UNK (**)(u32, M2C_UNK, M2C_UNK *, void *), 0x1C)(arg1, 1, &sp8, temp_r6_2);
    return 0U;
}
