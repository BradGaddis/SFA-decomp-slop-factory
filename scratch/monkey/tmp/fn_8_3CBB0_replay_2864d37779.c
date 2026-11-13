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
    if (var_r30 != 0) {
        var_r8 = lbl_8_bss_30;
        var_r6 = 0;
        var_r7 = lbl_8_bss_24;
        var_ctr = lbl_8_bss_34;
        if ((u32) lbl_8_bss_34 > 0U) {
            do {
                var_r3 = *var_r7;
                var_r5 = 0;
loop_4:
                if (var_r3 != NULL) {
                    var_r3 = *var_r3;
                    var_r5 += 1;
                    goto loop_4;
                }
                var_r7 += 4;
                temp_r3 = 1 << (var_r8 + 1);
                var_r8 += 1;
                var_r6 += (temp_r3 + 0x10) * var_r5;
                var_ctr -= 1;
            } while (var_ctr != 0U);
        }
        temp_r26 = var_r6 + lbl_8_bss_1C;
        if (var_r30 <= temp_r26) {
            if ((u32) M2C_FIELD(arg0, u32 *, 4) > (u32) (temp_r26 - var_r30)) {
                goto block_8;
            }
        } else {
block_8:
            fn_801F7510((u32) (&__files + 0xA0), (u32) &lbl_8_rodata_B50, farg0, farg1, farg2, farg3, farg4, farg5, farg6, farg7);
            abort();
        }
        temp_r3_2 = M2C_FIELD(arg0, u32 *, 4);
        temp_r4 = temp_r3_2 + var_r30;
        if (temp_r4 <= (u32) M2C_FIELD(arg0, u32 *, 0)) {
            var_r4 = arg3;
            var_r3_2 = M2C_FIELD(arg0, M2C_UNK **, 8) + (temp_r3_2 * 0x30);
            temp_r9 = (var_r3_2 - arg1) / 48;
            temp_cr0_gt = var_r30 > temp_r9;
            if (temp_cr0_gt != 0) {
                var_r5_2 = var_r3_2;
                var_ctr_2 = var_r30 - temp_r9;
                if (temp_cr0_gt != 0) {
                    do {
                        if (var_r5_2 != NULL) {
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
                        }
                        var_r5_2 += 0x30;
                        var_r30 -= 1;
                        M2C_FIELD(arg0, u32 *, 4) = (u32) (M2C_FIELD(arg0, u32 *, 4) + 1);
                        var_ctr_2 -= 1;
                    } while (var_ctr_2 != 0);
                }
                var_r7_2 = arg1;
                var_ctr_3 = (u32) ((var_r3_2 + 0x2F) - arg1) / 48U;
                if (arg1 < var_r3_2) {
                    do {
                        if (var_r5_2 != NULL) {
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
                        }
                        var_r7_2 += 0x30;
                        var_r5_2 += 0x30;
                        M2C_FIELD(arg0, u32 *, 4) = (u32) (M2C_FIELD(arg0, u32 *, 4) + 1);
                        var_ctr_3 -= 1;
                    } while (var_ctr_3 != 0);
                }
            } else {
                temp_r0 = var_r30 * 0x30;
                var_r6_2 = var_r3_2;
                var_r5_3 = var_r3_2 - temp_r0;
                var_ctr_4 = (u32) ((var_r3_2 + 0x2F) - var_r5_3) / 48U;
                if (var_r5_3 < var_r3_2) {
                    do {
                        if (var_r6_2 != NULL) {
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
                        }
                        var_r5_3 += 0x30;
                        var_r6_2 += 0x30;
                        M2C_FIELD(arg0, u32 *, 4) = (u32) (M2C_FIELD(arg0, u32 *, 4) + 1);
                        var_ctr_4 -= 1;
                    } while (var_ctr_4 != 0);
                }
                temp_r6 = (temp_r9 - var_r30) * 0x30;
                if ((u32) (var_r3_2 - temp_r6) <= arg3) {
                    if (arg3 < var_r3_2) {
                        var_r4 += temp_r0;
                    }
                }
                var_r6_3 = arg1 + temp_r6;
                temp_r5 = (var_r6_3 + 0x2F) - arg1;
                var_r5_4 = temp_r5 / 48U;
                if (var_r6_3 > arg1) {
                    temp_r0_2 = temp_r5 / 96;
                    var_ctr_5 = temp_r0_2;
                    if (temp_r0_2 != 0) {
                        do {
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
                        } while (var_ctr_5 != 0);
                        var_r5_4 &= 1;
                        if (var_r5_4 != 0) {
                            goto block_31;
                        }
                    } else {
block_31:
                        var_ctr_6 = var_r5_4;
                        do {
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
                        } while (var_ctr_6 != 0);
                    }
                }
            }
            var_r5_5 = arg1;
            var_r3_3 = var_r30;
            if (var_r30 != 0) {
                temp_r0_5 = var_r30 >> 1U;
                var_ctr_7 = temp_r0_5;
                if (temp_r0_5 != 0) {
                    do {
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
                    } while (var_ctr_7 != 0);
                    var_r3_3 &= 1;
                    if (var_r3_3 != 0) {
                        goto block_37;
                    }
                } else {
block_37:
                    var_ctr_8 = var_r3_3;
                    do {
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
                    } while (var_ctr_8 != 0);
                }
            }
        } else {
            var_r0 = 1;
            sp8 = 0;
            spC = 0;
            sp10 = NULL;
            temp_r3_3 = M2C_FIELD(arg0, u32 *, 0);
            if (temp_r3_3 != 0) {
                var_r0 = temp_r3_3;
            }
            var_r27 = var_r0;
loop_46:
            if (temp_r4 > var_r27) {
                if (var_r27 < (u32) (temp_r26 >> 1U)) {
                    var_r27 *= 2;
                } else {
                    var_r27 = temp_r26;
                }
                goto loop_46;
            }
            temp_r5_2 = var_r27 * 0x30;
            if (temp_r5_2 == 0) {
                fn_801F75F0((u32) &lbl_8_rodata_284, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                var_r7_3 = NULL;
            } else {
                temp_r0_6 = (u32) (temp_r5_2 - 1) >> lbl_8_bss_30;
                if (temp_r0_6 == 0) {
                    var_r3_4 = 0;
                } else {
                    var_r3_4 = 0x1F - CLZ(temp_r0_6);
                    if (var_r3_4 >= (s32) lbl_8_bss_34) {
                        var_r3_4 = -1;
                    }
                }
                if (var_r3_4 != -1) {
                    var_r4_2 = lbl_8_bss_24[var_r3_4];
                    if (var_r4_2 != NULL) {
                        if (var_r4_2 >= (u32) lbl_8_bss_10) {
                            if (var_r4_2 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14)) {
                                goto block_57;
                            }
                            lbl_8_bss_24[var_r3_4] = *var_r4_2;
                            goto block_79;
                        }
block_57:
                        fn_801F75F0((u32) &lbl_8_rodata_2A0, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                        var_r7_3 = NULL;
                    } else {
                        goto block_59;
                    }
                } else {
block_59:
                    var_r4_2 = (M2C_UNK *) lbl_8_bss_18;
                    var_r7_4 = 1 << (lbl_8_bss_30 + (var_r3_4 + 1));
                    if (var_r3_4 == -1) {
                        var_r7_4 = (temp_r5_2 + 0xF) & 0xFFFFFFF0;
                    }
                    temp_r0_7 = var_r7_4 + 0x10;
                    if (temp_r0_7 > (u32) lbl_8_bss_1C) {
                        var_r8_2 = lbl_8_bss_28;
loop_74:
                        if (var_r8_2 != NULL) {
                            temp_r7 = M2C_FIELD(var_r8_2, s32 *, 8);
                            temp_r6_2 = (((temp_r7 + 0xF) & 0xFFFFFFF0) + 0x10) - temp_r0_7;
                            if (temp_r6_2 == 0U) {
                                temp_r4_2 = M2C_FIELD(var_r8_2, M2C_UNK ***, 4);
                                if (temp_r4_2 != NULL) {
                                    *temp_r4_2 = M2C_FIELD(var_r8_2, M2C_UNK **, 0);
                                }
                                temp_r4_3 = M2C_FIELD(var_r8_2, M2C_UNK **, 0);
                                if (temp_r4_3 != NULL) {
                                    M2C_FIELD(temp_r4_3, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(var_r8_2, M2C_UNK ***, 4);
                                }
                                if ((M2C_UNK *) lbl_8_bss_28 == var_r8_2) {
                                    lbl_8_bss_28 = M2C_FIELD(var_r8_2, M2C_UNK **, 0);
                                }
                                var_r4_2 = (M2C_UNK *) var_r8_2;
                            } else if (temp_r6_2 > 0x10U) {
                                var_r4_2 = var_r8_2 + temp_r6_2;
                                M2C_FIELD(var_r8_2, s32 *, 8) = (s32) (temp_r7 - temp_r0_7);
                            } else {
                                var_r8_2 = M2C_FIELD(var_r8_2, M2C_UNK **, 0);
                                goto loop_74;
                            }
                        }
                        if (var_r8_2 == NULL) {
                            fn_801F75F0((u32) &lbl_8_rodata_2D0, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                            var_r7_3 = NULL;
                        } else {
                            goto block_79;
                        }
                    } else {
                        temp_r8 = lbl_8_bss_1C - temp_r0_7;
                        lbl_8_bss_1C = temp_r8;
                        lbl_8_bss_18 += temp_r0_7;
                        if (temp_r8 < (u32) lbl_8_bss_20) {
                            lbl_8_bss_20 = temp_r8;
                        }
block_79:
                        if (var_r3_4 == -1) {
                            M2C_FIELD(var_r4_2, u32 *, 8) = temp_r5_2;
                        } else {
                            M2C_FIELD(var_r4_2, u32 *, 8) = (u32) var_r3_4;
                        }
                        M2C_FIELD(var_r4_2, s32 *, 4) = 0;
                        if ((M2C_UNK *) lbl_8_bss_2C != NULL) {
                            M2C_FIELD(lbl_8_bss_2C, M2C_UNK **, 4) = var_r4_2;
                        }
                        var_r7_3 = var_r4_2 + 0x10;
                        M2C_FIELD(var_r4_2, M2C_UNK **, 0) = (M2C_UNK *) lbl_8_bss_2C;
                        lbl_8_bss_2C = (M2C_UNK *) var_r4_2;
                        M2C_FIELD(var_r4_2, s32 *, 0xC) = 0;
                    }
                }
            }
            sp10 = var_r7_3;
            var_r4_3 = var_r7_3;
            sp8 = var_r27;
            var_r5_6 = M2C_FIELD(arg0, M2C_UNK **, 8);
            temp_r3_4 = var_r5_6 + (M2C_FIELD(arg0, u32 *, 4) * 0x30);
            var_ctr_9 = (u32) ((arg1 + 0x2F) - var_r5_6) / 48U;
            if (var_r5_6 < arg1) {
                do {
                    if (var_r4_3 != NULL) {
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
                    }
                    var_r5_6 += 0x30;
                    var_r4_3 += 0x30;
                    spC += 1;
                    var_ctr_9 -= 1;
                } while (var_ctr_9 != 0);
            }
            var_ctr_10 = var_r30;
            if (var_r30 != 0) {
                do {
                    if (var_r4_3 != NULL) {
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
                    }
                    var_r4_3 += 0x30;
                    spC += 1;
                    var_ctr_10 -= 1;
                } while (var_ctr_10 != 0);
            }
            var_ctr_11 = (u32) ((temp_r3_4 + 0x2F) - var_r5_6) / 48U;
            if (var_r5_6 < temp_r3_4) {
                do {
                    if (var_r4_3 != NULL) {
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
                    }
                    var_r5_6 += 0x30;
                    var_r4_3 += 0x30;
                    spC += 1;
                    var_ctr_11 -= 1;
                } while (var_ctr_11 != 0);
            }
            if (&sp8 != arg0) {
                temp_r3_5 = sp8;
                sp8 = M2C_FIELD(arg0, u32 *, 0);
                M2C_FIELD(arg0, u32 *, 0) = temp_r3_5;
                temp_r3_6 = sp10;
                sp10 = M2C_FIELD(arg0, M2C_UNK **, 8);
                M2C_FIELD(arg0, M2C_UNK **, 8) = temp_r3_6;
                temp_r3_7 = spC;
                spC = M2C_FIELD(arg0, u32 *, 4);
                M2C_FIELD(arg0, u32 *, 4) = temp_r3_7;
            }
            var_r27_2 = sp10 + (spC * 0x30);
loop_101:
            if (var_r27_2 > sp10) {
                var_r27_2 -= 0x30;
                M2C_FIELD(M2C_FIELD(var_r27_2, void **, 8), M2C_UNK (**)(void *, M2C_UNK), 8)(var_r27_2, -1);
                goto loop_101;
            }
            spC = 0;
            temp_cr0_eq = sp10 == NULL;
            if (temp_cr0_eq == 0) {
                if (temp_cr0_eq == 0) {
                    temp_r3_8 = sp10 - 0x10;
                    if ((s32) temp_r3_8 & 0xF) {
                        fn_801F75F0((u32) &lbl_8_rodata_304, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                        return;
                    }
                    if ((s32) M2C_FIELD(temp_r3_8, s32 *, 0xC) != 0) {
                        fn_801F75F0((u32) &lbl_8_rodata_330, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                        return;
                    }
                    if (sp10 >= (u32) lbl_8_bss_10) {
                        if (sp10 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14)) {
                            goto block_110;
                        }
                        temp_r4_4 = M2C_FIELD(temp_r3_8, M2C_UNK ***, 4);
                        if (temp_r4_4 != NULL) {
                            *temp_r4_4 = M2C_FIELD(temp_r3_8, M2C_UNK **, 0);
                        }
                        temp_r4_5 = M2C_FIELD(temp_r3_8, M2C_UNK **, 0);
                        if (temp_r4_5 != NULL) {
                            M2C_FIELD(temp_r4_5, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_8, M2C_UNK ***, 4);
                        }
                        if ((M2C_UNK *) lbl_8_bss_2C == temp_r3_8) {
                            lbl_8_bss_2C = (M2C_UNK *) M2C_FIELD(temp_r3_8, M2C_UNK **, 0);
                        }
                        temp_r7_2 = M2C_FIELD(temp_r3_8, u32 *, 8);
                        var_r6_4 = (1 << (temp_r7_2 + (lbl_8_bss_30 + 1))) + 0x10;
                        if (temp_r7_2 >= (u32) lbl_8_bss_34) {
                            var_r6_4 = ((temp_r7_2 + 0xF) & 0xFFFFFFF0) + 0x10;
                        }
                        if ((u32) lbl_8_bss_18 == (u32) (temp_r3_8 + var_r6_4)) {
                            lbl_8_bss_18 = (u32) temp_r3_8;
                            lbl_8_bss_1C += var_r6_4;
                            return;
                        }
                        if (temp_r7_2 >= (u32) lbl_8_bss_34) {
                            if ((M2C_UNK *) lbl_8_bss_28 != NULL) {
                                M2C_FIELD(lbl_8_bss_28, M2C_UNK **, 4) = temp_r3_8;
                            }
                            M2C_FIELD(temp_r3_8, M2C_UNK ***, 4) = NULL;
                            M2C_FIELD(temp_r3_8, M2C_UNK **, 0) = (M2C_UNK *) lbl_8_bss_28;
                            lbl_8_bss_28 = (M2C_UNK *) temp_r3_8;
                            return;
                        }
                        M2C_FIELD(temp_r3_8, M2C_UNK **, 0) = lbl_8_bss_24[temp_r7_2];
                        lbl_8_bss_24[M2C_FIELD(temp_r3_8, u32 *, 8)] = temp_r3_8;
                    } else {
block_110:
                        fn_801F75F0((u32) &lbl_8_rodata_364, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                    }
                }
            }
        }
    }
}