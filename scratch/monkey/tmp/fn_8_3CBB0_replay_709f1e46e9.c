#include "types.h"

extern M2C_UNK __files;
__declspec(section ".data") extern u32 lbl_8_bss_10;
__declspec(section ".data") extern s32 lbl_8_bss_14;
__declspec(section ".data") extern u32 lbl_8_bss_18;
__declspec(section ".data") extern u32 lbl_8_bss_1C;
__declspec(section ".data") extern u32 lbl_8_bss_20;
extern M2C_UNK **lbl_8_bss_24;
extern M2C_UNK *lbl_8_bss_28;
extern M2C_UNK *lbl_8_bss_2C;
__declspec(section ".data") extern s32 lbl_8_bss_30;
__declspec(section ".data") extern u32 lbl_8_bss_34;
__declspec(section ".data") extern M2C_UNK lbl_8_data_994;
__declspec(section ".data") extern M2C_UNK lbl_8_data_9A0;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_284;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_2A0;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_2D0;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_304;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_330;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_364;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_B50;

void fn_8_3CBB0(void *arg0, u8 *arg1, u32 arg2, void *arg3, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7) {
    M2C_UNK *sp10;
    u32 spC;
    u32 sp8;
    M2C_UNK **temp_r4_2;
    M2C_UNK **temp_r4_4;
    M2C_UNK **var_r7;
    M2C_UNK *temp_r3_6;
    M2C_UNK *temp_r3_8;
    M2C_UNK *temp_r4_3;
    M2C_UNK *temp_r4_5;
    M2C_UNK *var_r3;
    M2C_UNK *var_r4_2;
    M2C_UNK *var_r4_3;
    M2C_UNK *var_r5_6;
    M2C_UNK *var_r7_3;
    M2C_UNK *var_r8_2;
    s32 temp_cr0_eq;
    s32 temp_cr0_gt;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r0_4;
    s32 temp_r3;
    s32 temp_r6;
    s32 temp_r7;
    s32 var_ctr_2;
    s32 var_ctr_5;
    s32 var_r3_4;
    s32 var_r5;
    s32 var_r6;
    s32 var_r6_4;
    s32 var_r7_4;
    s32 var_r8;
    u32 temp_r0_5;
    u32 temp_r0_6;
    u32 temp_r0_7;
    u32 temp_r26;
    u32 temp_r3_2;
    u32 temp_r3_3;
    u32 temp_r3_4;
    u32 temp_r3_5;
    u32 temp_r3_7;
    u32 temp_r4;
    u32 temp_r5;
    u32 temp_r5_2;
    u32 temp_r6_2;
    u32 temp_r7_2;
    u32 temp_r8;
    u32 temp_r9;
    u32 var_ctr;
    u32 var_ctr_10;
    u32 var_ctr_11;
    u32 var_ctr_3;
    u32 var_ctr_4;
    u32 var_ctr_6;
    u32 var_ctr_7;
    u32 var_ctr_8;
    u32 var_ctr_9;
    u32 var_r0;
    u32 var_r27;
    u32 var_r30;
    u32 var_r3_3;
    u32 var_r5_4;
    u8 *var_r27_2;
    u8 *var_r3_2;
    u8 *var_r4;
    u8 *var_r5_2;
    u8 *var_r5_3;
    u8 *var_r5_5;
    u8 *var_r6_2;
    u8 *var_r6_3;
    u8 *var_r7_2;

    var_r30 = arg2;
    if (var_r30 == 0) {
        goto block_126;
    }
    var_r8 = lbl_8_bss_30;
    var_r6 = 0;
    var_r7 = lbl_8_bss_24;
    var_ctr = lbl_8_bss_34;
    if ((u32) lbl_8_bss_34 <= 0U) {
        goto block_6;
    }
loop_2:
    var_r3 = *var_r7;
    var_r5 = 0;
    goto loop_4;
block_3:
    var_r3 = *var_r3;
    var_r5 += 1;
loop_4:
    if (var_r3 != NULL) {
        goto block_3;
    }
    var_r7 += 4;
    temp_r3 = 1 << (var_r8 + 1);
    var_r8 += 1;
    var_r6 += (temp_r3 + 0x10) * var_r5;
    var_ctr -= 1;
    if (var_ctr != 0U) {
        goto loop_2;
    }
block_6:
    temp_r26 = var_r6 + lbl_8_bss_1C;
    if (var_r30 > temp_r26) {
        goto block_8;
    }
    if ((u32) M2C_FIELD(arg0, u32 *, 4) <= (u32) (temp_r26 - var_r30)) {
        goto block_9;
    }
block_8:
    fn_801F7510((u32) (&__files + 0xA0), (u32) &lbl_8_rodata_B50, farg0, farg1, farg2, farg3, farg4, farg5, farg6, farg7);
    abort();
block_9:
    temp_r3_2 = M2C_FIELD(arg0, u32 *, 4);
    temp_r4 = temp_r3_2 + var_r30;
    if (temp_r4 > (u32) M2C_FIELD(arg0, u32 *, 0)) {
        goto block_40;
    }
    var_r4 = arg3;
    var_r3_2 = M2C_FIELD(arg0, M2C_UNK **, 8) + (temp_r3_2 * 0x30);
    temp_r9 = (var_r3_2 - arg1) / 48;
    temp_cr0_gt = var_r30 > temp_r9;
    if (temp_cr0_gt == 0) {
        goto block_20;
    }
    var_r5_2 = var_r3_2;
    var_ctr_2 = var_r30 - temp_r9;
    if (temp_cr0_gt == 0) {
        goto block_15;
    }
loop_12:
    if (var_r5_2 == NULL) {
        goto block_14;
    }
    M2C_FIELD(var_r5_2, M2C_UNK **, 8) = &lbl_8_data_9A0;
    M2C_FIELD(var_r5_2, M2C_UNK **, 0) = (M2C_UNK *) M2C_FIELD(arg3, M2C_UNK **, 0);
    M2C_FIELD(var_r5_2, s32 *, 4) = (s32) M2C_FIELD(arg3, s32 *, 4);
    M2C_FIELD(var_r5_2, M2C_UNK **, 8) = &lbl_8_data_994;
    M2C_FIELD(var_r5_2, s32 *, 0xC) = (s32) M2C_FIELD(arg3, s32 *, 0xC);
    M2C_FIELD(var_r5_2, s32 *, 0x10) = (s32) M2C_FIELD(arg3, s32 *, 0x10);
    M2C_FIELD(var_r5_2, s32 *, 0x14) = (s32) M2C_FIELD(arg3, s32 *, 0x14);
    M2C_FIELD(var_r5_2, s32 *, 0x18) = (s32) M2C_FIELD(arg3, s32 *, 0x18);
    M2C_FIELD(var_r5_2, s32 *, 0x1C) = (s32) M2C_FIELD(arg3, s32 *, 0x1C);
    M2C_FIELD(var_r5_2, u8 *, 0x20) = (u8) M2C_FIELD(arg3, u8 *, 0x20);
    M2C_FIELD(var_r5_2, s32 *, 0x24) = (s32) M2C_FIELD(arg3, s32 *, 0x24);
    M2C_FIELD(var_r5_2, s32 *, 0x28) = (s32) M2C_FIELD(arg3, s32 *, 0x28);
    M2C_FIELD(var_r5_2, s32 *, 0x2C) = (s32) M2C_FIELD(arg3, s32 *, 0x2C);
block_14:
    var_r5_2 += 0x30;
    var_r30 -= 1;
    M2C_FIELD(arg0, u32 *, 4) = (u32) (M2C_FIELD(arg0, u32 *, 4) + 1);
    var_ctr_2 -= 1;
    if (var_ctr_2 != 0) {
        goto loop_12;
    }
block_15:
    var_r7_2 = arg1;
    var_ctr_3 = (u32) ((var_r3_2 + 0x2F) - arg1) / 48U;
    if (arg1 >= var_r3_2) {
        goto block_33;
    }
loop_16:
    if (var_r5_2 == NULL) {
        goto block_18;
    }
    M2C_FIELD(var_r5_2, M2C_UNK **, 8) = &lbl_8_data_9A0;
    M2C_FIELD(var_r5_2, s32 *, 0) = (s32) M2C_FIELD(var_r7_2, s32 *, 0);
    M2C_FIELD(var_r5_2, s32 *, 4) = (s32) M2C_FIELD(var_r7_2, s32 *, 4);
    M2C_FIELD(var_r5_2, M2C_UNK **, 8) = &lbl_8_data_994;
    M2C_FIELD(var_r5_2, s32 *, 0xC) = (s32) M2C_FIELD(var_r7_2, s32 *, 0xC);
    M2C_FIELD(var_r5_2, s32 *, 0x10) = (s32) M2C_FIELD(var_r7_2, s32 *, 0x10);
    M2C_FIELD(var_r5_2, s32 *, 0x14) = (s32) M2C_FIELD(var_r7_2, s32 *, 0x14);
    M2C_FIELD(var_r5_2, s32 *, 0x18) = (s32) M2C_FIELD(var_r7_2, s32 *, 0x18);
    M2C_FIELD(var_r5_2, s32 *, 0x1C) = (s32) M2C_FIELD(var_r7_2, s32 *, 0x1C);
    M2C_FIELD(var_r5_2, u8 *, 0x20) = (u8) M2C_FIELD(var_r7_2, u8 *, 0x20);
    M2C_FIELD(var_r5_2, s32 *, 0x24) = (s32) M2C_FIELD(var_r7_2, s32 *, 0x24);
    M2C_FIELD(var_r5_2, s32 *, 0x28) = (s32) M2C_FIELD(var_r7_2, s32 *, 0x28);
    M2C_FIELD(var_r5_2, s32 *, 0x2C) = (s32) M2C_FIELD(var_r7_2, s32 *, 0x2C);
block_18:
    var_r7_2 += 0x30;
    var_r5_2 += 0x30;
    M2C_FIELD(arg0, u32 *, 4) = (u32) (M2C_FIELD(arg0, u32 *, 4) + 1);
    var_ctr_3 -= 1;
    if (var_ctr_3 != 0) {
        goto loop_16;
    }
    goto block_33;
block_20:
    temp_r0 = var_r30 * 0x30;
    var_r6_2 = var_r3_2;
    var_r5_3 = var_r3_2 - temp_r0;
    var_ctr_4 = (u32) ((var_r3_2 + 0x2F) - var_r5_3) / 48U;
    if (var_r5_3 >= var_r3_2) {
        goto block_24;
    }
loop_21:
    if (var_r6_2 == NULL) {
        goto block_23;
    }
    M2C_FIELD(var_r6_2, M2C_UNK **, 8) = &lbl_8_data_9A0;
    M2C_FIELD(var_r6_2, s32 *, 0) = (s32) M2C_FIELD(var_r5_3, s32 *, 0);
    M2C_FIELD(var_r6_2, s32 *, 4) = (s32) M2C_FIELD(var_r5_3, s32 *, 4);
    M2C_FIELD(var_r6_2, M2C_UNK **, 8) = &lbl_8_data_994;
    M2C_FIELD(var_r6_2, s32 *, 0xC) = (s32) M2C_FIELD(var_r5_3, s32 *, 0xC);
    M2C_FIELD(var_r6_2, s32 *, 0x10) = (s32) M2C_FIELD(var_r5_3, s32 *, 0x10);
    M2C_FIELD(var_r6_2, s32 *, 0x14) = (s32) M2C_FIELD(var_r5_3, s32 *, 0x14);
    M2C_FIELD(var_r6_2, s32 *, 0x18) = (s32) M2C_FIELD(var_r5_3, s32 *, 0x18);
    M2C_FIELD(var_r6_2, s32 *, 0x1C) = (s32) M2C_FIELD(var_r5_3, s32 *, 0x1C);
    M2C_FIELD(var_r6_2, u8 *, 0x20) = (u8) M2C_FIELD(var_r5_3, u8 *, 0x20);
    M2C_FIELD(var_r6_2, s32 *, 0x24) = (s32) M2C_FIELD(var_r5_3, s32 *, 0x24);
    M2C_FIELD(var_r6_2, s32 *, 0x28) = (s32) M2C_FIELD(var_r5_3, s32 *, 0x28);
    M2C_FIELD(var_r6_2, s32 *, 0x2C) = (s32) M2C_FIELD(var_r5_3, s32 *, 0x2C);
block_23:
    var_r5_3 += 0x30;
    var_r6_2 += 0x30;
    M2C_FIELD(arg0, u32 *, 4) = (u32) (M2C_FIELD(arg0, u32 *, 4) + 1);
    var_ctr_4 -= 1;
    if (var_ctr_4 != 0) {
        goto loop_21;
    }
block_24:
    temp_r6 = (temp_r9 - var_r30) * 0x30;
    if ((u32) (var_r3_2 - temp_r6) > arg3) {
        goto block_27;
    }
    if (arg3 >= var_r3_2) {
        goto block_27;
    }
    var_r4 += temp_r0;
block_27:
    var_r6_3 = arg1 + temp_r6;
    temp_r5 = (var_r6_3 + 0x2F) - arg1;
    var_r5_4 = temp_r5 / 48U;
    if (var_r6_3 <= arg1) {
        goto block_33;
    }
    temp_r0_2 = temp_r5 / 96;
    var_ctr_5 = temp_r0_2;
    if (temp_r0_2 == 0) {
        goto block_31;
    }
loop_29:
    M2C_FIELD(var_r3_2, s32 *, -0x30) = (s32) M2C_FIELD(var_r6_3, s32 *, -0x30);
    M2C_FIELD(var_r3_2, s32 *, -0x2C) = (s32) M2C_FIELD(var_r6_3, s32 *, -0x2C);
    M2C_FIELD(var_r3_2, s32 *, -0x24) = (s32) M2C_FIELD(var_r6_3, s32 *, -0x24);
    M2C_FIELD(var_r3_2, s32 *, -0x20) = (s32) M2C_FIELD(var_r6_3, s32 *, -0x20);
    M2C_FIELD(var_r3_2, s32 *, -0x1C) = (s32) M2C_FIELD(var_r6_3, s32 *, -0x1C);
    M2C_FIELD(var_r3_2, s32 *, -0x18) = (s32) M2C_FIELD(var_r6_3, s32 *, -0x18);
    M2C_FIELD(var_r3_2, s32 *, -0x14) = (s32) M2C_FIELD(var_r6_3, s32 *, -0x14);
    M2C_FIELD(var_r3_2, u8 *, -0x10) = (u8) M2C_FIELD(var_r6_3, u8 *, -0x10);
    M2C_FIELD(var_r3_2, s32 *, -0xC) = (s32) M2C_FIELD(var_r6_3, s32 *, -0xC);
    M2C_FIELD(var_r3_2, s32 *, -8) = (s32) M2C_FIELD(var_r6_3, s32 *, -8);
    M2C_FIELD(var_r3_2, s32 *, -4) = (s32) M2C_FIELD(var_r6_3, s32 *, -4);
    M2C_FIELD(var_r3_2, s32 *, -0x60) = (s32) M2C_FIELD(var_r6_3, s32 *, -0x60);
    M2C_FIELD(var_r3_2, s32 *, -0x5C) = (s32) M2C_FIELD(var_r6_3, s32 *, -0x5C);
    M2C_FIELD(var_r3_2, s32 *, -0x54) = (s32) M2C_FIELD(var_r6_3, s32 *, -0x54);
    M2C_FIELD(var_r3_2, s32 *, -0x50) = (s32) M2C_FIELD(var_r6_3, s32 *, -0x50);
    M2C_FIELD(var_r3_2, s32 *, -0x4C) = (s32) M2C_FIELD(var_r6_3, s32 *, -0x4C);
    M2C_FIELD(var_r3_2, s32 *, -0x48) = (s32) M2C_FIELD(var_r6_3, s32 *, -0x48);
    M2C_FIELD(var_r3_2, s32 *, -0x44) = (s32) M2C_FIELD(var_r6_3, s32 *, -0x44);
    M2C_FIELD(var_r3_2, u8 *, -0x40) = (u8) M2C_FIELD(var_r6_3, u8 *, -0x40);
    M2C_FIELD(var_r3_2, s32 *, -0x3C) = (s32) M2C_FIELD(var_r6_3, s32 *, -0x3C);
    M2C_FIELD(var_r3_2, s32 *, -0x38) = (s32) M2C_FIELD(var_r6_3, s32 *, -0x38);
    temp_r0_3 = M2C_FIELD(var_r6_3, s32 *, -0x34);
    var_r6_3 -= 0x60;
    M2C_FIELD(var_r3_2, s32 *, -0x34) = temp_r0_3;
    var_r3_2 -= 0x60;
    var_ctr_5 -= 1;
    if (var_ctr_5 != 0) {
        goto loop_29;
    }
    var_r5_4 &= 1;
    if (var_r5_4 == 0) {
        goto block_33;
    }
block_31:
    var_ctr_6 = var_r5_4;
loop_32:
    M2C_FIELD(var_r3_2, s32 *, -0x30) = (s32) M2C_FIELD(var_r6_3, s32 *, -0x30);
    M2C_FIELD(var_r3_2, s32 *, -0x2C) = (s32) M2C_FIELD(var_r6_3, s32 *, -0x2C);
    M2C_FIELD(var_r3_2, s32 *, -0x24) = (s32) M2C_FIELD(var_r6_3, s32 *, -0x24);
    M2C_FIELD(var_r3_2, s32 *, -0x20) = (s32) M2C_FIELD(var_r6_3, s32 *, -0x20);
    M2C_FIELD(var_r3_2, s32 *, -0x1C) = (s32) M2C_FIELD(var_r6_3, s32 *, -0x1C);
    M2C_FIELD(var_r3_2, s32 *, -0x18) = (s32) M2C_FIELD(var_r6_3, s32 *, -0x18);
    M2C_FIELD(var_r3_2, s32 *, -0x14) = (s32) M2C_FIELD(var_r6_3, s32 *, -0x14);
    M2C_FIELD(var_r3_2, u8 *, -0x10) = (u8) M2C_FIELD(var_r6_3, u8 *, -0x10);
    M2C_FIELD(var_r3_2, s32 *, -0xC) = (s32) M2C_FIELD(var_r6_3, s32 *, -0xC);
    M2C_FIELD(var_r3_2, s32 *, -8) = (s32) M2C_FIELD(var_r6_3, s32 *, -8);
    temp_r0_4 = M2C_FIELD(var_r6_3, s32 *, -4);
    var_r6_3 -= 0x30;
    M2C_FIELD(var_r3_2, s32 *, -4) = temp_r0_4;
    var_r3_2 -= 0x30;
    var_ctr_6 -= 1;
    if (var_ctr_6 != 0) {
        goto loop_32;
    }
block_33:
    var_r5_5 = arg1;
    var_r3_3 = var_r30;
    if (var_r30 == 0) {
        goto block_126;
    }
    temp_r0_5 = var_r30 >> 1U;
    var_ctr_7 = temp_r0_5;
    if (temp_r0_5 == 0) {
        goto block_37;
    }
loop_35:
    M2C_FIELD(var_r5_5, s32 *, 0) = (s32) M2C_FIELD(var_r4, s32 *, 0);
    M2C_FIELD(var_r5_5, s32 *, 4) = (s32) M2C_FIELD(var_r4, s32 *, 4);
    M2C_FIELD(var_r5_5, s32 *, 0xC) = (s32) M2C_FIELD(var_r4, s32 *, 0xC);
    M2C_FIELD(var_r5_5, s32 *, 0x10) = (s32) M2C_FIELD(var_r4, s32 *, 0x10);
    M2C_FIELD(var_r5_5, s32 *, 0x14) = (s32) M2C_FIELD(var_r4, s32 *, 0x14);
    M2C_FIELD(var_r5_5, s32 *, 0x18) = (s32) M2C_FIELD(var_r4, s32 *, 0x18);
    M2C_FIELD(var_r5_5, s32 *, 0x1C) = (s32) M2C_FIELD(var_r4, s32 *, 0x1C);
    M2C_FIELD(var_r5_5, u8 *, 0x20) = (u8) M2C_FIELD(var_r4, u8 *, 0x20);
    M2C_FIELD(var_r5_5, s32 *, 0x24) = (s32) M2C_FIELD(var_r4, s32 *, 0x24);
    M2C_FIELD(var_r5_5, s32 *, 0x28) = (s32) M2C_FIELD(var_r4, s32 *, 0x28);
    M2C_FIELD(var_r5_5, s32 *, 0x2C) = (s32) M2C_FIELD(var_r4, s32 *, 0x2C);
    M2C_FIELD(var_r5_5, s32 *, 0x30) = (s32) M2C_FIELD(var_r4, s32 *, 0);
    M2C_FIELD(var_r5_5, s32 *, 0x34) = (s32) M2C_FIELD(var_r4, s32 *, 4);
    M2C_FIELD(var_r5_5, s32 *, 0x3C) = (s32) M2C_FIELD(var_r4, s32 *, 0xC);
    M2C_FIELD(var_r5_5, s32 *, 0x40) = (s32) M2C_FIELD(var_r4, s32 *, 0x10);
    M2C_FIELD(var_r5_5, s32 *, 0x44) = (s32) M2C_FIELD(var_r4, s32 *, 0x14);
    M2C_FIELD(var_r5_5, s32 *, 0x48) = (s32) M2C_FIELD(var_r4, s32 *, 0x18);
    M2C_FIELD(var_r5_5, s32 *, 0x4C) = (s32) M2C_FIELD(var_r4, s32 *, 0x1C);
    M2C_FIELD(var_r5_5, u8 *, 0x50) = (u8) M2C_FIELD(var_r4, u8 *, 0x20);
    M2C_FIELD(var_r5_5, s32 *, 0x54) = (s32) M2C_FIELD(var_r4, s32 *, 0x24);
    M2C_FIELD(var_r5_5, s32 *, 0x58) = (s32) M2C_FIELD(var_r4, s32 *, 0x28);
    M2C_FIELD(var_r5_5, s32 *, 0x5C) = (s32) M2C_FIELD(var_r4, s32 *, 0x2C);
    var_r5_5 += 0x60;
    var_ctr_7 -= 1;
    if (var_ctr_7 != 0) {
        goto loop_35;
    }
    var_r3_3 &= 1;
    if (var_r3_3 == 0) {
        goto block_126;
    }
block_37:
    var_ctr_8 = var_r3_3;
loop_38:
    M2C_FIELD(var_r5_5, s32 *, 0) = (s32) M2C_FIELD(var_r4, s32 *, 0);
    M2C_FIELD(var_r5_5, s32 *, 4) = (s32) M2C_FIELD(var_r4, s32 *, 4);
    M2C_FIELD(var_r5_5, s32 *, 0xC) = (s32) M2C_FIELD(var_r4, s32 *, 0xC);
    M2C_FIELD(var_r5_5, s32 *, 0x10) = (s32) M2C_FIELD(var_r4, s32 *, 0x10);
    M2C_FIELD(var_r5_5, s32 *, 0x14) = (s32) M2C_FIELD(var_r4, s32 *, 0x14);
    M2C_FIELD(var_r5_5, s32 *, 0x18) = (s32) M2C_FIELD(var_r4, s32 *, 0x18);
    M2C_FIELD(var_r5_5, s32 *, 0x1C) = (s32) M2C_FIELD(var_r4, s32 *, 0x1C);
    M2C_FIELD(var_r5_5, u8 *, 0x20) = (u8) M2C_FIELD(var_r4, u8 *, 0x20);
    M2C_FIELD(var_r5_5, s32 *, 0x24) = (s32) M2C_FIELD(var_r4, s32 *, 0x24);
    M2C_FIELD(var_r5_5, s32 *, 0x28) = (s32) M2C_FIELD(var_r4, s32 *, 0x28);
    M2C_FIELD(var_r5_5, s32 *, 0x2C) = (s32) M2C_FIELD(var_r4, s32 *, 0x2C);
    var_r5_5 += 0x30;
    var_ctr_8 -= 1;
    if (var_ctr_8 != 0) {
        goto loop_38;
    }
    return;
block_40:
    var_r0 = 1;
    sp8 = 0;
    spC = 0;
    sp10 = NULL;
    temp_r3_3 = M2C_FIELD(arg0, u32 *, 0);
    if (temp_r3_3 == 0) {
        goto block_42;
    }
    var_r0 = temp_r3_3;
block_42:
    var_r27 = var_r0;
    goto loop_46;
block_43:
    if (var_r27 >= (u32) (temp_r26 >> 1U)) {
        goto block_45;
    }
    var_r27 *= 2;
    goto loop_46;
block_45:
    var_r27 = temp_r26;
loop_46:
    if (temp_r4 > var_r27) {
        goto block_43;
    }
    temp_r5_2 = var_r27 * 0x30;
    if (temp_r5_2 != 0) {
        goto block_49;
    }
    fn_801F75F0((u32) &lbl_8_rodata_284, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    var_r7_3 = NULL;
    goto block_85;
block_49:
    temp_r0_6 = (u32) (temp_r5_2 - 1) >> lbl_8_bss_30;
    if (temp_r0_6 != 0) {
        goto block_51;
    }
    var_r3_4 = 0;
    goto block_53;
block_51:
    var_r3_4 = 0x1F - CLZ(temp_r0_6);
    if (var_r3_4 < (s32) lbl_8_bss_34) {
        goto block_53;
    }
    var_r3_4 = -1;
block_53:
    if (var_r3_4 == -1) {
        goto block_59;
    }
    var_r4_2 = lbl_8_bss_24[var_r3_4];
    if (var_r4_2 == NULL) {
        goto block_59;
    }
    if (var_r4_2 < (u32) lbl_8_bss_10) {
        goto block_57;
    }
    if (var_r4_2 < (u32) (lbl_8_bss_10 + lbl_8_bss_14)) {
        goto block_58;
    }
block_57:
    fn_801F75F0((u32) &lbl_8_rodata_2A0, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    var_r7_3 = NULL;
    goto block_85;
block_58:
    lbl_8_bss_24[var_r3_4] = *var_r4_2;
    goto block_79;
block_59:
    var_r4_2 = (M2C_UNK *) lbl_8_bss_18;
    var_r7_4 = 1 << (lbl_8_bss_30 + (var_r3_4 + 1));
    if (var_r3_4 != -1) {
        goto block_61;
    }
    var_r7_4 = (temp_r5_2 + 0xF) & 0xFFFFFFF0;
block_61:
    temp_r0_7 = var_r7_4 + 0x10;
    if (temp_r0_7 <= (u32) lbl_8_bss_1C) {
        goto block_77;
    }
    var_r8_2 = lbl_8_bss_28;
    goto loop_74;
block_63:
    temp_r7 = M2C_FIELD(var_r8_2, s32 *, 8);
    temp_r6_2 = (((temp_r7 + 0xF) & 0xFFFFFFF0) + 0x10) - temp_r0_7;
    if (temp_r6_2 != 0U) {
        goto block_71;
    }
    temp_r4_2 = M2C_FIELD(var_r8_2, M2C_UNK ***, 4);
    if (temp_r4_2 == NULL) {
        goto block_66;
    }
    *temp_r4_2 = M2C_FIELD(var_r8_2, M2C_UNK **, 0);
block_66:
    temp_r4_3 = M2C_FIELD(var_r8_2, M2C_UNK **, 0);
    if (temp_r4_3 == NULL) {
        goto block_68;
    }
    M2C_FIELD(temp_r4_3, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(var_r8_2, M2C_UNK ***, 4);
block_68:
    if ((M2C_UNK *) lbl_8_bss_28 != var_r8_2) {
        goto block_70;
    }
    lbl_8_bss_28 = M2C_FIELD(var_r8_2, M2C_UNK **, 0);
block_70:
    var_r4_2 = (M2C_UNK *) var_r8_2;
    goto block_75;
block_71:
    if (temp_r6_2 <= 0x10U) {
        goto block_73;
    }
    var_r4_2 = var_r8_2 + temp_r6_2;
    M2C_FIELD(var_r8_2, s32 *, 8) = (s32) (temp_r7 - temp_r0_7);
    goto block_75;
block_73:
    var_r8_2 = M2C_FIELD(var_r8_2, M2C_UNK **, 0);
loop_74:
    if (var_r8_2 != NULL) {
        goto block_63;
    }
block_75:
    if (var_r8_2 != NULL) {
        goto block_79;
    }
    fn_801F75F0((u32) &lbl_8_rodata_2D0, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    var_r7_3 = NULL;
    goto block_85;
block_77:
    temp_r8 = lbl_8_bss_1C - temp_r0_7;
    lbl_8_bss_1C = temp_r8;
    lbl_8_bss_18 += temp_r0_7;
    if (temp_r8 >= (u32) lbl_8_bss_20) {
        goto block_79;
    }
    lbl_8_bss_20 = temp_r8;
block_79:
    if (var_r3_4 != -1) {
        goto block_81;
    }
    M2C_FIELD(var_r4_2, u32 *, 8) = temp_r5_2;
    goto block_82;
block_81:
    M2C_FIELD(var_r4_2, u32 *, 8) = (u32) var_r3_4;
block_82:
    M2C_FIELD(var_r4_2, s32 *, 4) = 0;
    if ((M2C_UNK *) lbl_8_bss_2C == NULL) {
        goto block_84;
    }
    M2C_FIELD(lbl_8_bss_2C, M2C_UNK **, 4) = var_r4_2;
block_84:
    var_r7_3 = var_r4_2 + 0x10;
    M2C_FIELD(var_r4_2, M2C_UNK **, 0) = (M2C_UNK *) lbl_8_bss_2C;
    lbl_8_bss_2C = (M2C_UNK *) var_r4_2;
    M2C_FIELD(var_r4_2, s32 *, 0xC) = 0;
block_85:
    sp10 = var_r7_3;
    var_r4_3 = var_r7_3;
    sp8 = var_r27;
    var_r5_6 = M2C_FIELD(arg0, M2C_UNK **, 8);
    temp_r3_4 = var_r5_6 + (M2C_FIELD(arg0, u32 *, 4) * 0x30);
    var_ctr_9 = (u32) ((arg1 + 0x2F) - var_r5_6) / 48U;
    if (var_r5_6 >= arg1) {
        goto block_89;
    }
loop_86:
    if (var_r4_3 == NULL) {
        goto block_88;
    }
    M2C_FIELD(var_r4_3, M2C_UNK **, 8) = &lbl_8_data_9A0;
    M2C_FIELD(var_r4_3, M2C_UNK **, 0) = M2C_FIELD(var_r5_6, M2C_UNK **, 0);
    M2C_FIELD(var_r4_3, s32 *, 4) = (s32) M2C_FIELD(var_r5_6, s32 *, 4);
    M2C_FIELD(var_r4_3, M2C_UNK **, 8) = &lbl_8_data_994;
    M2C_FIELD(var_r4_3, s32 *, 0xC) = (s32) M2C_FIELD(var_r5_6, s32 *, 0xC);
    M2C_FIELD(var_r4_3, s32 *, 0x10) = (s32) M2C_FIELD(var_r5_6, s32 *, 0x10);
    M2C_FIELD(var_r4_3, s32 *, 0x14) = (s32) M2C_FIELD(var_r5_6, s32 *, 0x14);
    M2C_FIELD(var_r4_3, s32 *, 0x18) = (s32) M2C_FIELD(var_r5_6, s32 *, 0x18);
    M2C_FIELD(var_r4_3, s32 *, 0x1C) = (s32) M2C_FIELD(var_r5_6, s32 *, 0x1C);
    M2C_FIELD(var_r4_3, u8 *, 0x20) = (u8) M2C_FIELD(var_r5_6, u8 *, 0x20);
    M2C_FIELD(var_r4_3, s32 *, 0x24) = (s32) M2C_FIELD(var_r5_6, s32 *, 0x24);
    M2C_FIELD(var_r4_3, s32 *, 0x28) = (s32) M2C_FIELD(var_r5_6, s32 *, 0x28);
    M2C_FIELD(var_r4_3, s32 *, 0x2C) = (s32) M2C_FIELD(var_r5_6, s32 *, 0x2C);
block_88:
    var_r5_6 += 0x30;
    var_r4_3 += 0x30;
    spC += 1;
    var_ctr_9 -= 1;
    if (var_ctr_9 != 0) {
        goto loop_86;
    }
block_89:
    var_ctr_10 = var_r30;
    if (var_r30 == 0) {
        goto block_93;
    }
loop_90:
    if (var_r4_3 == NULL) {
        goto block_92;
    }
    M2C_FIELD(var_r4_3, M2C_UNK **, 8) = &lbl_8_data_9A0;
    M2C_FIELD(var_r4_3, M2C_UNK **, 0) = M2C_FIELD(arg3, M2C_UNK **, 0);
    M2C_FIELD(var_r4_3, s32 *, 4) = (s32) M2C_FIELD(arg3, s32 *, 4);
    M2C_FIELD(var_r4_3, M2C_UNK **, 8) = &lbl_8_data_994;
    M2C_FIELD(var_r4_3, s32 *, 0xC) = (s32) M2C_FIELD(arg3, s32 *, 0xC);
    M2C_FIELD(var_r4_3, s32 *, 0x10) = (s32) M2C_FIELD(arg3, s32 *, 0x10);
    M2C_FIELD(var_r4_3, s32 *, 0x14) = (s32) M2C_FIELD(arg3, s32 *, 0x14);
    M2C_FIELD(var_r4_3, s32 *, 0x18) = (s32) M2C_FIELD(arg3, s32 *, 0x18);
    M2C_FIELD(var_r4_3, s32 *, 0x1C) = (s32) M2C_FIELD(arg3, s32 *, 0x1C);
    M2C_FIELD(var_r4_3, u8 *, 0x20) = (u8) M2C_FIELD(arg3, u8 *, 0x20);
    M2C_FIELD(var_r4_3, s32 *, 0x24) = (s32) M2C_FIELD(arg3, s32 *, 0x24);
    M2C_FIELD(var_r4_3, s32 *, 0x28) = (s32) M2C_FIELD(arg3, s32 *, 0x28);
    M2C_FIELD(var_r4_3, s32 *, 0x2C) = (s32) M2C_FIELD(arg3, s32 *, 0x2C);
block_92:
    var_r4_3 += 0x30;
    spC += 1;
    var_ctr_10 -= 1;
    if (var_ctr_10 != 0) {
        goto loop_90;
    }
block_93:
    var_ctr_11 = (u32) ((temp_r3_4 + 0x2F) - var_r5_6) / 48U;
    if (var_r5_6 >= temp_r3_4) {
        goto block_97;
    }
loop_94:
    if (var_r4_3 == NULL) {
        goto block_96;
    }
    M2C_FIELD(var_r4_3, M2C_UNK **, 8) = &lbl_8_data_9A0;
    M2C_FIELD(var_r4_3, M2C_UNK **, 0) = M2C_FIELD(var_r5_6, M2C_UNK **, 0);
    M2C_FIELD(var_r4_3, s32 *, 4) = (s32) M2C_FIELD(var_r5_6, s32 *, 4);
    M2C_FIELD(var_r4_3, M2C_UNK **, 8) = &lbl_8_data_994;
    M2C_FIELD(var_r4_3, s32 *, 0xC) = (s32) M2C_FIELD(var_r5_6, s32 *, 0xC);
    M2C_FIELD(var_r4_3, s32 *, 0x10) = (s32) M2C_FIELD(var_r5_6, s32 *, 0x10);
    M2C_FIELD(var_r4_3, s32 *, 0x14) = (s32) M2C_FIELD(var_r5_6, s32 *, 0x14);
    M2C_FIELD(var_r4_3, s32 *, 0x18) = (s32) M2C_FIELD(var_r5_6, s32 *, 0x18);
    M2C_FIELD(var_r4_3, s32 *, 0x1C) = (s32) M2C_FIELD(var_r5_6, s32 *, 0x1C);
    M2C_FIELD(var_r4_3, u8 *, 0x20) = (u8) M2C_FIELD(var_r5_6, u8 *, 0x20);
    M2C_FIELD(var_r4_3, s32 *, 0x24) = (s32) M2C_FIELD(var_r5_6, s32 *, 0x24);
    M2C_FIELD(var_r4_3, s32 *, 0x28) = (s32) M2C_FIELD(var_r5_6, s32 *, 0x28);
    M2C_FIELD(var_r4_3, s32 *, 0x2C) = (s32) M2C_FIELD(var_r5_6, s32 *, 0x2C);
block_96:
    var_r5_6 += 0x30;
    var_r4_3 += 0x30;
    spC += 1;
    var_ctr_11 -= 1;
    if (var_ctr_11 != 0) {
        goto loop_94;
    }
block_97:
    if (&sp8 == arg0) {
        goto block_99;
    }
    temp_r3_5 = sp8;
    sp8 = M2C_FIELD(arg0, u32 *, 0);
    M2C_FIELD(arg0, u32 *, 0) = temp_r3_5;
    temp_r3_6 = sp10;
    sp10 = M2C_FIELD(arg0, M2C_UNK **, 8);
    M2C_FIELD(arg0, M2C_UNK **, 8) = temp_r3_6;
    temp_r3_7 = spC;
    spC = M2C_FIELD(arg0, u32 *, 4);
    M2C_FIELD(arg0, u32 *, 4) = temp_r3_7;
block_99:
    var_r27_2 = sp10 + (spC * 0x30);
    goto loop_101;
block_100:
    var_r27_2 -= 0x30;
    M2C_FIELD(M2C_FIELD(var_r27_2, void **, 8), M2C_UNK (**)(void *, M2C_UNK), 8)(var_r27_2, -1);
loop_101:
    if (var_r27_2 > sp10) {
        goto block_100;
    }
    spC = 0;
    temp_cr0_eq = sp10 == NULL;
    if (temp_cr0_eq != 0) {
        goto block_126;
    }
    if (temp_cr0_eq != 0) {
        goto block_126;
    }
    temp_r3_8 = sp10 - 0x10;
    if (!((s32) temp_r3_8 & 0xF)) {
        goto block_106;
    }
    fn_801F75F0((u32) &lbl_8_rodata_304, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    return;
block_106:
    if ((s32) M2C_FIELD(temp_r3_8, s32 *, 0xC) == 0) {
        goto block_108;
    }
    fn_801F75F0((u32) &lbl_8_rodata_330, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    return;
block_108:
    if (sp10 < (u32) lbl_8_bss_10) {
        goto block_110;
    }
    if (sp10 < (u32) (lbl_8_bss_10 + lbl_8_bss_14)) {
        goto block_111;
    }
block_110:
    fn_801F75F0((u32) &lbl_8_rodata_364, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    return;
block_111:
    temp_r4_4 = M2C_FIELD(temp_r3_8, M2C_UNK ***, 4);
    if (temp_r4_4 == NULL) {
        goto block_113;
    }
    *temp_r4_4 = M2C_FIELD(temp_r3_8, M2C_UNK **, 0);
block_113:
    temp_r4_5 = M2C_FIELD(temp_r3_8, M2C_UNK **, 0);
    if (temp_r4_5 == NULL) {
        goto block_115;
    }
    M2C_FIELD(temp_r4_5, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_8, M2C_UNK ***, 4);
block_115:
    if ((M2C_UNK *) lbl_8_bss_2C != temp_r3_8) {
        goto block_117;
    }
    lbl_8_bss_2C = (M2C_UNK *) M2C_FIELD(temp_r3_8, M2C_UNK **, 0);
block_117:
    temp_r7_2 = M2C_FIELD(temp_r3_8, u32 *, 8);
    var_r6_4 = (1 << (temp_r7_2 + (lbl_8_bss_30 + 1))) + 0x10;
    if (temp_r7_2 < (u32) lbl_8_bss_34) {
        goto block_119;
    }
    var_r6_4 = ((temp_r7_2 + 0xF) & 0xFFFFFFF0) + 0x10;
block_119:
    if ((u32) lbl_8_bss_18 != (u32) (temp_r3_8 + var_r6_4)) {
        goto block_121;
    }
    lbl_8_bss_18 = (u32) temp_r3_8;
    lbl_8_bss_1C += var_r6_4;
    return;
block_121:
    if (temp_r7_2 < (u32) lbl_8_bss_34) {
        goto block_125;
    }
    if ((M2C_UNK *) lbl_8_bss_28 == NULL) {
        goto block_124;
    }
    M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3_8;
block_124:
    M2C_FIELD(temp_r3_8, M2C_UNK ***, 4) = NULL;
    M2C_FIELD(temp_r3_8, M2C_UNK **, 0) = (M2C_UNK *) lbl_8_bss_28;
    lbl_8_bss_28 = (M2C_UNK *) temp_r3_8;
    return;
block_125:
    M2C_FIELD(temp_r3_8, M2C_UNK **, 0) = lbl_8_bss_24[temp_r7_2];
    lbl_8_bss_24[M2C_FIELD(temp_r3_8, u32 *, 8)] = temp_r3_8;
block_126:
    return;
}