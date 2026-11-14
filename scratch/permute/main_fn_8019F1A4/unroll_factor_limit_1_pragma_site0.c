#pragma ppc_unroll_factor_limit 1
#pragma ppc_unroll_factor_limit 1
#pragma ppc_unroll_factor_limit 1
#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern M2C_UNK memset();  /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8034DA78;

u32 fn_8019F1A4(u32 arg0, u32 arg1) {
    s32 *var_r3;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r3_7;
    s32 temp_r5;
    s32 temp_r6;
    s32 var_ctr_2;
    s32 var_ctr_3;
    s32 var_ctr_4;
    s32 var_ctr_5;
    s32 var_ctr_6;
    s32 var_r3_3;
    s32 var_r4_2;
    s32 var_r4_3;
    s32 var_r6;
    s32 var_r8;
    s32 var_r8_2;
    u32 var_ctr;
    u32 var_r6_2;
    u8 *temp_r30;
    u8 *temp_r3;
    u8 *temp_r3_10;
    u8 *temp_r3_11;
    u8 *temp_r3_12;
    u8 *temp_r3_13;
    u8 *temp_r3_14;
    u8 *temp_r3_2;
    u8 *temp_r3_3;
    u8 *temp_r3_4;
    u8 *temp_r3_5;
    u8 *temp_r3_6;
    u8 *temp_r3_8;
    u8 *temp_r3_9;
    u8 *temp_r7;
    u8 *temp_r7_2;
    u8 *temp_r7_3;
    u8 *temp_r7_4;
    u8 *temp_r7_5;
    u8 *temp_r7_6;
    u8 *temp_r7_7;
    u8 *temp_r8;
    u8 *temp_r8_2;
    u8 *temp_r8_3;
    u8 *temp_r8_4;
    u8 *temp_r8_5;
    u8 *temp_r8_6;
    u8 *temp_r8_7;
    u8 *temp_r9;
    u8 *temp_r9_2;
    u8 *temp_r9_3;
    u8 *temp_r9_4;
    u8 *temp_r9_5;
    u8 *temp_r9_6;
    u8 *temp_r9_7;
    u8 *var_r3_2;
    u8 *var_r4;
    void *var_r4_4;
    void *var_r5;
    void *var_r6_3;
    u8 *var_r7;
    void *var_r7_2;
    u8 *var_r7_3;
    u8 *var_r8_3;
    u8 *var_r9;

    var_r6 = 0;
    temp_r3 = (u8 *)&lbl_8034DA78 + 0x9D0;
    if ((s8) M2C_FIELD(&lbl_8034DA78, u8 *, 0x9D0) == 0) {
        goto block_9;
    }
    var_r6 = 1;
    temp_r3_2 = temp_r3 + 0x2F8;
    if ((s8) M2C_FIELD(temp_r3, u8 *, 0x2F8) == 0) {
        goto block_9;
    }
    var_r6 = 2;
    temp_r3_3 = temp_r3_2 + 0x2F8;
    if ((s8) M2C_FIELD(temp_r3_2, u8 *, 0x2F8) == 0) {
        goto block_9;
    }
    var_r6 = 3;
    temp_r3_4 = temp_r3_3 + 0x2F8;
    if ((s8) M2C_FIELD(temp_r3_3, u8 *, 0x2F8) == 0) {
        goto block_9;
    }
    var_r6 = 4;
    temp_r3_5 = temp_r3_4 + 0x2F8;
    if ((s8) M2C_FIELD(temp_r3_4, u8 *, 0x2F8) == 0) {
        goto block_9;
    }
    var_r6 = 5;
    temp_r3_6 = temp_r3_5 + 0x2F8;
    if ((s8) M2C_FIELD(temp_r3_5, u8 *, 0x2F8) == 0) {
        goto block_9;
    }
    var_r6 = 6;
    if ((s8) M2C_FIELD(temp_r3_6, u8 *, 0x2F8) == 0) {
        goto block_9;
    }
    var_r6 = 7;
    if ((s8) M2C_FIELD((temp_r3_6 + 0x2F8), u8 *, 0x2F8) == 0) {
        goto block_9;
    }
    var_r6 = 8;
block_9:
    if (var_r6 != 8) {
        goto block_11;
    }
    return 0U;
block_11:
    var_r8 = 0;
    temp_r30 = (u8 *)&lbl_8034DA78 + 0x9D0 + (var_r6 * 0x2F8);
    M2C_FIELD(temp_r30, s8 *, 2) = (s8) arg0;
    if ((s32) arg0 <= 0) {
        goto block_17;
    }
    temp_r3_7 = arg0 - 8;
    if ((s32) arg0 <= 8) {
        goto block_15;
    }
    var_r6_2 = arg1;
    var_r7 = temp_r30;
    var_ctr = (u32) (temp_r3_7 + 7) >> 3U;
    if (temp_r3_7 <= 0) {
        goto block_15;
    }
loop_14:
    var_r8 += 8;
    M2C_FIELD(var_r7, s32 *, 4) = (s32) M2C_FIELD(var_r6_2, s32 *, 0);
    M2C_FIELD(var_r7, s32 *, 8) = (s32) M2C_FIELD(var_r6_2, s32 *, 4);
    M2C_FIELD(var_r7, s32 *, 0xC) = (s32) M2C_FIELD(var_r6_2, s32 *, 8);
    M2C_FIELD(var_r7, s32 *, 0x10) = (s32) M2C_FIELD(var_r6_2, s32 *, 0xC);
    M2C_FIELD(var_r7, s32 *, 0x14) = (s32) M2C_FIELD(var_r6_2, s32 *, 0x10);
    M2C_FIELD(var_r7, s32 *, 0x18) = (s32) M2C_FIELD(var_r6_2, s32 *, 0x14);
    M2C_FIELD(var_r7, s32 *, 0x1C) = (s32) M2C_FIELD(var_r6_2, s32 *, 0x18);
    temp_r0 = M2C_FIELD(var_r6_2, s32 *, 0x1C);
    var_r6_2 += 0x20;
    var_r7 += 0x20;
    M2C_FIELD(var_r7, s32 *, 0x20) = temp_r0;
    var_ctr -= 1;
    if (var_ctr != 0) {
        goto loop_14;
    }
block_15:
    temp_r6 = var_r8 * 4;
    var_r3 = (int *) (arg1 + temp_r6);
    var_r4 = temp_r30 + temp_r6;
    var_ctr_2 = arg0 - var_r8;
    if (var_r8 >= (s32) arg0) {
        goto block_17;
    }
loop_16:
    temp_r0_2 = *var_r3;
    var_r3 += 4;
    var_r4 += 4;
    M2C_FIELD(var_r4, s32 *, 4) = temp_r0_2;
    var_ctr_2 -= 1;
    if (var_ctr_2 != 0) {
        goto loop_16;
    }
block_17:
    M2C_FIELD(temp_r30, s32 *, 0xC) = (s32) ((s32)0);
    M2C_FIELD(temp_r30, s8 *, 1) = 0;
    M2C_FIELD(temp_r30, s32 *, 0x28) = 0;
    M2C_FIELD(temp_r30, s32 *, 0x2C) = 0;
    M2C_FIELD(temp_r30, s32 *, 0x30) = 0;
    M2C_FIELD(temp_r30, s32 *, 0x34) = 0x7FFF0000;
    M2C_FIELD(temp_r30, u32 *, 0x48) = fn_8019DC00(0, 0, 4, 4);
    var_r3_2 = (u8 *)&lbl_8034DA78 + 0x910;
    M2C_FIELD(temp_r30, s32 *, 0x4C) = 3;
    M2C_FIELD(temp_r30, u32 *, 0x58) = arg0;
    var_r8_2 = 0;
    M2C_FIELD(temp_r30, s32 *, 0x5C) = 0xAC44;
    var_r9 = var_r3_2;
    M2C_FIELD(temp_r30, s32 *, 0x54) = 4;
    M2C_FIELD(temp_r30, s32 *, 0x50) = 0x12;
    M2C_FIELD(temp_r30, s32 *, 0x44) = (s32) ((s32) ((M2C_FIELD(temp_r30, s32 *, 0x50) - 2) * 8) / (s32) M2C_FIELD(temp_r30, s32 *, 0x54));
    M2C_FIELD(temp_r30, s32 *, 0x60) = 0x7FFF0000;
    M2C_FIELD(temp_r30, s32 *, 0x64) = 0x1F4;
    M2C_FIELD(temp_r30, s32 *, 0x68) = 0;
    M2C_FIELD(temp_r30, s32 *, 0x6C) = 0;
    M2C_FIELD(temp_r30, s32 *, 0x70) = 0;
    M2C_FIELD(temp_r30, s32 *, 0x74) = 0;
    M2C_FIELD(temp_r30, s32 *, 0x78) = 0;
    M2C_FIELD(temp_r30, s32 *, 0x7C) = 0;
    M2C_FIELD(temp_r30, s32 *, 0x38) = 0;
    M2C_FIELD(temp_r30, s32 *, 0x3C) = 0;
    temp_r5 = M2C_FIELD(temp_r30, s32 *, 0x44);
    M2C_FIELD(temp_r30, s32 *, 0x40) = (s32) (temp_r5 * (((s32) (M2C_FIELD(temp_r30, s32 *, 0x60) - 1) / temp_r5) + 1));
    var_ctr_3 = 2;
loop_18:
    var_r7_2 = var_r9;
    if ((s8) M2C_FIELD(var_r9, u8 *, 0) == 0) {
        goto block_27;
    }
    temp_r9 = var_r9 + 0xC;
    var_r8_2 += 1;
    var_r7_2 = temp_r9;
    if ((s8) M2C_FIELD(var_r9, u8 *, 0xC) == 0) {
        goto block_27;
    }
    temp_r9_2 = temp_r9 + 0xC;
    var_r8_2 += 1;
    var_r7_2 = temp_r9_2;
    if ((s8) M2C_FIELD(temp_r9, u8 *, 0xC) == 0) {
        goto block_27;
    }
    temp_r9_3 = temp_r9_2 + 0xC;
    var_r8_2 += 1;
    var_r7_2 = temp_r9_3;
    if ((s8) M2C_FIELD(temp_r9_2, u8 *, 0xC) == 0) {
        goto block_27;
    }
    temp_r9_4 = temp_r9_3 + 0xC;
    var_r8_2 += 1;
    var_r7_2 = temp_r9_4;
    if ((s8) M2C_FIELD(temp_r9_3, u8 *, 0xC) == 0) {
        goto block_27;
    }
    temp_r9_5 = temp_r9_4 + 0xC;
    var_r8_2 += 1;
    var_r7_2 = temp_r9_5;
    if ((s8) M2C_FIELD(temp_r9_4, u8 *, 0xC) == 0) {
        goto block_27;
    }
    temp_r9_6 = temp_r9_5 + 0xC;
    var_r8_2 += 1;
    var_r7_2 = temp_r9_6;
    if ((s8) M2C_FIELD(temp_r9_5, u8 *, 0xC) == 0) {
        goto block_27;
    }
    temp_r9_7 = temp_r9_6 + 0xC;
    var_r8_2 += 1;
    var_r7_2 = temp_r9_7;
    if ((s8) M2C_FIELD(temp_r9_6, u8 *, 0xC) == 0) {
        goto block_27;
    }
    var_r9 = temp_r9_7 + 0xC;
    var_r8_2 += 1;
    var_ctr_3 -= 1;
    if (var_ctr_3 != 0) {
        goto loop_18;
    }
block_27:
    if (var_r8_2 >= 0x10) {
        goto block_29;
    }
    goto block_30;
block_29:
    var_r7_2 = NULL;
block_30:
    if (var_r7_2 != NULL) {
        goto block_32;
    }
    var_r5 = NULL;
    goto block_45;
block_32:
    var_r8_3 = (u8 *)&lbl_8034DA78 + 0x10;
    var_r4_2 = 0;
    var_ctr_4 = 2;
loop_33:
    var_r5 = var_r8_3;
    if ((s8) M2C_FIELD(var_r8_3, u8 *, 0) == 0) {
        goto block_42;
    }
    temp_r8 = var_r8_3 + 0x90;
    var_r4_2 += 1;
    var_r5 = temp_r8;
    if ((s8) M2C_FIELD(var_r8_3, u8 *, 0x90) == 0) {
        goto block_42;
    }
    temp_r8_2 = temp_r8 + 0x90;
    var_r4_2 += 1;
    var_r5 = temp_r8_2;
    if ((s8) M2C_FIELD(temp_r8, u8 *, 0x90) == 0) {
        goto block_42;
    }
    temp_r8_3 = temp_r8_2 + 0x90;
    var_r4_2 += 1;
    var_r5 = temp_r8_3;
    if ((s8) M2C_FIELD(temp_r8_2, u8 *, 0x90) == 0) {
        goto block_42;
    }
    temp_r8_4 = temp_r8_3 + 0x90;
    var_r4_2 += 1;
    var_r5 = temp_r8_4;
    if ((s8) M2C_FIELD(temp_r8_3, u8 *, 0x90) == 0) {
        goto block_42;
    }
    temp_r8_5 = temp_r8_4 + 0x90;
    var_r4_2 += 1;
    var_r5 = temp_r8_5;
    if ((s8) M2C_FIELD(temp_r8_4, u8 *, 0x90) == 0) {
        goto block_42;
    }
    temp_r8_6 = temp_r8_5 + 0x90;
    var_r4_2 += 1;
    var_r5 = temp_r8_6;
    if ((s8) M2C_FIELD(temp_r8_5, u8 *, 0x90) == 0) {
        goto block_42;
    }
    temp_r8_7 = temp_r8_6 + 0x90;
    var_r4_2 += 1;
    var_r5 = temp_r8_7;
    if ((s8) M2C_FIELD(temp_r8_6, u8 *, 0x90) == 0) {
        goto block_42;
    }
    var_r8_3 = temp_r8_7 + 0x90;
    var_r4_2 += 1;
    var_ctr_4 -= 1;
    if (var_ctr_4 != 0) {
        goto loop_33;
    }
block_42:
    M2C_FIELD(var_r5, s32 *, 0x14) = (s32) M2C_FIELD(temp_r30, s32 *, 0x44);
    M2C_FIELD(var_r5, void **, 0x88) = var_r7_2;
    if (var_r4_2 >= 0x10) {
        goto block_44;
    }
    M2C_FIELD(var_r5, s8 *, 0) = 1;
    goto block_45;
block_44:
    var_r5 = NULL;
block_45:
    M2C_FIELD(temp_r30, void **, 0x80) = var_r5;
  var_ctr_5 = 2;
   var_r4_3 = 0;
loop_46:
    var_r6_3 = var_r3_2;
    if ((s8) M2C_FIELD(var_r3_2, u8 *, 0) == 0) {
        goto block_55;
    }
    temp_r3_8 = var_r3_2 + 0xC;
    var_r4_3 += 1;
    var_r6_3 = temp_r3_8;
    if ((s8) M2C_FIELD(var_r3_2, u8 *, 0xC) == 0) {
        goto block_55;
    }
    temp_r3_9 = temp_r3_8 + 0xC;
    var_r4_3 += 1;
    var_r6_3 = temp_r3_9;
    if ((s8) M2C_FIELD(temp_r3_8, u8 *, 0xC) == 0) {
        goto block_55;
    }
    temp_r3_10 = temp_r3_9 + 0xC;
    var_r4_3 += 1;
    var_r6_3 = temp_r3_10;
    if ((s8) M2C_FIELD(temp_r3_9, u8 *, 0xC) == 0) {
        goto block_55;
    }
    temp_r3_11 = temp_r3_10 + 0xC;
    var_r4_3 += 1;
    var_r6_3 = temp_r3_11;
    if ((s8) M2C_FIELD(temp_r3_10, u8 *, 0xC) == 0) {
        goto block_55;
    }
    temp_r3_12 = temp_r3_11 + 0xC;
    var_r4_3 += 1;
    var_r6_3 = temp_r3_12;
    if ((s8) M2C_FIELD(temp_r3_11, u8 *, 0xC) == 0) {
        goto block_55;
    }
    temp_r3_13 = temp_r3_12 + 0xC;
    var_r4_3 += 1;
    var_r6_3 = temp_r3_13;
    if ((s8) M2C_FIELD(temp_r3_12, u8 *, 0xC) == 0) {
        goto block_55;
    }
    temp_r3_14 = temp_r3_13 + 0xC;
    var_r4_3 += 1;
    var_r6_3 = temp_r3_14;
    if ((s8) M2C_FIELD(temp_r3_13, u8 *, 0xC) == 0) {
        goto block_55;
    }
    var_r3_2 = temp_r3_14 + 0xC;
    var_r4_3 += 1;
    var_ctr_5 -= 1;
    if (var_ctr_5 != 0) {
        goto loop_46;
    }
block_55:
    if (var_r4_3 >= 0x10) {
        goto block_57;
    }
    goto block_58;
block_57:
    var_r6_3 = NULL;
block_58:
    if (var_r6_3 != NULL) {
        goto block_60;
    }
    var_r4_4 = NULL;
    goto block_73;
block_60:
    var_r7_3 = (u8 *)&lbl_8034DA78 + 0x10;
    var_r3_3 = 0;
    var_ctr_6 = 2;
loop_61:
    var_r4_4 = var_r7_3;
    if ((s8) M2C_FIELD(var_r7_3, u8 *, 0) == 0) {
        goto block_70;
    }
    temp_r7 = var_r7_3 + 0x90;
    var_r3_3 += 1;
    var_r4_4 = temp_r7;
    if ((s8) M2C_FIELD(var_r7_3, u8 *, 0x90) == 0) {
        goto block_70;
    }
    temp_r7_2 = temp_r7 + 0x90;
    var_r3_3 += 1;
    var_r4_4 = temp_r7_2;
    if ((s8) M2C_FIELD(temp_r7, u8 *, 0x90) == 0) {
        goto block_70;
    }
    temp_r7_3 = temp_r7_2 + 0x90;
    var_r3_3 += 1;
    var_r4_4 = temp_r7_3;
    if ((s8) M2C_FIELD(temp_r7_2, u8 *, 0x90) == 0) {
        goto block_70;
    }
    temp_r7_4 = temp_r7_3 + 0x90;
    var_r3_3 += 1;
    var_r4_4 = temp_r7_4;
    if ((s8) M2C_FIELD(temp_r7_3, u8 *, 0x90) == 0) {
        goto block_70;
    }
    temp_r7_5 = temp_r7_4 + 0x90;
    var_r3_3 += 1;
    var_r4_4 = temp_r7_5;
    if ((s8) M2C_FIELD(temp_r7_4, u8 *, 0x90) == 0) {
        goto block_70;
    }
    temp_r7_6 = temp_r7_5 + 0x90;
    var_r3_3 += 1;
    var_r4_4 = temp_r7_6;
    if ((s8) M2C_FIELD(temp_r7_5, u8 *, 0x90) == 0) {
        goto block_70;
    }
    temp_r7_7 = temp_r7_6 + 0x90;
    var_r3_3 += 1;
    var_r4_4 = temp_r7_7;
    if ((s8) M2C_FIELD(temp_r7_6, u8 *, 0x90) == 0) {
        goto block_70;
    }
    var_r7_3 = temp_r7_7 + 0x90;
    var_r3_3 += 1;
    var_ctr_6 -= 1;
    if (var_ctr_6 != 0) {
        goto loop_61;
    }
block_70:
    M2C_FIELD(var_r4_4, s32 *, 0x14) = (s32) M2C_FIELD(temp_r30, s32 *, 0x44);
    M2C_FIELD(var_r4_4, void **, 0x88) = var_r6_3;
    if (var_r3_3 >= 0x10) {
        goto block_72;
    }
    M2C_FIELD(var_r4_4, s8 *, 0) = 1;
    goto block_73;
block_72:
    var_r4_4 = NULL;
block_73:
    M2C_FIELD(temp_r30, void **, 0x84) = var_r4_4;
    M2C_FIELD(temp_r30, s16 *, 0x2CC) = 0;
    M2C_FIELD(temp_r30, s16 *, 0x2C8) = 0;
    M2C_FIELD(temp_r30, s16 *, 0x2CE) = 0;
    M2C_FIELD(temp_r30, s16 *, 0x2CA) = 0;
    M2C_FIELD(temp_r30, s8 *, 0x2D6) = 0;
    M2C_FIELD(temp_r30, s16 *, 0x2E8) = 0;
    M2C_FIELD(temp_r30, s16 *, 0x2EA) = -0x80;
    M2C_FIELD(temp_r30, s16 *, 0x2EC) = -0x80;
    memset(temp_r30 + 0x2D7, 0, 0x10, 0);
    M2C_FIELD(temp_r30, s8 *, 0) = 1;
    return (u32) temp_r30;
}
