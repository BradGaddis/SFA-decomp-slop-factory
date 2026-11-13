#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

__declspec(section ".data") extern M2C_UNK lbl_80222EE0;
__declspec(section ".data") extern M2C_UNK lbl_80223318;
__declspec(section ".data") extern M2C_UNK lbl_8029E460;
__declspec(section ".data") extern u8 lbl_802A2A4C;
extern "C" u8 lbl_80385C80[];
extern "C" const f32 lbl_80386EA0;

extern "C" u32 fn_8001BC38(f32 farg0, f32 farg1, f32 farg2) {
    M2C_UNK *var_r10;
    M2C_UNK *var_r11;
    M2C_UNK *var_r3;
    M2C_UNK *var_r8;
    f32 var_f0;
    f32 var_f3;
    s32 *var_r26;
    s32 *var_r7_2;
    s32 temp_r0;
    s32 temp_r25_4;
    s32 temp_r25_5;
    s32 temp_r26_10;
    s32 temp_r26_11;
    s32 temp_r26_5;
    s32 temp_r26_6;
    s32 temp_r26_7;
    s32 temp_r26_8;
    s32 temp_r26_9;
    s32 temp_r27;
    s32 temp_r27_2;
    s32 temp_r3;
    s32 temp_r7;
    s32 var_ctr;
    s32 var_ctr_13;
    s32 var_ctr_2;
    s32 var_ctr_3;
    s32 var_ctr_4;
    s32 var_r12;
    s32 var_r26_2;
    s32 var_r27;
    s32 var_r29;
    s32 var_r30;
    s32 var_r4_2;
    s32 var_r6;
    s32 var_r8_2;
    s32 var_r9_2;
    s8 *var_r3_2;
    u32 temp_r4;
    u32 temp_r4_2;
    u32 temp_r4_3;
    u32 temp_r4_4;
    u32 temp_r5_2;
    u32 var_ctr_10;
    u32 var_ctr_11;
    u32 var_ctr_12;
    u32 var_ctr_14;
    u32 var_ctr_15;
    u32 var_ctr_5;
    u32 var_ctr_6;
    u32 var_ctr_7;
    u32 var_ctr_8;
    u32 var_ctr_9;
    u32 var_r10_2;
    u32 var_r12_2;
    u32 var_r12_3;
    u32 var_r12_4;
    u32 var_r12_5;
    u32 var_r9_3;
    u8 *var_r25;
    u8 *var_r25_2;
    u8 *var_r25_3;
    u8 *var_r25_4;
    u8 *var_r4;
    u8 *var_r7;
    u8 *var_r9;
    u8 temp_r25_3;
    u8 temp_r26;
    u8 temp_r26_2;
    u8 temp_r26_3;
    u8 temp_r26_4;
    u8 temp_r31;
    u8 var_r31;
    u8 var_r8_3;
    u8 *temp_r12;
    void *temp_r25;
    void *temp_r25_10;
    void *temp_r25_11;
    void *temp_r25_12;
    void *temp_r25_13;
    void *temp_r25_14;
    void *temp_r25_2;
    void *temp_r25_6;
    void *temp_r25_7;
    void *temp_r25_8;
    void *temp_r25_9;
    u8 *temp_r5;
    u8 *var_r3_3;

    u8 *sp8;
    var_r9 = &lbl_802A2A4C;
    var_r8 = &lbl_80222EE0;
    var_r12 = 0;
    var_r10 = &lbl_80223318;
    var_r7 = &lbl_802A2A4C;
    do {
        M2C_FIELD(var_r7, u8 *, 0) = -1U;
        M2C_FIELD(var_r7, s8 *, 0x14) = -1;
        var_r3_2 = (signed char *) (var_r7 + (0xC * 0x14));
        M2C_FIELD(var_r7, s8 *, 0x28) = -1;
        M2C_FIELD(var_r7, s8 *, 0x3C) = -1;
        M2C_FIELD(var_r7, s8 *, 0x50) = -1;
        M2C_FIELD(var_r7, s8 *, 0x64) = -1;
        M2C_FIELD(var_r7, s8 *, 0x78) = -1;
        M2C_FIELD(var_r7, s8 *, 0x8C) = -1;
        M2C_FIELD(var_r7, s8 *, 0xA0) = -1;
        M2C_FIELD(var_r7, s8 *, 0xB4) = -1;
        M2C_FIELD(var_r7, s8 *, 0xC8) = -1;
        M2C_FIELD(var_r7, s8 *, 0xDC) = -1;
        var_ctr = 0xD - 0xC;
        if (0xD > 0xC) {
            do {
                *var_r3_2 = -1;
                var_r3_2 += 0x14;
                var_ctr -= 1;
            } while (var_ctr != 0);
        }
        M2C_FIELD(var_r8, s8 *, 2) = -1;
        M2C_FIELD(var_r8, s8 *, 0x18) = -1;
        var_r3_3 = (unsigned char *) (var_r10 + (0xC * 0x16));
        M2C_FIELD(var_r8, s8 *, 0x2E) = -1;
        M2C_FIELD(var_r8, s8 *, 0x44) = -1;
        M2C_FIELD(var_r8, s8 *, 0x5A) = -1;
        M2C_FIELD(var_r8, s8 *, 0x70) = -1;
        M2C_FIELD(var_r8, s8 *, 0x86) = -1;
        M2C_FIELD(var_r8, s8 *, 0x9C) = -1;
        M2C_FIELD(var_r8, s8 *, 0xB2) = -1;
        M2C_FIELD(var_r8, s8 *, 0xC8) = -1;
        M2C_FIELD(var_r8, s8 *, 0xDE) = -1;
        M2C_FIELD(var_r8, s8 *, 0xF4) = -1;
        M2C_FIELD(var_r8, s8 *, 0x10A) = -1;
        M2C_FIELD(var_r8, s8 *, 0x120) = -1;
        M2C_FIELD(var_r8, s8 *, 0x136) = -1;
        M2C_FIELD(var_r8, s8 *, 0x14C) = -1;
        M2C_FIELD(var_r8, s8 *, 0x162) = -1;
        M2C_FIELD(var_r8, s8 *, 0x178) = -1;
        M2C_FIELD(var_r8, s8 *, 0x18E) = -1;
        M2C_FIELD(var_r8, s8 *, 0x1A4) = -1;
        M2C_FIELD(var_r8, s8 *, 0x1BA) = -1;
        M2C_FIELD(var_r8, s8 *, 0x1D0) = -1;
        M2C_FIELD(var_r8, s8 *, 0x1E6) = -1;
        M2C_FIELD(var_r8, s8 *, 0x1FC) = -1;
        M2C_FIELD(var_r8, s8 *, 0x212) = -1;
        M2C_FIELD(var_r8, s8 *, 0x228) = -1;
        M2C_FIELD(var_r8, s8 *, 0x23E) = -1;
        M2C_FIELD(var_r8, s8 *, 0x254) = -1;
        M2C_FIELD(var_r8, s8 *, 0x26A) = -1;
        M2C_FIELD(var_r8, s8 *, 0x280) = -1;
        M2C_FIELD(var_r8, s8 *, 0x296) = -1;
        M2C_FIELD(var_r8, s8 *, 0x2AC) = -1;
        M2C_FIELD(var_r8, s8 *, 0x2C2) = -1;
        M2C_FIELD(var_r8, s8 *, 0x2D8) = -1;
        M2C_FIELD(var_r8, s8 *, 0x2EE) = -1;
        M2C_FIELD(var_r8, s8 *, 0x304) = -1;
        M2C_FIELD(var_r8, s8 *, 0x31A) = -1;
        M2C_FIELD(var_r8, s8 *, 0x330) = -1;
        M2C_FIELD(var_r10, s8 *, 2) = -1;
        M2C_FIELD(var_r8, s8 *, 0x346) = -1;
        M2C_FIELD(var_r10, s8 *, 0x18) = -1;
        M2C_FIELD(var_r8, s8 *, 0x35C) = -1;
        M2C_FIELD(var_r10, s8 *, 0x2E) = -1;
        M2C_FIELD(var_r8, s8 *, 0x372) = -1;
        M2C_FIELD(var_r10, s8 *, 0x44) = -1;
        M2C_FIELD(var_r8, s8 *, 0x388) = -1;
        M2C_FIELD(var_r10, s8 *, 0x5A) = -1;
        M2C_FIELD(var_r8, s8 *, 0x39E) = -1;
        M2C_FIELD(var_r10, s8 *, 0x70) = -1;
        M2C_FIELD(var_r8, s8 *, 0x3B4) = -1;
        M2C_FIELD(var_r10, s8 *, 0x86) = -1;
        M2C_FIELD(var_r8, s8 *, 0x3CA) = -1;
        M2C_FIELD(var_r10, s8 *, 0x9C) = -1;
        M2C_FIELD(var_r8, s8 *, 0x3E0) = -1;
        M2C_FIELD(var_r10, s8 *, 0xB2) = -1;
        M2C_FIELD(var_r8, s8 *, 0x3F6) = -1;
        M2C_FIELD(var_r10, s8 *, 0xC8) = -1;
        M2C_FIELD(var_r8, s8 *, 0x40C) = -1;
        M2C_FIELD(var_r10, s8 *, 0xDE) = -1;
        M2C_FIELD(var_r8, s8 *, 0x422) = -1;
        M2C_FIELD(var_r10, s8 *, 0xF4) = -1;
        var_ctr_2 = 0xD - 0xC;
        if (0xCU < 0xDU) {
            do {
                M2C_FIELD(var_r3_3, s8 *, 2) = -1;
                var_r3_3 += 0x16;
                var_ctr_2 -= 1;
            } while (var_ctr_2 != 0);
        }
        var_r12 += 1;
        var_r8 += 1;
        var_r10 += 1;
        var_r7 += 1;
    } while (var_r12 < 0x14);
    var_r3 = &lbl_8029E460;
    if ((u32) M2C_FIELD(&lbl_8029E460, u32 *, 0x88) != 0U) {
        var_r26 = (int *) (&sp8[8]);
        var_r27 = 0;
        var_ctr_3 = 0xA;
        do {
            var_r8_2 = 0;
            temp_r25 = (void *) (lbl_80385C80 + var_r27);
            M2C_FIELD(var_r26, s32 *, 0) = 0;
            temp_r27 = var_r27 + 0x1B4;
            M2C_FIELD(var_r26, s32 *, 0) += M2C_FIELD(temp_r25, s32 *, 0x38);
            M2C_FIELD(var_r26, s32 *, 0) += M2C_FIELD(temp_r25, s32 *, 0x3C);
            M2C_FIELD(var_r26, s32 *, 0) += M2C_FIELD(temp_r25, s32 *, 0x40);
            M2C_FIELD(var_r26, s32 *, 0) += M2C_FIELD(temp_r25, s32 *, 0x44);
            M2C_FIELD(var_r26, s32 *, 0) += M2C_FIELD(temp_r25, s32 *, 0x48);
            temp_r25_2 = (void *) (lbl_80385C80 + temp_r27);
            M2C_FIELD(var_r26, s32 *, 0) += M2C_FIELD(temp_r25, s32 *, 0x4C);
            M2C_FIELD(var_r26, s32 *, 0) += M2C_FIELD(temp_r25, s32 *, 0x50);
            M2C_FIELD(var_r26, s32 *, 0) += M2C_FIELD(temp_r25, s32 *, 0x54);
            M2C_FIELD(var_r26, s32 *, 0) += M2C_FIELD(temp_r25, s32 *, 0x58);
            M2C_FIELD(var_r26, s32 *, 0) += M2C_FIELD(temp_r25, s32 *, 0x5C);
            M2C_FIELD(var_r26, s32 *, 4) = 0;
            var_r27 = temp_r27 + 0x1B4;
            M2C_FIELD(var_r26, s32 *, 4) = (s32) (M2C_FIELD(var_r26, s32 *, 4) + M2C_FIELD(temp_r25_2, s32 *, 0x38));
            M2C_FIELD(var_r26, s32 *, 4) = (s32) (M2C_FIELD(var_r26, s32 *, 4) + M2C_FIELD(temp_r25_2, s32 *, 0x3C));
            M2C_FIELD(var_r26, s32 *, 4) = (s32) (M2C_FIELD(var_r26, s32 *, 4) + M2C_FIELD(temp_r25_2, s32 *, 0x40));
            M2C_FIELD(var_r26, s32 *, 4) = (s32) (M2C_FIELD(var_r26, s32 *, 4) + M2C_FIELD(temp_r25_2, s32 *, 0x44));
            M2C_FIELD(var_r26, s32 *, 4) = (s32) (M2C_FIELD(var_r26, s32 *, 4) + M2C_FIELD(temp_r25_2, s32 *, 0x48));
            M2C_FIELD(var_r26, s32 *, 4) = (s32) (M2C_FIELD(var_r26, s32 *, 4) + M2C_FIELD(temp_r25_2, s32 *, 0x4C));
            M2C_FIELD(var_r26, s32 *, 4) = (s32) (M2C_FIELD(var_r26, s32 *, 4) + M2C_FIELD(temp_r25_2, s32 *, 0x50));
            M2C_FIELD(var_r26, s32 *, 4) = (s32) (M2C_FIELD(var_r26, s32 *, 4) + M2C_FIELD(temp_r25_2, s32 *, 0x54));
            M2C_FIELD(var_r26, s32 *, 4) = (s32) (M2C_FIELD(var_r26, s32 *, 4) + M2C_FIELD(temp_r25_2, s32 *, 0x58));
            M2C_FIELD(var_r26, s32 *, 4) = (s32) (M2C_FIELD(var_r26, s32 *, 4) + M2C_FIELD(temp_r25_2, s32 *, 0x5C));
            var_r26 += 8;
            var_ctr_3 -= 1;
        } while (var_ctr_3 != 0);
        var_r29 = 0;
        do {
            var_r31 = 0;
            var_r7_2 = (int *) (&sp8[0]);
            var_r6 = 0;
loop_56:
            if (var_r31 < (u32) M2C_FIELD(&lbl_8029E460, u32 *, 0x88)) {
                var_r4 = var_r9;
                temp_r12 = (unsigned char *) (lbl_80385C80 + var_r6);
                var_r30 = 0;
                var_ctr_4 = 0x14;
loop_12:
                switch (var_r29) {                  /* irregular */
                case 0:
                    temp_r26 = *var_r4;
                    if ((s8) temp_r26 >= 0) {
                        if ((s32) M2C_FIELD(lbl_80385C80 + (((s8) temp_r26 * 0x1B4) + 0x30), M2C_UNK *, 0) < (s32) M2C_FIELD(temp_r12, s32 *, 0x30)) {
                            goto block_20;
                        }
block_54:
                        var_r4 += 1;
                        var_r30 += 1;
                        var_ctr_4 -= 1;
                        if (var_ctr_4 != 0) {
                            goto loop_12;
                        }
                    } else {
block_20:
                        var_r25 = var_r9 + 0x12;
                        var_r12_2 = 0x13 - var_r30;
                        if (var_r30 <= 0x12) {
                            temp_r4 = var_r12_2 >> 3U;
                            var_ctr_5 = temp_r4;
                            if (temp_r4 != 0) {
                                do {
                                    M2C_FIELD(var_r25, u8 *, 1) = (u8) M2C_FIELD(var_r25, u8 *, 0);
                                    M2C_FIELD(var_r25, u8 *, 0) = M2C_FIELD(var_r25, u8 *, -1);
                                    M2C_FIELD(var_r25, u8 *, -1) = (u8) M2C_FIELD(var_r25, u8 *, -2);
                                    M2C_FIELD(var_r25, u8 *, -2) = (u8) M2C_FIELD(var_r25, u8 *, -3);
                                    M2C_FIELD(var_r25, u8 *, -3) = (u8) M2C_FIELD(var_r25, u8 *, -4);
                                    M2C_FIELD(var_r25, u8 *, -4) = (u8) M2C_FIELD(var_r25, u8 *, -5);
                                    M2C_FIELD(var_r25, u8 *, -5) = (u8) M2C_FIELD(var_r25, u8 *, -6);
                                    M2C_FIELD(var_r25, u8 *, -6) = (u8) M2C_FIELD(var_r25, u8 *, -7);
                                    var_r25 -= 8;
                                    var_ctr_5 -= 1;
                                } while (var_ctr_5 != 0);
                                var_r12_2 &= 7;
                                if (var_r12_2 != 0) {
                                    goto block_24;
                                }
                            } else {
block_24:
                                var_ctr_6 = var_r12_2;
                                do {
                                    M2C_FIELD(var_r25, u8 *, 1) = (u8) M2C_FIELD(var_r25, u8 *, 0);
                                    var_r25 -= 1;
                                    var_ctr_6 -= 1;
                                } while (var_ctr_6 != 0);
                            }
                        }
                        var_r9[var_r30] = var_r31;
                    }
                    break;
                case 1:
                    temp_r26_2 = *var_r4;
                    if ((s8) temp_r26_2 >= 0) {
                        if ((s32) *(lbl_80385C80 + (((s8) temp_r26_2 * 0x1B4) + 0x34)) < (s32) M2C_FIELD(temp_r12, u8 ***, 0x34)) {
                            goto block_29;
                        }
                        goto block_54;
                    }
block_29:
                    var_r25_2 = var_r9 + 0x12;
                    var_r12_3 = 0x13 - var_r30;
                    if (var_r30 <= 0x12) {
                        temp_r4_2 = var_r12_3 >> 3U;
                        var_ctr_7 = temp_r4_2;
                        if (temp_r4_2 != 0) {
                            do {
                                M2C_FIELD(var_r25_2, u8 *, 1) = (u8) M2C_FIELD(var_r25_2, u8 *, 0);
                                M2C_FIELD(var_r25_2, u8 *, 0) = M2C_FIELD(var_r25_2, u8 *, -1);
                                M2C_FIELD(var_r25_2, u8 *, -1) = (u8) M2C_FIELD(var_r25_2, u8 *, -2);
                                M2C_FIELD(var_r25_2, u8 *, -2) = (u8) M2C_FIELD(var_r25_2, u8 *, -3);
                                M2C_FIELD(var_r25_2, u8 *, -3) = (u8) M2C_FIELD(var_r25_2, u8 *, -4);
                                M2C_FIELD(var_r25_2, u8 *, -4) = (u8) M2C_FIELD(var_r25_2, u8 *, -5);
                                M2C_FIELD(var_r25_2, u8 *, -5) = (u8) M2C_FIELD(var_r25_2, u8 *, -6);
                                M2C_FIELD(var_r25_2, u8 *, -6) = (u8) M2C_FIELD(var_r25_2, u8 *, -7);
                                var_r25_2 -= 8;
                                var_ctr_7 -= 1;
                            } while (var_ctr_7 != 0);
                            var_r12_3 &= 7;
                            if (var_r12_3 != 0) {
                                goto block_33;
                            }
                        } else {
block_33:
                            var_ctr_8 = var_r12_3;
                            do {
                                M2C_FIELD(var_r25_2, u8 *, 1) = (u8) M2C_FIELD(var_r25_2, u8 *, 0);
                                var_r25_2 -= 1;
                                var_ctr_8 -= 1;
                            } while (var_ctr_8 != 0);
                        }
                    }
                    var_r9[var_r30] = var_r31;
                    break;
                case 12:
                    temp_r26_3 = *var_r4;
                    if ((s8) temp_r26_3 >= 0) {
                        if ((s32) (&sp8[0])[(s8) temp_r26_3] < (s32) *var_r7_2) {
                            goto block_38;
                        }
                        goto block_54;
                    }
block_38:
                    var_r25_3 = var_r9 + 0x12;
                    var_r12_4 = 0x13 - var_r30;
                    if (var_r30 <= 0x12) {
                        temp_r4_3 = var_r12_4 >> 3U;
                        var_ctr_9 = temp_r4_3;
                        if (temp_r4_3 != 0) {
                            do {
                                M2C_FIELD(var_r25_3, u8 *, 1) = (u8) M2C_FIELD(var_r25_3, u8 *, 0);
                                M2C_FIELD(var_r25_3, u8 *, 0) = M2C_FIELD(var_r25_3, u8 *, -1);
                                M2C_FIELD(var_r25_3, u8 *, -1) = (u8) M2C_FIELD(var_r25_3, u8 *, -2);
                                M2C_FIELD(var_r25_3, u8 *, -2) = (u8) M2C_FIELD(var_r25_3, u8 *, -3);
                                M2C_FIELD(var_r25_3, u8 *, -3) = (u8) M2C_FIELD(var_r25_3, u8 *, -4);
                                M2C_FIELD(var_r25_3, u8 *, -4) = (u8) M2C_FIELD(var_r25_3, u8 *, -5);
                                M2C_FIELD(var_r25_3, u8 *, -5) = (u8) M2C_FIELD(var_r25_3, u8 *, -6);
                                M2C_FIELD(var_r25_3, u8 *, -6) = (u8) M2C_FIELD(var_r25_3, u8 *, -7);
                                var_r25_3 -= 8;
                                var_ctr_9 -= 1;
                            } while (var_ctr_9 != 0);
                            var_r12_4 &= 7;
                            if (var_r12_4 != 0) {
                                goto block_42;
                            }
                        } else {
block_42:
                            var_ctr_10 = var_r12_4;
                            do {
                                M2C_FIELD(var_r25_3, u8 *, 1) = (u8) M2C_FIELD(var_r25_3, u8 *, 0);
                                var_r25_3 -= 1;
                                var_ctr_10 -= 1;
                            } while (var_ctr_10 != 0);
                        }
                    }
                    var_r9[var_r30] = var_r31;
                    break;
                default:
                    temp_r25_3 = *var_r4;
                    if ((s8) temp_r25_3 >= 0) {
                        if ((s32) *(lbl_80385C80 + var_r8_2 + (((s8) temp_r25_3 * 0x1B4) + 0x30)) < (s32) *(temp_r12 + (var_r8_2 + 0x30))) {
                            goto block_47;
                        }
                        goto block_54;
                    }
block_47:
                    var_r25_4 = var_r9 + 0x12;
                    var_r12_5 = 0x13 - var_r30;
                    if (var_r30 <= 0x12) {
                        temp_r4_4 = var_r12_5 >> 3U;
                        var_ctr_11 = temp_r4_4;
                        if (temp_r4_4 != 0) {
                            do {
                                M2C_FIELD(var_r25_4, u8 *, 1) = (u8) M2C_FIELD(var_r25_4, u8 *, 0);
                                M2C_FIELD(var_r25_4, u8 *, 0) = M2C_FIELD(var_r25_4, u8 *, -1);
                                M2C_FIELD(var_r25_4, u8 *, -1) = (u8) M2C_FIELD(var_r25_4, u8 *, -2);
                                M2C_FIELD(var_r25_4, u8 *, -2) = (u8) M2C_FIELD(var_r25_4, u8 *, -3);
                                M2C_FIELD(var_r25_4, u8 *, -3) = (u8) M2C_FIELD(var_r25_4, u8 *, -4);
                                M2C_FIELD(var_r25_4, u8 *, -4) = (u8) M2C_FIELD(var_r25_4, u8 *, -5);
                                M2C_FIELD(var_r25_4, u8 *, -5) = (u8) M2C_FIELD(var_r25_4, u8 *, -6);
                                M2C_FIELD(var_r25_4, u8 *, -6) = (u8) M2C_FIELD(var_r25_4, u8 *, -7);
                                var_r25_4 -= 8;
                                var_ctr_11 -= 1;
                            } while (var_ctr_11 != 0);
                            var_r12_5 &= 7;
                            if (var_r12_5 != 0) {
                                goto block_51;
                            }
                        } else {
block_51:
                            var_ctr_12 = var_r12_5;
                            do {
                                M2C_FIELD(var_r25_4, u8 *, 1) = (u8) M2C_FIELD(var_r25_4, u8 *, 0);
                                var_r25_4 -= 1;
                                var_ctr_12 -= 1;
                            } while (var_ctr_12 != 0);
                        }
                    }
                    var_r9[var_r30] = var_r31;
                    break;
                }
                var_r6 += 0x1B4;
                var_r7_2 += 4;
                var_r31 += 1;
                goto loop_56;
            }
            var_r29 += 1;
            var_r8_2 += 4;
            var_r9 += 0x14;
        } while (var_r29 < 0xD);
        var_r11 = &lbl_80223318;
        var_r10_2 = 0U;
        do {
            var_r8_3 = 0;
            var_r4_2 = 0;
            temp_r3 = (s8) M2C_FIELD(var_r11, u8 *, 0) * 4;
            temp_r0 = temp_r3 + 0xF0;
            var_r3 = (int *) (lbl_80385C80 + temp_r3);
loop_81:
            if (var_r8_3 < (u32) M2C_FIELD(&lbl_8029E460, u32 *, 0x88)) {
                temp_r5 = lbl_80385C80 + var_r4_2;
                var_r9_2 = 0;
                var_ctr_13 = 0x14;
loop_61:
                temp_r7 = var_r9_2 + 2;
                temp_r26_4 = *(var_r11 + temp_r7);
                if ((s8) temp_r26_4 >= 0) {
                    temp_r31 = M2C_FIELD(var_r11, u8 *, 1);
                    if ((s32) temp_r31 == 3) {
                        temp_r25_4 = M2C_FIELD(temp_r5, s32 *, 0xF4);
                        if (temp_r25_4 != 0) {
                            var_f3 = (f32) *(temp_r5 + temp_r0) / (f32) temp_r25_4;
                        } else {
                            var_f3 = lbl_80386EA0;
                        }
                        temp_r27_2 = (s8) temp_r26_4 * 0x1B4;
                        temp_r25_5 = *(lbl_80385C80 + (temp_r27_2 + 0xF4));
                        if (temp_r25_5 != 0) {
                            var_f0 = (f32) *(var_r3 + (temp_r27_2 + 0xF0)) / (f32) temp_r25_5;
                        } else {
                            var_f0 = lbl_80386EA0;
                        }
                        if (!(var_f0 < var_f3)) {
                            goto block_70;
                        }
                        goto block_72;
                    }
block_70:
                    if ((s8) temp_r31 != 3) {
                        if ((s32) *(var_r3 + (((s8) temp_r26_4 * 0x1B4) + 0xF0)) < (s32) *(temp_r5 + temp_r0)) {
                            goto block_72;
                        }
                        goto block_79;
                    }
block_79:
                    var_r9_2 += 1;
                    var_ctr_13 -= 1;
                    if (var_ctr_13 != 0) {
                        goto loop_61;
                    }
                } else {
block_72:
                    var_r9_3 = 0x13 - var_r9_2;
                    var_r26_2 = 0x12;
                    if (var_r9_2 <= 0x12) {
                        temp_r5_2 = var_r9_3 >> 3U;
                        var_ctr_14 = temp_r5_2;
                        if (temp_r5_2 != 0) {
                            do {
                                temp_r25_6 = var_r11 + var_r26_2;
                                temp_r26_5 = var_r26_2 - 1;
                                M2C_FIELD(temp_r25_6, u8 *, 3) = (u8) M2C_FIELD(temp_r25_6, u8 *, 2);
                                temp_r25_7 = var_r11 + temp_r26_5;
                                temp_r26_6 = temp_r26_5 - 1;
                                M2C_FIELD(temp_r25_7, u8 *, 3) = (u8) M2C_FIELD(temp_r25_7, u8 *, 2);
                                temp_r25_8 = var_r11 + temp_r26_6;
                                temp_r26_7 = temp_r26_6 - 1;
                                M2C_FIELD(temp_r25_8, u8 *, 3) = (u8) M2C_FIELD(temp_r25_8, u8 *, 2);
                                temp_r25_9 = var_r11 + temp_r26_7;
                                temp_r26_8 = temp_r26_7 - 1;
                                M2C_FIELD(temp_r25_9, u8 *, 3) = (u8) M2C_FIELD(temp_r25_9, u8 *, 2);
                                temp_r25_10 = var_r11 + temp_r26_8;
                                temp_r26_9 = temp_r26_8 - 1;
                                M2C_FIELD(temp_r25_10, u8 *, 3) = (u8) M2C_FIELD(temp_r25_10, u8 *, 2);
                                temp_r25_11 = var_r11 + temp_r26_9;
                                temp_r26_10 = temp_r26_9 - 1;
                                M2C_FIELD(temp_r25_11, u8 *, 3) = (u8) M2C_FIELD(temp_r25_11, u8 *, 2);
                                temp_r25_12 = var_r11 + temp_r26_10;
                                temp_r26_11 = temp_r26_10 - 1;
                                M2C_FIELD(temp_r25_12, u8 *, 3) = (u8) M2C_FIELD(temp_r25_12, u8 *, 2);
                                temp_r25_13 = var_r11 + temp_r26_11;
                                var_r26_2 = temp_r26_11 - 1;
                                M2C_FIELD(temp_r25_13, u8 *, 3) = (u8) M2C_FIELD(temp_r25_13, u8 *, 2);
                                var_ctr_14 -= 1;
                            } while (var_ctr_14 != 0);
                            var_r9_3 &= 7;
                            if (var_r9_3 != 0) {
                                goto block_76;
                            }
                        } else {
block_76:
                            var_ctr_15 = var_r9_3;
                            do {
                                temp_r25_14 = var_r11 + var_r26_2;
                                var_r26_2 -= 1;
                                M2C_FIELD(temp_r25_14, u8 *, 3) = (u8) M2C_FIELD(temp_r25_14, u8 *, 2);
                                var_ctr_15 -= 1;
                            } while (var_ctr_15 != 0);
                        }
                    }
                    *(var_r11 + temp_r7) = var_r8_3;
                }
                var_r4_2 += 0x1B4;
                var_r8_3 += 1;
                goto loop_81;
            }
            var_r10_2 += 1;
            var_r11 += 0x16;
        } while (var_r10_2 < 0xDU);
    }
    return (u32) var_r3;
}
