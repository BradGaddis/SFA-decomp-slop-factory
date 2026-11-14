#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8021A160;
__declspec(section ".data") extern M2C_UNK lbl_8036A5A8;

    extern M2C_UNK fn_801B2A6C;
    extern M2C_UNK fn_801B2B18;
u32 fn_801B5EF0(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5) {
    M2C_UNK sp8;
    s32 temp_r0;
    s32 temp_r10;
    s32 temp_r12;
    s32 temp_r28;
    s32 temp_r3;
    s32 temp_r5;
    s32 temp_r9;
    s32 temp_r9_2;
    s32 temp_r9_3;
    s32 var_r3;
    s32 var_r3_2;
    s32 var_r3_3;
    s32 var_r3_4;
    s32 var_r3_5;
    s32 var_r3_6;
    u32 *var_r5;
    u32 temp_r4;
    u32 temp_r6;
    u32 var_r0;
    u32 var_r4;
    u32 var_r4_2;
    u32 var_r4_3;
    u32 var_r4_4;
    u32 var_r4_5;
    u32 var_r6;
    u32 var_r7;
    u32 var_r9;
    u32 var_r9_2;
    void *temp_r3_2;
    void *temp_r6_2;
    void *temp_r6_3;

    M2C_FIELD(arg0, s32 *, 0x1334) = 3;
    M2C_FIELD(M2C_FIELD(arg1, M2C_UNK *, 0), M2C_UNK (**)(u32, M2C_UNK, M2C_UNK, s32), 0x18)(arg1, 1, 0x7FFFFFFF, arg0 + 0x1308);
    temp_r0 = M2C_FIELD(arg0, s32 *, 0x1308);
    temp_r5 = temp_r0 & 0xFFFFFFFC;
    temp_r4 = M2C_FIELD(temp_r5, u32 *, 4);
    temp_r3 = (temp_r0 - temp_r5) * 8;
    var_r7 = temp_r4;
    if (temp_r3 == 0) {
        goto block_2;
    }
    var_r7 = temp_r4 << temp_r3;
block_2:
    var_r0 = M2C_FIELD(temp_r5, u32 *, 8);
    var_r5 = (unsigned int *) (temp_r5 + 0xC);
    if (temp_r3 < 0x16) {
        goto block_7;
    }
    var_r3 = temp_r3 - 0x16;
    if (var_r3 == 0) {
        goto block_5;
    }
    M2C_FIELD(arg0, u32 *, 0x1E4) = (u32) ((u32) (var_r7 | (var_r0 >> (0xA - var_r3))) >> 0x16U);
    var_r4 = var_r0 << var_r3;
    goto block_6;
block_5:
    var_r4 = var_r0;
    M2C_FIELD(arg0, u32 *, 0x1E4) = (u32) (var_r7 >> 0x16U);
block_6:
    var_r0 = M2C_FIELD(temp_r5, u32 *, 0xC);
    var_r5 += 4;
    goto block_8;
block_7:
    var_r4 = var_r7 << 0xA;
    M2C_FIELD(arg0, u32 *, 0x1E4) = (u32) (var_r7 >> 0x16U);
    var_r3 = temp_r3 + 0xA;
block_8:
    if (var_r3 < 0x1D) {
        goto block_13;
    }
    var_r3_2 = var_r3 - 0x1D;
    if (var_r3_2 == 0) {
        goto block_11;
    }
    var_r6 = (u32) (var_r4 | (var_r0 >> (3 - var_r3_2))) >> 0x1DU;
    var_r4_2 = var_r0 << var_r3_2;
    goto block_12;
block_11:
    var_r6 = var_r4 >> 0x1DU;
    var_r4_2 = var_r0;
block_12:
    var_r0 = *var_r5;
    var_r5 += 4;
    goto block_14;
block_13:
    var_r6 = var_r4 >> 0x1DU;
    var_r4_2 = var_r4 * 8;
    var_r3_2 = var_r3 + 3;
block_14:
    M2C_FIELD(arg0, u32 *, 0x1E8) = var_r6;
    if (var_r3_2 < 0x10) {
        goto block_19;
    }
    var_r3_3 = var_r3_2 - 0x10;
    if (var_r3_3 == 0) {
        goto block_17;
    }
    M2C_FIELD(arg0, u32 *, 0x2BC) = (u32) ((u32) (var_r4_2 | (var_r0 >> (0x10 - var_r3_3))) >> 0x10U);
    var_r4_3 = var_r0 << var_r3_3;
    goto block_18;
block_17:
    var_r4_3 = var_r0;
    M2C_FIELD(arg0, u32 *, 0x2BC) = (u32) (var_r4_2 >> 0x10U);
block_18:
    var_r0 = *var_r5;
    var_r5 += 4;
    goto block_20;
block_19:
    var_r4_3 = var_r4_2 << 0x10;
    M2C_FIELD(arg0, u32 *, 0x2BC) = (u32) (var_r4_2 >> 0x10U);
    var_r3_3 = var_r3_2 + 0x10;
block_20:
    temp_r6 = M2C_FIELD(arg0, u32 *, 0x1E8);
    if ((s32) temp_r6 == 2) {
        goto block_22;
    }
    if ((s32) temp_r6 != 3) {
        goto block_32;
    }
block_22:
    M2C_FIELD(arg0, u32 *, 0x2EC) = (u32) (var_r4_3 >> 0x1FU);
    if (var_r3_3 != 0x1F) {
        goto block_24;
    }
    var_r4_4 = var_r0;
    var_r0 = *var_r5;
    var_r3_4 = 0;
    var_r5 += 4;
    goto block_25;
block_24:
    var_r4_4 = var_r4_3 * 2;
    var_r3_4 = var_r3_3 + 1;
block_25:
    if (var_r3_4 < 0x1D) {
        goto block_30;
    }
    var_r3_3 = var_r3_4 - 0x1D;
    if (var_r3_3 == 0) {
        goto block_28;
    }
    var_r9 = (u32) (var_r4_4 | (var_r0 >> (3 - var_r3_3))) >> 0x1DU;
    var_r4_3 = var_r0 << var_r3_3;
    goto block_29;
block_28:
    var_r9 = var_r4_4 >> 0x1DU;
    var_r4_3 = var_r0;
block_29:
    var_r0 = *var_r5;
    var_r5 += 4;
    goto block_31;
block_30:
    var_r9 = var_r4_4 >> 0x1DU;
    var_r4_3 = var_r4_4 * 8;
    var_r3_3 = var_r3_4 + 3;
block_31:
    temp_r9 = var_r9 - 1;
    M2C_FIELD(arg0, s32 *, 0x2F0) = temp_r9;
    M2C_FIELD(arg0, s32 *, 0x2F4) = (s32) (0x1B - temp_r9);
    if (M2C_FIELD(arg0, s32 *, 0x2F4)) M2C_FIELD(arg0, s32 *, 0x2F8) = (s32) (1 << temp_r9);
block_32:
    if ((s32) temp_r6 != 3) {
        goto block_43;
    }
    M2C_FIELD(arg0, u32 *, 0x310) = (u32) (var_r4_3 >> 0x1FU);
    if (var_r3_3 != 0x1F) {
        goto block_35;
    }
    var_r4_5 = var_r0;
    var_r0 = *var_r5;
    var_r3_5 = 0;
    var_r5 += 4;
    goto block_36;
block_35:
    var_r4_5 = var_r4_3 * 2;
    var_r3_5 = var_r3_3 + 1;
block_36:
    if (var_r3_5 < 0x1D) {
        goto block_41;
    }
    var_r3_3 = var_r3_5 - 0x1D;
    if (var_r3_3 == 0) {
        goto block_39;
    }
    var_r9_2 = (u32) (var_r4_5 | (var_r0 >> (3 - var_r3_3))) >> 0x1DU;
    var_r4_3 = var_r0 << var_r3_3;
    goto block_40;
block_39:
    var_r9_2 = var_r4_5 >> 0x1DU;
    var_r4_3 = var_r0;
block_40:
    var_r0 = *var_r5;
    var_r5 += 4;
    goto block_42;
block_41:
    var_r9_2 = var_r4_5 >> 0x1DU;
    var_r4_3 = var_r4_5 * 8;
    var_r3_3 = var_r3_5 + 3;
block_42:
    temp_r9_2 = var_r9_2 - 1;
    M2C_FIELD(arg0, s32 *, 0x314) = temp_r9_2;
    M2C_FIELD(arg0, s32 *, 0x318) = (s32) (0x1B - temp_r9_2);
    M2C_FIELD(arg0, s32 *, 0x31C) = (s32) (1 << temp_r9_2);
block_43:
    temp_r10 = M2C_FIELD(arg0, s32 *, 0x1A8);
    M2C_FIELD(arg0, u32 (**)(u32), 0x2C8) = (unsigned int (*)(unsigned int)) (fn_801B2B18);
    temp_r28 = temp_r6 * 4;
    temp_r9_3 = ((u32) ((3 - temp_r10) | (temp_r10 - 3)) >> 0x1FU) * 0x14;
    M2C_FIELD(arg0, u32 (**)(u32), 0x2CC) = (unsigned int (*)(unsigned int)) (fn_801B2A6C);
    M2C_FIELD(arg0, s32 *, 0x2C0) = (s32) *((u8 *)&lbl_8021A160 + temp_r28);
    temp_r12 = temp_r9_3 + temp_r28;
    M2C_FIELD(arg0, s32 *, 0x2C4) = (s32) *((u8 *)&lbl_8036A5A8 + 0xC8 + temp_r12);
    M2C_FIELD(arg0, s32 *, 0x2D0) = (s32) *((u8 *)&lbl_8036A5A8 + 0x78 + ((M2C_FIELD(arg0, s32 *, 0x1A0) * 0x28) + temp_r9_3 + temp_r28));
    M2C_FIELD(arg0, s32 *, 0x2D8) = (s32) *((u8 *)&lbl_8036A5A8 + 0x28 + temp_r12);
    M2C_FIELD(arg0, s32 *, 0x2DC) = (s32) *((u8 *)&lbl_8036A5A8 + 0x50 + temp_r12);
    M2C_FIELD(arg0, s32 *, 0x2E0) = (s32) *((u8 *)&lbl_8036A5A8 + temp_r12);
    M2C_FIELD(arg0, s32 *, 0x2D4) = (s32) M2C_FIELD(arg0, s32 *, 0x2DC);
loop_44:
    if ((var_r4_3 >> 0x1FU) != 0) {
        goto block_47;
    }
    var_r3_6 = var_r3_3 + 1;
    if ((var_r3_6 < 0x20) != 0) {
        goto block_52;
    }
    var_r3_6 -= 0x20;
    var_r5 += 4;
    goto block_52;
block_47:
    var_r3_3 += 9;
    if ((var_r3_3 < 0x20) != 0) {
        goto block_49;
    }
    var_r3_3 -= 0x20;
    var_r4_3 = var_r0 << var_r3_3;
    var_r0 = *var_r5;
    var_r5 += 4;
    goto block_50;
block_49:
    var_r4_3 <<= 9;
block_50:
    if ((s32) M2C_FIELD(arg0, s32 *, 0x130C) > (s32) (((var_r5 + ((s32) (var_r3_3 + 7) >> 3)) - 8) - M2C_FIELD(arg0, s32 *, 0x1308))) {
        goto loop_44;
    }
    return -3U;
block_52:
    temp_r3_2 = (void *) (arg0 + 0x1308);
    fn_801AA83C(temp_r3_2, ((var_r5 + ((s32) (var_r3_6 + 7) >> 3)) - 8) - M2C_FIELD(arg0, s32 *, 0x1308), temp_r3_2, &sp8);
    temp_r6_2 = (void *) (M2C_FIELD(arg1, M2C_UNK *, 0));
    M2C_FIELD(temp_r6_2, M2C_UNK (**)(u32, M2C_UNK, s32, void *), 0x20)(arg1, 0, arg0 + 0x1308, temp_r6_2);
    temp_r6_3 = (void *) (M2C_FIELD(arg1, M2C_UNK *, 0));
    M2C_FIELD(temp_r6_3, M2C_UNK (**)(u32, M2C_UNK, M2C_UNK *, void *), 0x1C)(arg1, 1, &sp8, temp_r6_3);
    return 0U;
}
