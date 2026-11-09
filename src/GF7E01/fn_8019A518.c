#include "types.h"

u32 fn_8019A518(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6, u32 arg7) {
    s16 *var_r6_2;
    s16 *var_r7;
    s16 *var_r7_3;
    s32 temp_r0;
    s32 temp_r10;
    s32 temp_r4;
    s32 temp_r5;
    s32 temp_r6;
    s32 temp_r6_2;
    s32 temp_r7_2;
    s32 temp_r9;
    s32 var_ctr_2;
    s32 var_ctr_4;
    s32 var_r3_2;
    s32 var_r4_2;
    s32 var_r8;
    u16 *var_r6_3;
    s32 temp_r10_10;
    s32 temp_r10_11;
    s32 temp_r10_12;
    s32 temp_r10_13;
    s32 temp_r10_14;
    s32 temp_r10_15;
    s32 temp_r10_16;
    s32 temp_r10_17;
    s32 temp_r10_2;
    s32 temp_r10_3;
    s32 temp_r10_4;
    s32 temp_r10_5;
    s32 temp_r10_6;
    s32 temp_r10_7;
    s32 temp_r10_8;
    s32 temp_r10_9;
    s32 temp_r4_2;
    s32 temp_r4_3;
    s32 temp_r4_4;
    s32 temp_r6_10;
    s32 temp_r6_3;
    s32 temp_r6_4;
    s32 temp_r6_5;
    s32 temp_r6_6;
    s32 temp_r6_7;
    s32 temp_r6_8;
    s32 temp_r6_9;
    u32 temp_r31;
    u32 var_ctr;
    u32 var_ctr_3;
    u32 var_r3;
    u8 *temp_r0_2;
    u8 *temp_r30;
    u8 *temp_r7;
    u8 *var_r4;
    u8 *var_r5;
    u8 *var_r5_2;
    u8 *var_r6;
    u8 *var_r7_2;
    u8 *var_r8_2;

    var_r3 = arg0;
    temp_r31 = var_r3;
    temp_r30 = M2C_FIELD(var_r3, void **, 0x48);
    if ((s32) M2C_FIELD(var_r3, s32 *, 4) == 1) {
        var_r3 = fn_801A4ADC(M2C_FIELD(temp_r31, void **, 8));
        if ((s32) var_r3 == 0) {
            M2C_FIELD(temp_r31, M2C_UNK (**)(s32, s32, s32, s32), 0x78)(M2C_FIELD(temp_r31, s32 *, 0x7C), temp_r31 + 0x68, temp_r31 + 0x6C, temp_r31 + 0x70);
            temp_r5 = M2C_FIELD(temp_r31, s32 *, 0x68);
            temp_r4 = M2C_FIELD(temp_r31, s32 *, 0x6C);
            var_r3_2 = M2C_FIELD(temp_r31, s32 *, 0x60) - temp_r5;
            if (var_r3_2 > temp_r4) {
                var_r3_2 = temp_r4;
            }
            temp_r0 = M2C_FIELD(temp_r31, s32 *, 0x4C);
            if (var_r3_2 > temp_r0) {
                var_r3_2 = temp_r0;
            }
            temp_r6 = M2C_FIELD(temp_r31, s32 *, 0x5C);
            temp_r0_2 = (unsigned char *)((unsigned char *)(temp_r6 + (temp_r5 * 2)));
            if ((s8) M2C_FIELD(temp_r31, u8 *, 0xE) == 2) {
                var_r8 = 0;
                temp_r7 = (unsigned char *)((unsigned char *)(temp_r6 + ((M2C_FIELD(temp_r31, s32 *, 0x64) + temp_r5) * 2)));
                if (var_r3_2 > 0) {
                    temp_r10 = var_r3_2 - 8;
                    if (var_r3_2 > 8) {
                        var_r4 = temp_r30;
                        var_r5 = temp_r0_2;
                        var_r6 = temp_r7;
                        for (; var_r8 < temp_r10; var_r8 += 8) {
                                temp_r10_2 = M2C_FIELD(var_r4, u16 *, 0);
                                M2C_FIELD(var_r5, s16 *, 0) = (s16) (((temp_r10_2 >> 8) | (temp_r10_2 << 8)));
                                temp_r10_3 = M2C_FIELD(var_r4, u16 *, 2);
                                M2C_FIELD(var_r6, s16 *, 0) = (s16) (((temp_r10_3 >> 8) | (temp_r10_3 << 8)));
                                temp_r10_4 = M2C_FIELD(var_r4, u16 *, 4);
                                M2C_FIELD(var_r5, s16 *, 2) = (s16) (((temp_r10_4 >> 8) | (temp_r10_4 << 8)));
                                temp_r10_5 = M2C_FIELD(var_r4, u16 *, 6);
                                M2C_FIELD(var_r6, s16 *, 2) = (s16) (((temp_r10_5 >> 8) | (temp_r10_5 << 8)));
                                temp_r10_6 = M2C_FIELD(var_r4, u16 *, 8);
                                M2C_FIELD(var_r5, s16 *, 4) = (s16) (((temp_r10_6 >> 8) | (temp_r10_6 << 8)));
                                temp_r10_7 = M2C_FIELD(var_r4, u16 *, 0xA);
                                M2C_FIELD(var_r6, s16 *, 4) = (s16) (((temp_r10_7 >> 8) | (temp_r10_7 << 8)));
                                temp_r10_8 = M2C_FIELD(var_r4, u16 *, 0xC);
                                M2C_FIELD(var_r5, s16 *, 6) = (s16) (((temp_r10_8 >> 8) | (temp_r10_8 << 8)));
                                temp_r10_9 = M2C_FIELD(var_r4, u16 *, 0xE);
                                M2C_FIELD(var_r6, s16 *, 6) = (s16) (((temp_r10_9 >> 8) | (temp_r10_9 << 8)));
                                temp_r10_10 = M2C_FIELD(var_r4, u16 *, 0x10);
                                M2C_FIELD(var_r5, s16 *, 8) = (s16) (((temp_r10_10 >> 8) | (temp_r10_10 << 8)));
                                temp_r10_11 = M2C_FIELD(var_r4, u16 *, 0x12);
                                M2C_FIELD(var_r6, s16 *, 8) = (s16) (((temp_r10_11 >> 8) | (temp_r10_11 << 8)));
                                temp_r10_12 = M2C_FIELD(var_r4, u16 *, 0x14);
                                M2C_FIELD(var_r5, s16 *, 0xA) = (s16) (((temp_r10_12 >> 8) | (temp_r10_12 << 8)));
                                temp_r10_13 = M2C_FIELD(var_r4, u16 *, 0x16);
                                M2C_FIELD(var_r6, s16 *, 0xA) = (s16) (((temp_r10_13 >> 8) | (temp_r10_13 << 8)));
                                temp_r10_14 = M2C_FIELD(var_r4, u16 *, 0x18);
                                M2C_FIELD(var_r5, s16 *, 0xC) = (s16) (((temp_r10_14 >> 8) | (temp_r10_14 << 8)));
                                temp_r10_15 = M2C_FIELD(var_r4, u16 *, 0x1A);
                                M2C_FIELD(var_r6, s16 *, 0xC) = (s16) (((temp_r10_15 >> 8) | (temp_r10_15 << 8)));
                                temp_r10_16 = M2C_FIELD(var_r4, u16 *, 0x1C);
                                temp_r9 = (u32) temp_r10_16 << 8;
                                M2C_FIELD(var_r5, s16 *, 0xE) = (s16) (temp_r9 | ((temp_r10_16 >> 8) & 0xFF));
                                var_r5 += 0x10;
                                temp_r10_17 = M2C_FIELD(var_r4, u16 *, 0x1E);
                                var_r4 += 0x20;
                                M2C_FIELD(var_r6, s16 *, 0xE) = (s16) (((temp_r10_17 >> 8) | (temp_r10_17 << 8)));
                                var_r6 += 0x10;
                        }
                    }
                    temp_r9 = var_r8 * 2;
                    var_r5_2 = temp_r30 + (var_r8 * 4);
                    var_r6_2 = (short *)(temp_r0_2 + temp_r9);
                    var_r7 = (short *)(temp_r7 + temp_r9);
                    for (; var_r8 < var_r3_2; var_r8++) {
                        temp_r4_2 = M2C_FIELD(var_r5_2, u16 *, 0);
                        *var_r6_2 = ((temp_r4_2 >> 8) | (temp_r4_2 << 8));
                        var_r6_2 += 1;
                        temp_r4_3 = M2C_FIELD(var_r5_2, u16 *, 2);
                        var_r5_2 += 4;
                        *var_r7 = ((temp_r4_3 >> 8) | (temp_r4_3 << 8));
                        var_r7 += 1;
                    }
                }
            } else {
                var_r4_2 = 0;
                if (var_r3_2 > 0) {
                    temp_r6_2 = var_r3_2 - 8;
                    if (var_r3_2 > 8) {
                        var_r7_2 = temp_r30;
                        var_r8_2 = temp_r0_2;
                        for (; var_r4_2 < temp_r6_2; var_r4_2 += 8) {
                                temp_r6_3 = M2C_FIELD(var_r7_2, u16 *, 0);
                                M2C_FIELD(var_r8_2, s16 *, 0) = (s16) (((temp_r6_3 >> 8) | (temp_r6_3 << 8)));
                                temp_r6_4 = M2C_FIELD(var_r7_2, u16 *, 2);
                                M2C_FIELD(var_r8_2, s16 *, 2) = (s16) (((temp_r6_4 >> 8) | (temp_r6_4 << 8)));
                                temp_r6_5 = M2C_FIELD(var_r7_2, u16 *, 4);
                                M2C_FIELD(var_r8_2, s16 *, 4) = (s16) (((temp_r6_5 >> 8) | (temp_r6_5 << 8)));
                                temp_r6_6 = M2C_FIELD(var_r7_2, u16 *, 6);
                                M2C_FIELD(var_r8_2, s16 *, 6) = (s16) (((temp_r6_6 >> 8) | (temp_r6_6 << 8)));
                                temp_r6_7 = M2C_FIELD(var_r7_2, u16 *, 8);
                                M2C_FIELD(var_r8_2, s16 *, 8) = (s16) (((temp_r6_7 >> 8) | (temp_r6_7 << 8)));
                                temp_r6_8 = M2C_FIELD(var_r7_2, u16 *, 0xA);
                                M2C_FIELD(var_r8_2, s16 *, 0xA) = (s16) (((temp_r6_8 >> 8) | (temp_r6_8 << 8)));
                                temp_r6_9 = M2C_FIELD(var_r7_2, u16 *, 0xC);
                                M2C_FIELD(var_r8_2, s16 *, 0xC) = (s16) (((temp_r6_9 >> 8) | (temp_r6_9 << 8)));
                                temp_r6_10 = M2C_FIELD(var_r7_2, u16 *, 0xE);
                                var_r7_2 += 0x10;
                                M2C_FIELD(var_r8_2, s16 *, 0xE) = (s16) (((temp_r6_10 >> 8) | (temp_r6_10 << 8)));
                                var_r8_2 += 0x10;
                        }
                    }
                    temp_r7_2 = var_r4_2 * 2;
                    var_r6_3 = (unsigned short *)(temp_r30 + temp_r7_2);
                    var_r7_3 = (short *)(temp_r0_2 + temp_r7_2);
                    for (; var_r4_2 < var_r3_2; var_r4_2++) {
                        temp_r4_4 = *var_r6_3;
                        var_r6_3 += 1;
                        *var_r7_3 = ((temp_r4_4 >> 8) | (temp_r4_4 << 8));
                        var_r7_3 += 1;
                    }
                }
            }
            M2C_FIELD(temp_r31, s32 *, 0x90) = var_r3_2;
            var_r3 = (s8) M2C_FIELD(temp_r31, u8 *, 0xE) * (var_r3_2 * 2);
            M2C_FIELD(temp_r31, u32 *, 0x94) = var_r3;
            M2C_FIELD(temp_r31, s32 *, 4) = 2;
        }
    }
    if ((s32) M2C_FIELD(temp_r31, s32 *, 4) == 2) {
        var_r3 = M2C_FIELD(temp_r31, u32 (**)(s32, u32, s32), 0x80)(M2C_FIELD(temp_r31, s32 *, 0x84), M2C_FIELD(temp_r31, u32 *, 0x94), M2C_FIELD(temp_r31, s32 *, 0x90));
        M2C_FIELD(temp_r31, s32 *, 4) = 3;
    }
    return var_r3;
}
