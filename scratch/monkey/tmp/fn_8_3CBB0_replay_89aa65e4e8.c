#include "types.h"

extern M2C_UNK __files;
__declspec(section ".data") extern u32 lbl_8_bss_10;
__declspec(section ".data") extern s32 lbl_8_bss_14;
__declspec(section ".data") extern u32 lbl_8_bss_18;
__declspec(section ".data") extern u32 lbl_8_bss_1C;
__declspec(section ".data") extern u32 lbl_8_bss_20;
extern M2C_UNK **lbl_8_bss_24;
extern s32 *lbl_8_bss_28;
extern s32 *lbl_8_bss_2C;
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

void fn_8_3CBB0(void *arg0, u8 *arg1, u32 arg2, u8 *arg3, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7) {
    u8 *sp10;
    u32 spC;
    u32 sp8;
    M2C_UNK **temp_r4_3;
    M2C_UNK **temp_r4_7;
    M2C_UNK *temp_r4_2;
    M2C_UNK *temp_r4_4;
    M2C_UNK *temp_r4_8;
    s32 temp_cr0_eq;
    s32 temp_cr0_gt;
    s32 temp_ctr_2;
    s32 temp_ctr_5;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r3_6;
    s32 temp_r6;
    s32 temp_r6_2;
    s32 temp_r7;
    s32 temp_r7_2;
    u32 temp_ctr;
    u32 temp_ctr_10;
    u32 temp_ctr_11;
    u32 temp_ctr_3;
    u32 temp_ctr_4;
    u32 temp_ctr_6;
    u32 temp_ctr_7;
    u32 temp_ctr_8;
    u32 temp_ctr_9;
    u32 temp_r0_3;
    u32 temp_r0_4;
    u32 temp_r0_5;
    u32 temp_r26;
    u32 temp_r30;
    u32 temp_r3;
    u32 temp_r3_10;
    u32 temp_r3_11;
    u32 temp_r3_4;
    u32 temp_r3_5;
    u32 temp_r3_7;
    u32 temp_r3_8;
    u32 temp_r4;
    u32 temp_r5_3;
    u32 temp_r5_4;
    u32 temp_r5_5;
    u32 temp_r5_7;
    u32 temp_r6_5;
    u32 temp_r7_3;
    u32 temp_r8;
    u32 temp_r9;
    void *temp_r27;
    u8 *temp_r3_2;
    void *temp_r3_3;
    void *temp_r3_9;
    void *temp_r4_5;
    void *temp_r4_6;
    void *temp_r5;
    void *temp_r5_2;
    void *temp_r5_6;
    u8 *temp_r5_8;
    void *temp_r5_9;
    u8 *temp_r6_3;
    void *temp_r6_4;
    M2C_UNK *phi_r3;
    u32 phi_ctr;
    s32 phi_r6;
    u8 *phi_r5;
    s32 phi_ctr_2;
    u8 *phi_r5_2;
    u8 *phi_r7;
    u32 phi_ctr_3;
    u8 *phi_r6_2;
    u8 *phi_r5_3;
    u32 phi_ctr_4;
    u8 *phi_r6_3;
    u8 *phi_r3_2;
    s32 phi_ctr_5;
    u8 *phi_r6_4;
    u8 *phi_r3_3;
    u32 phi_ctr_6;
    u32 phi_r30;
    void *phi_r4;
    u8 *phi_r5_4;
    u32 phi_ctr_7;
    u8 *phi_r5_5;
    u32 phi_ctr_8;
    u32 phi_r27;
    s32 phi_r3_4;
    s32 phi_r7_2;
    M2C_UNK *phi_r8;
    M2C_UNK *phi_r4_2;
    void *phi_r7_3;
    u8 *phi_r4_3;
    u8 *phi_r5_6;
    u32 phi_ctr_9;
    u8 *phi_r4_4;
    u32 phi_ctr_10;
    void *phi_r5_7;
    u8 *phi_r4_5;
    u8 *phi_r5_8;
    u32 phi_ctr_11;
    u8 *phi_r27_2;
    s32 phi_r6_5;
    M2C_UNK **phi_r7_4;
    s32 phi_r6_6;
    s32 phi_r8_2;
    s32 phi_r5_9;
    u32 phi_r5_10;
    u32 phi_r30_2;
    u32 phi_r3_5;
    u32 phi_r0;

    phi_r30 = arg2;
    phi_r30_2 = arg2;
    if (arg2 != 0) {
        phi_ctr = lbl_8_bss_34;
        phi_r6 = 0;
        phi_r7_4 = lbl_8_bss_24;
        phi_r6_6 = 0;
        phi_r8_2 = lbl_8_bss_30;
        if ((u32) lbl_8_bss_34 > 0U) {
            do {
                phi_r3 = *phi_r7_4;
                phi_r5_9 = 0;
loop_4:
                if (phi_r3 != NULL) {
                    phi_r3 = *phi_r3;
                    phi_r5_9 += 1;
                    goto loop_4;
                }
                temp_r6 = phi_r6_6 + (((1 << (phi_r8_2 + 1)) + 0x10) * phi_r5_9);
                temp_ctr = phi_ctr - 1;
                phi_ctr = temp_ctr;
                phi_r6 = temp_r6;
                phi_r7_4 += 4;
                phi_r6_6 = temp_r6;
                phi_r8_2 += 1;
            } while (temp_ctr != 0U);
        }
        temp_r26 = phi_r6 + lbl_8_bss_1C;
        if ((arg2 > temp_r26) || ((u32) M2C_FIELD(arg0, u32 *, 4) > (u32) (temp_r26 - arg2))) {
            fn_801F7510((u32) (&__files + 0xA0), (u32) &lbl_8_rodata_B50, farg0, farg1, farg2, farg3, farg4, farg5, farg6, farg7);
            abort();
        }
        temp_r3 = M2C_FIELD(arg0, u32 *, 4);
        temp_r4 = temp_r3 + arg2;
        if (temp_r4 <= (u32) M2C_FIELD(arg0, u32 *, 0)) {
            temp_r3_2 = M2C_FIELD(arg0, void **, 8) + (temp_r3 * 0x30);
            temp_r9 = (temp_r3_2 - arg1) / 48;
            temp_cr0_gt = arg2 > temp_r9;
            phi_r3_2 = temp_r3_2;
            phi_r3_3 = temp_r3_2;
            phi_r4 = arg3;
            if (temp_cr0_gt != 0) {
                phi_r5 = temp_r3_2;
                phi_ctr_2 = arg2 - temp_r9;
                phi_r5_2 = temp_r3_2;
                if (temp_cr0_gt != 0) {
                    do {
                        if (phi_r5 != NULL) {
                            M2C_FIELD(phi_r5, M2C_UNK **, 8) = &lbl_8_data_9A0;
                            M2C_FIELD(phi_r5, s32 *, 0) = (s32) M2C_FIELD(arg3, s32 *, 0);
                            M2C_FIELD(phi_r5, s32 *, 4) = (s32) M2C_FIELD(arg3, s32 *, 4);
                            M2C_FIELD(phi_r5, M2C_UNK **, 8) = &lbl_8_data_994;
                            M2C_FIELD(phi_r5, s32 *, 0xC) = (s32) M2C_FIELD(arg3, s32 *, 0xC);
                            M2C_FIELD(phi_r5, s32 *, 0x10) = (s32) M2C_FIELD(arg3, s32 *, 0x10);
                            M2C_FIELD(phi_r5, s32 *, 0x14) = (s32) M2C_FIELD(arg3, s32 *, 0x14);
                            M2C_FIELD(phi_r5, s32 *, 0x18) = (s32) M2C_FIELD(arg3, s32 *, 0x18);
                            M2C_FIELD(phi_r5, s32 *, 0x1C) = (s32) M2C_FIELD(arg3, s32 *, 0x1C);
                            M2C_FIELD(phi_r5, u8 *, 0x20) = (u8) M2C_FIELD(arg3, u8 *, 0x20);
                            M2C_FIELD(phi_r5, s32 *, 0x24) = (s32) M2C_FIELD(arg3, s32 *, 0x24);
                            M2C_FIELD(phi_r5, s32 *, 0x28) = (s32) M2C_FIELD(arg3, s32 *, 0x28);
                            M2C_FIELD(phi_r5, s32 *, 0x2C) = (s32) M2C_FIELD(arg3, s32 *, 0x2C);
                        }
                        temp_r5 = phi_r5 + 0x30;
                        temp_r30 = phi_r30_2 - 1;
                        M2C_FIELD(arg0, u32 *, 4) = (u32) (M2C_FIELD(arg0, u32 *, 4) + 1);
                        temp_ctr_2 = phi_ctr_2 - 1;
                        phi_r5 = temp_r5;
                        phi_ctr_2 = temp_ctr_2;
                        phi_r5_2 = temp_r5;
                        phi_r30 = temp_r30;
                        phi_r30_2 = temp_r30;
                    } while (temp_ctr_2 != 0);
                }
                phi_r7 = arg1;
                phi_ctr_3 = (u32) ((temp_r3_2 + 0x2F) - arg1) / 48U;
                if (arg1 < temp_r3_2) {
                    do {
                        if (phi_r5_2 != NULL) {
                            M2C_FIELD(phi_r5_2, M2C_UNK **, 8) = &lbl_8_data_9A0;
                            M2C_FIELD(phi_r5_2, s32 *, 0) = (s32) M2C_FIELD(phi_r7, s32 *, 0);
                            M2C_FIELD(phi_r5_2, s32 *, 4) = (s32) M2C_FIELD(phi_r7, s32 *, 4);
                            M2C_FIELD(phi_r5_2, M2C_UNK **, 8) = &lbl_8_data_994;
                            M2C_FIELD(phi_r5_2, s32 *, 0xC) = (s32) M2C_FIELD(phi_r7, s32 *, 0xC);
                            M2C_FIELD(phi_r5_2, s32 *, 0x10) = (s32) M2C_FIELD(phi_r7, s32 *, 0x10);
                            M2C_FIELD(phi_r5_2, s32 *, 0x14) = (s32) M2C_FIELD(phi_r7, s32 *, 0x14);
                            M2C_FIELD(phi_r5_2, s32 *, 0x18) = (s32) M2C_FIELD(phi_r7, s32 *, 0x18);
                            M2C_FIELD(phi_r5_2, s32 *, 0x1C) = (s32) M2C_FIELD(phi_r7, s32 *, 0x1C);
                            M2C_FIELD(phi_r5_2, u8 *, 0x20) = (u8) M2C_FIELD(phi_r7, u8 *, 0x20);
                            M2C_FIELD(phi_r5_2, s32 *, 0x24) = (s32) M2C_FIELD(phi_r7, s32 *, 0x24);
                            M2C_FIELD(phi_r5_2, s32 *, 0x28) = (s32) M2C_FIELD(phi_r7, s32 *, 0x28);
                            M2C_FIELD(phi_r5_2, s32 *, 0x2C) = (s32) M2C_FIELD(phi_r7, s32 *, 0x2C);
                        }
                        M2C_FIELD(arg0, u32 *, 4) = (u32) (M2C_FIELD(arg0, u32 *, 4) + 1);
                        temp_ctr_3 = phi_ctr_3 - 1;
                        phi_r5_2 += 0x30;
                        phi_r7 += 0x30;
                        phi_ctr_3 = temp_ctr_3;
                    } while (temp_ctr_3 != 0);
                }
            } else {
                temp_r0 = arg2 * 0x30;
                temp_r5_2 = temp_r3_2 - temp_r0;
                phi_r6_2 = temp_r3_2;
                phi_r5_3 = temp_r5_2;
                phi_ctr_4 = (u32) ((temp_r3_2 + 0x2F) - temp_r5_2) / 48U;
                if (temp_r5_2 < temp_r3_2) {
                    do {
                        if (phi_r6_2 != NULL) {
                            M2C_FIELD(phi_r6_2, M2C_UNK **, 8) = &lbl_8_data_9A0;
                            M2C_FIELD(phi_r6_2, s32 *, 0) = (s32) M2C_FIELD(phi_r5_3, s32 *, 0);
                            M2C_FIELD(phi_r6_2, s32 *, 4) = (s32) M2C_FIELD(phi_r5_3, s32 *, 4);
                            M2C_FIELD(phi_r6_2, M2C_UNK **, 8) = &lbl_8_data_994;
                            M2C_FIELD(phi_r6_2, s32 *, 0xC) = (s32) M2C_FIELD(phi_r5_3, s32 *, 0xC);
                            M2C_FIELD(phi_r6_2, s32 *, 0x10) = (s32) M2C_FIELD(phi_r5_3, s32 *, 0x10);
                            M2C_FIELD(phi_r6_2, s32 *, 0x14) = (s32) M2C_FIELD(phi_r5_3, s32 *, 0x14);
                            M2C_FIELD(phi_r6_2, s32 *, 0x18) = (s32) M2C_FIELD(phi_r5_3, s32 *, 0x18);
                            M2C_FIELD(phi_r6_2, s32 *, 0x1C) = (s32) M2C_FIELD(phi_r5_3, s32 *, 0x1C);
                            M2C_FIELD(phi_r6_2, u8 *, 0x20) = (u8) M2C_FIELD(phi_r5_3, u8 *, 0x20);
                            M2C_FIELD(phi_r6_2, s32 *, 0x24) = (s32) M2C_FIELD(phi_r5_3, s32 *, 0x24);
                            M2C_FIELD(phi_r6_2, s32 *, 0x28) = (s32) M2C_FIELD(phi_r5_3, s32 *, 0x28);
                            M2C_FIELD(phi_r6_2, s32 *, 0x2C) = (s32) M2C_FIELD(phi_r5_3, s32 *, 0x2C);
                        }
                        M2C_FIELD(arg0, u32 *, 4) = (u32) (M2C_FIELD(arg0, u32 *, 4) + 1);
                        temp_ctr_4 = phi_ctr_4 - 1;
                        phi_r6_2 += 0x30;
                        phi_r5_3 += 0x30;
                        phi_ctr_4 = temp_ctr_4;
                    } while (temp_ctr_4 != 0);
                }
                temp_r6_2 = (temp_r9 - arg2) * 0x30;
                if (((u32) (temp_r3_2 - temp_r6_2) <= arg3) && (arg3 < temp_r3_2)) {
                    phi_r4 = arg3 + temp_r0;
                }
                temp_r6_3 = arg1 + temp_r6_2;
                temp_r5_3 = (temp_r6_3 + 0x2F) - arg1;
                temp_r5_4 = temp_r5_3 / 48U;
                phi_r6_3 = temp_r6_3;
                phi_r6_4 = temp_r6_3;
                phi_r5_10 = temp_r5_4;
                if (temp_r6_3 > arg1) {
                    temp_r0_2 = temp_r5_3 / 96;
                    phi_ctr_5 = temp_r0_2;
                    if (temp_r0_2 != 0) {
                        do {
                            M2C_FIELD(phi_r3_2, s32 *, -0x30) = (s32) M2C_FIELD(phi_r6_3, s32 *, -0x30);
                            M2C_FIELD(phi_r3_2, s32 *, -0x2C) = (s32) M2C_FIELD(phi_r6_3, s32 *, -0x2C);
                            M2C_FIELD(phi_r3_2, s32 *, -0x24) = (s32) M2C_FIELD(phi_r6_3, s32 *, -0x24);
                            M2C_FIELD(phi_r3_2, s32 *, -0x20) = (s32) M2C_FIELD(phi_r6_3, s32 *, -0x20);
                            M2C_FIELD(phi_r3_2, s32 *, -0x1C) = (s32) M2C_FIELD(phi_r6_3, s32 *, -0x1C);
                            M2C_FIELD(phi_r3_2, s32 *, -0x18) = (s32) M2C_FIELD(phi_r6_3, s32 *, -0x18);
                            M2C_FIELD(phi_r3_2, s32 *, -0x14) = (s32) M2C_FIELD(phi_r6_3, s32 *, -0x14);
                            M2C_FIELD(phi_r3_2, u8 *, -0x10) = (u8) M2C_FIELD(phi_r6_3, u8 *, -0x10);
                            M2C_FIELD(phi_r3_2, s32 *, -0xC) = (s32) M2C_FIELD(phi_r6_3, s32 *, -0xC);
                            M2C_FIELD(phi_r3_2, s32 *, -8) = (s32) M2C_FIELD(phi_r6_3, s32 *, -8);
                            M2C_FIELD(phi_r3_2, s32 *, -4) = (s32) M2C_FIELD(phi_r6_3, s32 *, -4);
                            M2C_FIELD(phi_r3_2, s32 *, -0x60) = (s32) M2C_FIELD(phi_r6_3, s32 *, -0x60);
                            M2C_FIELD(phi_r3_2, s32 *, -0x5C) = (s32) M2C_FIELD(phi_r6_3, s32 *, -0x5C);
                            M2C_FIELD(phi_r3_2, s32 *, -0x54) = (s32) M2C_FIELD(phi_r6_3, s32 *, -0x54);
                            M2C_FIELD(phi_r3_2, s32 *, -0x50) = (s32) M2C_FIELD(phi_r6_3, s32 *, -0x50);
                            M2C_FIELD(phi_r3_2, s32 *, -0x4C) = (s32) M2C_FIELD(phi_r6_3, s32 *, -0x4C);
                            M2C_FIELD(phi_r3_2, s32 *, -0x48) = (s32) M2C_FIELD(phi_r6_3, s32 *, -0x48);
                            M2C_FIELD(phi_r3_2, s32 *, -0x44) = (s32) M2C_FIELD(phi_r6_3, s32 *, -0x44);
                            M2C_FIELD(phi_r3_2, u8 *, -0x40) = (u8) M2C_FIELD(phi_r6_3, u8 *, -0x40);
                            M2C_FIELD(phi_r3_2, s32 *, -0x3C) = (s32) M2C_FIELD(phi_r6_3, s32 *, -0x3C);
                            M2C_FIELD(phi_r3_2, s32 *, -0x38) = (s32) M2C_FIELD(phi_r6_3, s32 *, -0x38);
                            temp_r6_4 = phi_r6_3 - 0x60;
                            M2C_FIELD(phi_r3_2, s32 *, -0x34) = (s32) M2C_FIELD(phi_r6_3, s32 *, -0x34);
                            temp_r3_3 = phi_r3_2 - 0x60;
                            temp_ctr_5 = phi_ctr_5 - 1;
                            phi_r6_3 = temp_r6_4;
                            phi_r3_2 = temp_r3_3;
                            phi_ctr_5 = temp_ctr_5;
                            phi_r6_4 = temp_r6_4;
                            phi_r3_3 = temp_r3_3;
                        } while (temp_ctr_5 != 0);
                        temp_r5_5 = temp_r5_4 & 1;
                        phi_r5_10 = temp_r5_5;
                        if (temp_r5_5 != 0) {
                            goto block_31;
                        }
                    } else {
block_31:
                        phi_ctr_6 = phi_r5_10;
                        do {
                            M2C_FIELD(phi_r3_3, s32 *, -0x30) = (s32) M2C_FIELD(phi_r6_4, s32 *, -0x30);
                            M2C_FIELD(phi_r3_3, s32 *, -0x2C) = (s32) M2C_FIELD(phi_r6_4, s32 *, -0x2C);
                            M2C_FIELD(phi_r3_3, s32 *, -0x24) = (s32) M2C_FIELD(phi_r6_4, s32 *, -0x24);
                            M2C_FIELD(phi_r3_3, s32 *, -0x20) = (s32) M2C_FIELD(phi_r6_4, s32 *, -0x20);
                            M2C_FIELD(phi_r3_3, s32 *, -0x1C) = (s32) M2C_FIELD(phi_r6_4, s32 *, -0x1C);
                            M2C_FIELD(phi_r3_3, s32 *, -0x18) = (s32) M2C_FIELD(phi_r6_4, s32 *, -0x18);
                            M2C_FIELD(phi_r3_3, s32 *, -0x14) = (s32) M2C_FIELD(phi_r6_4, s32 *, -0x14);
                            M2C_FIELD(phi_r3_3, u8 *, -0x10) = (u8) M2C_FIELD(phi_r6_4, u8 *, -0x10);
                            M2C_FIELD(phi_r3_3, s32 *, -0xC) = (s32) M2C_FIELD(phi_r6_4, s32 *, -0xC);
                            M2C_FIELD(phi_r3_3, s32 *, -8) = (s32) M2C_FIELD(phi_r6_4, s32 *, -8);
                            M2C_FIELD(phi_r3_3, s32 *, -4) = (s32) M2C_FIELD(phi_r6_4, s32 *, -4);
                            temp_ctr_6 = phi_ctr_6 - 1;
                            phi_r6_4 -= 0x30;
                            phi_r3_3 -= 0x30;
                            phi_ctr_6 = temp_ctr_6;
                        } while (temp_ctr_6 != 0);
                    }
                }
            }
            phi_r5_4 = arg1;
            phi_r5_5 = arg1;
            phi_r3_5 = phi_r30;
            if (phi_r30 != 0) {
                temp_r0_3 = phi_r30 >> 1U;
                phi_ctr_7 = temp_r0_3;
                if (temp_r0_3 != 0) {
                    do {
                        M2C_FIELD(phi_r5_4, s32 *, 0) = (s32) M2C_FIELD(phi_r4, s32 *, 0);
                        M2C_FIELD(phi_r5_4, s32 *, 4) = (s32) M2C_FIELD(phi_r4, s32 *, 4);
                        M2C_FIELD(phi_r5_4, s32 *, 0xC) = (s32) M2C_FIELD(phi_r4, s32 *, 0xC);
                        M2C_FIELD(phi_r5_4, s32 *, 0x10) = (s32) M2C_FIELD(phi_r4, s32 *, 0x10);
                        M2C_FIELD(phi_r5_4, s32 *, 0x14) = (s32) M2C_FIELD(phi_r4, s32 *, 0x14);
                        M2C_FIELD(phi_r5_4, s32 *, 0x18) = (s32) M2C_FIELD(phi_r4, s32 *, 0x18);
                        M2C_FIELD(phi_r5_4, s32 *, 0x1C) = (s32) M2C_FIELD(phi_r4, s32 *, 0x1C);
                        M2C_FIELD(phi_r5_4, u8 *, 0x20) = (u8) M2C_FIELD(phi_r4, u8 *, 0x20);
                        M2C_FIELD(phi_r5_4, s32 *, 0x24) = (s32) M2C_FIELD(phi_r4, s32 *, 0x24);
                        M2C_FIELD(phi_r5_4, s32 *, 0x28) = (s32) M2C_FIELD(phi_r4, s32 *, 0x28);
                        M2C_FIELD(phi_r5_4, s32 *, 0x2C) = (s32) M2C_FIELD(phi_r4, s32 *, 0x2C);
                        M2C_FIELD(phi_r5_4, s32 *, 0x30) = (s32) M2C_FIELD(phi_r4, s32 *, 0);
                        M2C_FIELD(phi_r5_4, s32 *, 0x34) = (s32) M2C_FIELD(phi_r4, s32 *, 4);
                        M2C_FIELD(phi_r5_4, s32 *, 0x3C) = (s32) M2C_FIELD(phi_r4, s32 *, 0xC);
                        M2C_FIELD(phi_r5_4, s32 *, 0x40) = (s32) M2C_FIELD(phi_r4, s32 *, 0x10);
                        M2C_FIELD(phi_r5_4, s32 *, 0x44) = (s32) M2C_FIELD(phi_r4, s32 *, 0x14);
                        M2C_FIELD(phi_r5_4, s32 *, 0x48) = (s32) M2C_FIELD(phi_r4, s32 *, 0x18);
                        M2C_FIELD(phi_r5_4, s32 *, 0x4C) = (s32) M2C_FIELD(phi_r4, s32 *, 0x1C);
                        M2C_FIELD(phi_r5_4, u8 *, 0x50) = (u8) M2C_FIELD(phi_r4, u8 *, 0x20);
                        M2C_FIELD(phi_r5_4, s32 *, 0x54) = (s32) M2C_FIELD(phi_r4, s32 *, 0x24);
                        M2C_FIELD(phi_r5_4, s32 *, 0x58) = (s32) M2C_FIELD(phi_r4, s32 *, 0x28);
                        M2C_FIELD(phi_r5_4, s32 *, 0x5C) = (s32) M2C_FIELD(phi_r4, s32 *, 0x2C);
                        temp_r5_6 = phi_r5_4 + 0x60;
                        temp_ctr_7 = phi_ctr_7 - 1;
                        phi_r5_4 = temp_r5_6;
                        phi_ctr_7 = temp_ctr_7;
                        phi_r5_5 = temp_r5_6;
                    } while (temp_ctr_7 != 0);
                    temp_r3_4 = phi_r30 & 1;
                    phi_r3_5 = temp_r3_4;
                    if (temp_r3_4 != 0) {
                        goto block_37;
                    }
                } else {
block_37:
                    phi_ctr_8 = phi_r3_5;
                    do {
                        M2C_FIELD(phi_r5_5, s32 *, 0) = (s32) M2C_FIELD(phi_r4, s32 *, 0);
                        M2C_FIELD(phi_r5_5, s32 *, 4) = (s32) M2C_FIELD(phi_r4, s32 *, 4);
                        M2C_FIELD(phi_r5_5, s32 *, 0xC) = (s32) M2C_FIELD(phi_r4, s32 *, 0xC);
                        M2C_FIELD(phi_r5_5, s32 *, 0x10) = (s32) M2C_FIELD(phi_r4, s32 *, 0x10);
                        M2C_FIELD(phi_r5_5, s32 *, 0x14) = (s32) M2C_FIELD(phi_r4, s32 *, 0x14);
                        M2C_FIELD(phi_r5_5, s32 *, 0x18) = (s32) M2C_FIELD(phi_r4, s32 *, 0x18);
                        M2C_FIELD(phi_r5_5, s32 *, 0x1C) = (s32) M2C_FIELD(phi_r4, s32 *, 0x1C);
                        M2C_FIELD(phi_r5_5, u8 *, 0x20) = (u8) M2C_FIELD(phi_r4, u8 *, 0x20);
                        M2C_FIELD(phi_r5_5, s32 *, 0x24) = (s32) M2C_FIELD(phi_r4, s32 *, 0x24);
                        M2C_FIELD(phi_r5_5, s32 *, 0x28) = (s32) M2C_FIELD(phi_r4, s32 *, 0x28);
                        M2C_FIELD(phi_r5_5, s32 *, 0x2C) = (s32) M2C_FIELD(phi_r4, s32 *, 0x2C);
                        temp_ctr_8 = phi_ctr_8 - 1;
                        phi_r5_5 += 0x30;
                        phi_ctr_8 = temp_ctr_8;
                    } while (temp_ctr_8 != 0);
                }
            }
        } else {
            sp8 = 0;
            spC = 0;
            sp10 = NULL;
            temp_r3_5 = M2C_FIELD(arg0, u32 *, 0);
            phi_r0 = 1U;
            if (temp_r3_5 != 0) {
                phi_r0 = temp_r3_5;
            }
            phi_r27 = phi_r0;
loop_46:
            if (temp_r4 > phi_r27) {
                if (phi_r27 < (u32) (temp_r26 >> 1U)) {
                    phi_r27 *= 2;
                } else {
                    phi_r27 = temp_r26;
                }
                goto loop_46;
            }
            temp_r5_7 = phi_r27 * 0x30;
            if (temp_r5_7 == 0) {
                fn_801F75F0((u32) &lbl_8_rodata_284, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                phi_r7_3 = NULL;
            } else {
                temp_r0_4 = (u32) (temp_r5_7 - 1) >> lbl_8_bss_30;
                if (temp_r0_4 == 0) {
                    phi_r3_4 = 0;
                } else {
                    temp_r3_6 = 0x1F - CLZ(temp_r0_4);
                    phi_r3_4 = temp_r3_6;
                    if (temp_r3_6 >= (s32) lbl_8_bss_34) {
                        phi_r3_4 = -1;
                    }
                }
                if ((phi_r3_4 != -1) && (temp_r7 = phi_r3_4 * 4, temp_r4_2 = *(lbl_8_bss_24 + temp_r7), phi_r4_2 = temp_r4_2, ((temp_r4_2 == NULL) == 0))) {
                    if ((temp_r4_2 < (u32) lbl_8_bss_10) || (temp_r4_2 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                        fn_801F75F0((u32) &lbl_8_rodata_2A0, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                        phi_r7_3 = NULL;
                    } else {
                        *(lbl_8_bss_24 + temp_r7) = *temp_r4_2;
                        goto block_79;
                    }
                } else {
                    phi_r7_2 = 1 << (lbl_8_bss_30 + (phi_r3_4 + 1));
                    phi_r4_2 = (s32 *) lbl_8_bss_18;
                    if (phi_r3_4 == -1) {
                        phi_r7_2 = (temp_r5_7 + 0xF) & 0xFFFFFFF0;
                    }
                    temp_r0_5 = phi_r7_2 + 0x10;
                    if (temp_r0_5 > (u32) lbl_8_bss_1C) {
                        phi_r8 = lbl_8_bss_28;
loop_74:
                        if (phi_r8 != NULL) {
                            temp_r7_2 = M2C_FIELD(phi_r8, s32 *, 8);
                            temp_r6_5 = (((temp_r7_2 + 0xF) & 0xFFFFFFF0) + 0x10) - temp_r0_5;
                            if (temp_r6_5 == 0U) {
                                temp_r4_3 = M2C_FIELD(phi_r8, s32 ***, 4);
                                if (temp_r4_3 != NULL) {
                                    *temp_r4_3 = M2C_FIELD(phi_r8, M2C_UNK **, 0);
                                }
                                temp_r4_4 = M2C_FIELD(phi_r8, M2C_UNK **, 0);
                                if (temp_r4_4 != NULL) {
                                    M2C_FIELD(temp_r4_4, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(phi_r8, M2C_UNK ***, 4);
                                }
                                if ((M2C_UNK *) lbl_8_bss_28 == phi_r8) {
                                    lbl_8_bss_28 = M2C_FIELD(phi_r8, M2C_UNK **, 0);
                                }
                                phi_r4_2 = phi_r8;
                            } else if (temp_r6_5 > 0x10U) {
                                M2C_FIELD(phi_r8, s32 *, 8) = (s32) (temp_r7_2 - temp_r0_5);
                                phi_r4_2 = phi_r8 + temp_r6_5;
                            } else {
                                phi_r8 = M2C_FIELD(phi_r8, M2C_UNK **, 0);
                                goto loop_74;
                            }
                        }
                        if (phi_r8 == NULL) {
                            fn_801F75F0((u32) &lbl_8_rodata_2D0, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                            phi_r7_3 = NULL;
                        } else {
                            goto block_79;
                        }
                    } else {
                        temp_r8 = lbl_8_bss_1C - temp_r0_5;
                        lbl_8_bss_1C = temp_r8;
                        lbl_8_bss_18 += temp_r0_5;
                        if (temp_r8 < (u32) lbl_8_bss_20) {
                            lbl_8_bss_20 = temp_r8;
                        }
block_79:
                        if (phi_r3_4 == -1) {
                            M2C_FIELD(phi_r4_2, u32 *, 8) = temp_r5_7;
                        } else {
                            M2C_FIELD(phi_r4_2, u32 *, 8) = (u32) phi_r3_4;
                        }
                        M2C_FIELD(phi_r4_2, s32 *, 4) = 0;
                        if ((M2C_UNK *) lbl_8_bss_2C != NULL) {
                            M2C_FIELD(lbl_8_bss_2C, M2C_UNK **, 4) = phi_r4_2;
                        }
                        M2C_FIELD(phi_r4_2, M2C_UNK **, 0) = lbl_8_bss_2C;
                        lbl_8_bss_2C = phi_r4_2;
                        M2C_FIELD(phi_r4_2, s32 *, 0xC) = 0;
                        phi_r7_3 = phi_r4_2 + 0x10;
                    }
                }
            }
            sp10 = phi_r7_3;
            sp8 = phi_r27;
            temp_r5_8 = M2C_FIELD(arg0, void **, 8);
            temp_r3_7 = temp_r5_8 + (M2C_FIELD(arg0, u32 *, 4) * 0x30);
            phi_r4_3 = phi_r7_3;
            phi_r5_6 = temp_r5_8;
            phi_ctr_9 = (u32) ((arg1 + 0x2F) - temp_r5_8) / 48U;
            phi_r4_4 = phi_r7_3;
            phi_r5_7 = temp_r5_8;
            phi_r4_5 = phi_r7_3;
            phi_r5_8 = temp_r5_8;
            if (temp_r5_8 < arg1) {
                do {
                    if (phi_r4_3 != NULL) {
                        M2C_FIELD(phi_r4_3, M2C_UNK **, 8) = &lbl_8_data_9A0;
                        M2C_FIELD(phi_r4_3, s32 *, 0) = (s32) M2C_FIELD(phi_r5_6, s32 *, 0);
                        M2C_FIELD(phi_r4_3, s32 *, 4) = (s32) M2C_FIELD(phi_r5_6, s32 *, 4);
                        M2C_FIELD(phi_r4_3, M2C_UNK **, 8) = &lbl_8_data_994;
                        M2C_FIELD(phi_r4_3, s32 *, 0xC) = (s32) M2C_FIELD(phi_r5_6, s32 *, 0xC);
                        M2C_FIELD(phi_r4_3, s32 *, 0x10) = (s32) M2C_FIELD(phi_r5_6, s32 *, 0x10);
                        M2C_FIELD(phi_r4_3, s32 *, 0x14) = (s32) M2C_FIELD(phi_r5_6, s32 *, 0x14);
                        M2C_FIELD(phi_r4_3, s32 *, 0x18) = (s32) M2C_FIELD(phi_r5_6, s32 *, 0x18);
                        M2C_FIELD(phi_r4_3, s32 *, 0x1C) = (s32) M2C_FIELD(phi_r5_6, s32 *, 0x1C);
                        M2C_FIELD(phi_r4_3, u8 *, 0x20) = (u8) M2C_FIELD(phi_r5_6, u8 *, 0x20);
                        M2C_FIELD(phi_r4_3, s32 *, 0x24) = (s32) M2C_FIELD(phi_r5_6, s32 *, 0x24);
                        M2C_FIELD(phi_r4_3, s32 *, 0x28) = (s32) M2C_FIELD(phi_r5_6, s32 *, 0x28);
                        M2C_FIELD(phi_r4_3, s32 *, 0x2C) = (s32) M2C_FIELD(phi_r5_6, s32 *, 0x2C);
                    }
                    temp_r5_9 = phi_r5_6 + 0x30;
                    temp_r4_5 = phi_r4_3 + 0x30;
                    spC += 1;
                    temp_ctr_9 = phi_ctr_9 - 1;
                    phi_r4_3 = temp_r4_5;
                    phi_r5_6 = temp_r5_9;
                    phi_ctr_9 = temp_ctr_9;
                    phi_r4_4 = temp_r4_5;
                    phi_r5_7 = temp_r5_9;
                    phi_r4_5 = temp_r4_5;
                    phi_r5_8 = temp_r5_9;
                } while (temp_ctr_9 != 0);
            }
            phi_ctr_10 = arg2;
            if (arg2 != 0) {
                do {
                    if (phi_r4_4 != NULL) {
                        M2C_FIELD(phi_r4_4, M2C_UNK **, 8) = &lbl_8_data_9A0;
                        M2C_FIELD(phi_r4_4, s32 *, 0) = (s32) M2C_FIELD(arg3, s32 *, 0);
                        M2C_FIELD(phi_r4_4, s32 *, 4) = (s32) M2C_FIELD(arg3, s32 *, 4);
                        M2C_FIELD(phi_r4_4, M2C_UNK **, 8) = &lbl_8_data_994;
                        M2C_FIELD(phi_r4_4, s32 *, 0xC) = (s32) M2C_FIELD(arg3, s32 *, 0xC);
                        M2C_FIELD(phi_r4_4, s32 *, 0x10) = (s32) M2C_FIELD(arg3, s32 *, 0x10);
                        M2C_FIELD(phi_r4_4, s32 *, 0x14) = (s32) M2C_FIELD(arg3, s32 *, 0x14);
                        M2C_FIELD(phi_r4_4, s32 *, 0x18) = (s32) M2C_FIELD(arg3, s32 *, 0x18);
                        M2C_FIELD(phi_r4_4, s32 *, 0x1C) = (s32) M2C_FIELD(arg3, s32 *, 0x1C);
                        M2C_FIELD(phi_r4_4, u8 *, 0x20) = (u8) M2C_FIELD(arg3, u8 *, 0x20);
                        M2C_FIELD(phi_r4_4, s32 *, 0x24) = (s32) M2C_FIELD(arg3, s32 *, 0x24);
                        M2C_FIELD(phi_r4_4, s32 *, 0x28) = (s32) M2C_FIELD(arg3, s32 *, 0x28);
                        M2C_FIELD(phi_r4_4, s32 *, 0x2C) = (s32) M2C_FIELD(arg3, s32 *, 0x2C);
                    }
                    temp_r4_6 = phi_r4_4 + 0x30;
                    spC += 1;
                    temp_ctr_10 = phi_ctr_10 - 1;
                    phi_r4_4 = temp_r4_6;
                    phi_ctr_10 = temp_ctr_10;
                    phi_r4_5 = temp_r4_6;
                } while (temp_ctr_10 != 0);
            }
            phi_ctr_11 = (u32) ((temp_r3_7 + 0x2F) - phi_r5_7) / 48U;
            if (phi_r5_7 < temp_r3_7) {
                do {
                    if (phi_r4_5 != NULL) {
                        M2C_FIELD(phi_r4_5, M2C_UNK **, 8) = &lbl_8_data_9A0;
                        M2C_FIELD(phi_r4_5, s32 *, 0) = (s32) M2C_FIELD(phi_r5_8, s32 *, 0);
                        M2C_FIELD(phi_r4_5, s32 *, 4) = (s32) M2C_FIELD(phi_r5_8, s32 *, 4);
                        M2C_FIELD(phi_r4_5, M2C_UNK **, 8) = &lbl_8_data_994;
                        M2C_FIELD(phi_r4_5, s32 *, 0xC) = (s32) M2C_FIELD(phi_r5_8, s32 *, 0xC);
                        M2C_FIELD(phi_r4_5, s32 *, 0x10) = (s32) M2C_FIELD(phi_r5_8, s32 *, 0x10);
                        M2C_FIELD(phi_r4_5, s32 *, 0x14) = (s32) M2C_FIELD(phi_r5_8, s32 *, 0x14);
                        M2C_FIELD(phi_r4_5, s32 *, 0x18) = (s32) M2C_FIELD(phi_r5_8, s32 *, 0x18);
                        M2C_FIELD(phi_r4_5, s32 *, 0x1C) = (s32) M2C_FIELD(phi_r5_8, s32 *, 0x1C);
                        M2C_FIELD(phi_r4_5, u8 *, 0x20) = (u8) M2C_FIELD(phi_r5_8, u8 *, 0x20);
                        M2C_FIELD(phi_r4_5, s32 *, 0x24) = (s32) M2C_FIELD(phi_r5_8, s32 *, 0x24);
                        M2C_FIELD(phi_r4_5, s32 *, 0x28) = (s32) M2C_FIELD(phi_r5_8, s32 *, 0x28);
                        M2C_FIELD(phi_r4_5, s32 *, 0x2C) = (s32) M2C_FIELD(phi_r5_8, s32 *, 0x2C);
                    }
                    spC += 1;
                    temp_ctr_11 = phi_ctr_11 - 1;
                    phi_r4_5 += 0x30;
                    phi_r5_8 += 0x30;
                    phi_ctr_11 = temp_ctr_11;
                } while (temp_ctr_11 != 0);
            }
            if (&sp8 != arg0) {
                temp_r3_8 = sp8;
                sp8 = M2C_FIELD(arg0, u32 *, 0);
                M2C_FIELD(arg0, u32 *, 0) = temp_r3_8;
                temp_r3_9 = sp10;
                sp10 = M2C_FIELD(arg0, void **, 8);
                M2C_FIELD(arg0, void **, 8) = temp_r3_9;
                temp_r3_10 = spC;
                spC = M2C_FIELD(arg0, u32 *, 4);
                M2C_FIELD(arg0, u32 *, 4) = temp_r3_10;
            }
            phi_r27_2 = sp10 + (spC * 0x30);
loop_101:
            if (phi_r27_2 > sp10) {
                temp_r27 = phi_r27_2 - 0x30;
                M2C_FIELD(M2C_FIELD(temp_r27, void **, 8), M2C_UNK (**)(void *, M2C_UNK), 8)(temp_r27, -1);
                phi_r27_2 = temp_r27;
                goto loop_101;
            }
            spC = 0;
            temp_cr0_eq = sp10 == NULL;
            if ((temp_cr0_eq == 0) && (temp_cr0_eq == 0)) {
                temp_r3_11 = sp10 - 0x10;
                if (temp_r3_11 & 0xF) {
                    fn_801F75F0((u32) &lbl_8_rodata_304, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                    return;
                }
                if ((s32) M2C_FIELD(temp_r3_11, s32 *, 0xC) != 0) {
                    fn_801F75F0((u32) &lbl_8_rodata_330, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                    return;
                }
                if ((sp10 < (u32) lbl_8_bss_10) || (sp10 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                    fn_801F75F0((u32) &lbl_8_rodata_364, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
                    return;
                }
                temp_r4_7 = M2C_FIELD(temp_r3_11, M2C_UNK ***, 4);
                if (temp_r4_7 != NULL) {
                    *temp_r4_7 = M2C_FIELD(temp_r3_11, M2C_UNK **, 0);
                }
                temp_r4_8 = M2C_FIELD(temp_r3_11, M2C_UNK **, 0);
                if (temp_r4_8 != NULL) {
                    M2C_FIELD(temp_r4_8, M2C_UNK ***, 4) = (M2C_UNK **) M2C_FIELD(temp_r3_11, M2C_UNK ***, 4);
                }
                if ((M2C_UNK *) lbl_8_bss_2C == temp_r3_11) {
                    lbl_8_bss_2C = M2C_FIELD(temp_r3_11, M2C_UNK **, 0);
                }
                temp_r7_3 = M2C_FIELD(temp_r3_11, u32 *, 8);
                phi_r6_5 = (1 << (temp_r7_3 + (lbl_8_bss_30 + 1))) + 0x10;
                if (temp_r7_3 >= (u32) lbl_8_bss_34) {
                    phi_r6_5 = ((temp_r7_3 + 0xF) & 0xFFFFFFF0) + 0x10;
                }
                if ((u32) lbl_8_bss_18 == (u32) (temp_r3_11 + phi_r6_5)) {
                    lbl_8_bss_18 = temp_r3_11;
                    lbl_8_bss_1C += phi_r6_5;
                    return;
                }
                if (temp_r7_3 >= (u32) lbl_8_bss_34) {
                    if ((M2C_UNK *) lbl_8_bss_28 != NULL) {
                        M2C_FIELD(lbl_8_bss_28, u32 *, 4) = temp_r3_11;
                    }
                    M2C_FIELD(temp_r3_11, M2C_UNK ***, 4) = NULL;
                    M2C_FIELD(temp_r3_11, M2C_UNK **, 0) = (M2C_UNK *) lbl_8_bss_28;
                    lbl_8_bss_28 = (M2C_UNK *) temp_r3_11;
                    return;
                }
                M2C_FIELD(temp_r3_11, M2C_UNK **, 0) = (M2C_UNK *) *(lbl_8_bss_24 + (temp_r7_3 * 4));
                *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_11, u32 *, 8) * 4)) = temp_r3_11;
            }
        }
    }
}