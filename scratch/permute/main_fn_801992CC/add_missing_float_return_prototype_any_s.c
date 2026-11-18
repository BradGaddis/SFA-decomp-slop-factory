#include "types.h"

u32 fn_801992CC(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6, u32 arg7) {
    s16 *var_r6_2;
    u8 *var_r4;
    s16 *var_r7_2;
    s32 temp_r0;
    s32 temp_r10;
    s32 temp_r4;
    s32 temp_r5;
    s32 var_r6_3;
    s32 temp_r7_3;
    s32 temp_r8;
    s32 temp_r9_2;
    s32 var_ctr_2;
    s32 var_ctr_4;
    s32 var_r3_2;
    u8 *var_r5_3;
    u8 temp_r8_2;
    u32 temp_r31;
    u32 var_ctr;
    u32 var_ctr_3;
    u32 var_r3;
    u8 temp_r0_3;
    u8 temp_r0_4;
    u8 temp_r10_2;
    u8 temp_r4_2;
    u8 temp_r4_3;
    u8 temp_r7_2;
    u8 *var_r6;
    u8 temp_r9;
    u8 *temp_r0_2;
    u8 *temp_r30;
    u8 *temp_r7;
    s16 *var_r7;
    u8 *var_r4_2;
    u8 *var_r5;
    u8 *var_r5_2;
    s32 temp_r6;
    u8 *var_r5_4;
    s32 var_r8;

    var_r3 = arg0;
    temp_r31 = var_r3;
    temp_r30 = M2C_FIELD(var_r3, void **, 0x48);
    if ((s32) M2C_FIELD(var_r3, s32 *, 4) == 1) {
        /* add `extern f32 fn_801A4ADC(s32);` at file scope if retail shows a bare `bl` with no conversion */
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
            temp_r0_2 = (unsigned char *)(temp_r6 + (temp_r5 * 2));
            if ((s8) M2C_FIELD(temp_r31, u8 *, 0xE) == 2) {
                var_r8 = 0;
                temp_r7 = (unsigned char *)(temp_r6 + ((M2C_FIELD(temp_r31, s32 *, 0x64) + temp_r5) * 2));
                if (0 < var_r3_2) {
                    temp_r10 = var_r3_2 - 8;
                    if (var_r3_2 > 8) {
                        var_r4 = temp_r30;
                        var_r5 = temp_r0_2;
                        var_r6 = temp_r7;
                        var_ctr = (u32) (temp_r10 + 7) >> 3U;
                        if (temp_r10 > 0) {
                            do {
                                var_r8 += 8;
                                M2C_FIELD(var_r5, s16 *, 0) = (s16) (((M2C_FIELD(var_r4, u8 *, 2) << 8) & 0xFF00) | (M2C_FIELD(var_r4, u8 *, 0) & ~0xFF00));
                                M2C_FIELD(var_r6, s16 *, 0) = (s16) (((M2C_FIELD(var_r4, u8 *, 3) << 8) & 0xFF00) | (M2C_FIELD(var_r4, u8 *, 1) & ~0xFF00));
                                M2C_FIELD(var_r5, s16 *, 2) = (s16) (((M2C_FIELD(var_r4, u8 *, 6) << 8) & 0xFF00) | (M2C_FIELD(var_r4, u8 *, 4) & ~0xFF00));
                                M2C_FIELD(var_r6, s16 *, 2) = (s16) (((M2C_FIELD(var_r4, u8 *, 7) << 8) & 0xFF00) | (M2C_FIELD(var_r4, u8 *, 5) & ~0xFF00));
                                M2C_FIELD(var_r5, s16 *, 4) = (s16) ((M2C_FIELD(var_r4, u8 *, 8) & ~0xFF00) | ((M2C_FIELD(var_r4, u8 *, 0xA) << 8) & 0xFF00));
                                M2C_FIELD(var_r6, s16 *, 4) = (s16) ((M2C_FIELD(var_r4, u8 *, 9) & ~0xFF00) | ((M2C_FIELD(var_r4, u8 *, 0xB) << 8) & 0xFF00));
                                M2C_FIELD(var_r5, s16 *, 6) = (s16) ((M2C_FIELD(var_r4, u8 *, 0xC) & ~0xFF00) | ((M2C_FIELD(var_r4, u8 *, 0xE) << 8) & 0xFF00));
                                M2C_FIELD(var_r6, s16 *, 6) = (s16) ((M2C_FIELD(var_r4, u8 *, 0xD) & ~0xFF00) | ((M2C_FIELD(var_r4, u8 *, 0xF) << 8) & 0xFF00));
                                M2C_FIELD(var_r5, s16 *, 8) = (s16) ((M2C_FIELD(var_r4, u8 *, 0x10) & ~0xFF00) | ((M2C_FIELD(var_r4, u8 *, 0x12) << 8) & 0xFF00));
                                M2C_FIELD(var_r6, s16 *, 8) = (s16) ((M2C_FIELD(var_r4, u8 *, 0x11) & ~0xFF00) | ((M2C_FIELD(var_r4, u8 *, 0x13) << 8) & 0xFF00));
                                M2C_FIELD(var_r5, s16 *, 0xA) = (s16) ((M2C_FIELD(var_r4, u8 *, 0x14) & ~0xFF00) | ((M2C_FIELD(var_r4, u8 *, 0x16) << 8) & 0xFF00));
                                M2C_FIELD(var_r6, s16 *, 0xA) = (s16) ((M2C_FIELD(var_r4, u8 *, 0x15) & ~0xFF00) | ((M2C_FIELD(var_r4, u8 *, 0x17) << 8) & 0xFF00));
                                M2C_FIELD(var_r5, s16 *, 0xC) = (s16) ((M2C_FIELD(var_r4, u8 *, 0x18) & ~0xFF00) | ((M2C_FIELD(var_r4, u8 *, 0x1A) << 8) & 0xFF00));
                                M2C_FIELD(var_r6, s16 *, 0xC) = (s16) ((M2C_FIELD(var_r4, u8 *, 0x19) & ~0xFF00) | ((M2C_FIELD(var_r4, u8 *, 0x1B) << 8) & 0xFF00));
                                M2C_FIELD(var_r5, s16 *, 0xE) = (s16) ((M2C_FIELD(var_r4, u8 *, 0x1C) & ~0xFF00) | ((M2C_FIELD(var_r4, u8 *, 0x1E) << 8) & 0xFF00));
                                var_r5 += 0x10;
                                temp_r9 = M2C_FIELD(var_r4, u8 *, 0x1F);
                                temp_r10_2 = M2C_FIELD(var_r4, u8 *, 0x1D);
                                var_r4 += 0x20;
                                M2C_FIELD(var_r6, s16 *, 0xE) = (s16) ((temp_r10_2 & ~0xFF00) | ((temp_r9 << 8) & 0xFF00));
                                var_r6 += 0x10;
                                var_ctr -= 1;
                            } while (var_ctr != 0);
                        }
                    }
                    temp_r9_2 = var_r8 * 2;
                    var_r5_2 = temp_r30 + (var_r8 * 4);
                    var_r6_2 = (short *)(temp_r0_2 + temp_r9_2);
                    var_r7 = (short *)(temp_r7 + temp_r9_2);
                    var_ctr_2 = var_r3_2 - var_r8;
                    if (var_r8 < var_r3_2) {
                        do {
                            *var_r6_2 = (M2C_FIELD(var_r5_2, u8 *, 0) & ~0xFF00) | ((M2C_FIELD(var_r5_2, u8 *, 2) << 8) & 0xFF00);
                            var_r6_2 += 2;
                            temp_r0_3 = M2C_FIELD(var_r5_2, u8 *, 3);
                            temp_r4_2 = M2C_FIELD(var_r5_2, u8 *, 1);
                            var_r5_2 += 4;
                            *var_r7 = (temp_r4_2 & ~0xFF00) | ((temp_r0_3 << 8) & 0xFF00);
                            var_r7 += 2;
                            var_ctr_2 -= 1;
                        } while (var_ctr_2 != 0);
                    }
                }
            } else {
                var_r6_3 = 0;
                if (var_r3_2 > 0) {
                    temp_r8 = var_r3_2 - 8;
                    if (var_r3_2 > 8) {
                        var_r4_2 = temp_r30;
                        var_r5_3 = temp_r0_2;
                        var_ctr_3 = (u32) (temp_r8 + 7) >> 3U;
                        if (temp_r8 > 0) {
                            do {
                                var_r6_3 += 8;
                                M2C_FIELD(var_r5_3, s16 *, 0) = (s16) ((M2C_FIELD(var_r4_2, u8 *, 0) & ~0xFF00) | ((M2C_FIELD(var_r4_2, u8 *, 1) << 8) & 0xFF00));
                                M2C_FIELD(var_r5_3, s16 *, 2) = (s16) ((M2C_FIELD(var_r4_2, u8 *, 2) & ~0xFF00) | ((M2C_FIELD(var_r4_2, u8 *, 3) << 8) & 0xFF00));
                                M2C_FIELD(var_r5_3, s16 *, 4) = (s16) ((M2C_FIELD(var_r4_2, u8 *, 4) & ~0xFF00) | ((M2C_FIELD(var_r4_2, u8 *, 5) << 8) & 0xFF00));
                                M2C_FIELD(var_r5_3, s16 *, 6) = (s16) ((M2C_FIELD(var_r4_2, u8 *, 6) & ~0xFF00) | ((M2C_FIELD(var_r4_2, u8 *, 7) << 8) & 0xFF00));
                                M2C_FIELD(var_r5_3, s16 *, 8) = (s16) ((M2C_FIELD(var_r4_2, u8 *, 8) & ~0xFF00) | ((M2C_FIELD(var_r4_2, u8 *, 9) << 8) & 0xFF00));
                                M2C_FIELD(var_r5_3, s16 *, 0xA) = (s16) ((M2C_FIELD(var_r4_2, u8 *, 0xA) & ~0xFF00) | ((M2C_FIELD(var_r4_2, u8 *, 0xB) << 8) & 0xFF00));
                                M2C_FIELD(var_r5_3, s16 *, 0xC) = (s16) ((M2C_FIELD(var_r4_2, u8 *, 0xC) & ~0xFF00) | ((M2C_FIELD(var_r4_2, u8 *, 0xD) << 8) & 0xFF00));
                                temp_r7_2 = M2C_FIELD(var_r4_2, u8 *, 0xF);
                                temp_r8_2 = M2C_FIELD(var_r4_2, u8 *, 0xE);
                                var_r4_2 += 0x10;
                                M2C_FIELD(var_r5_3, s16 *, 0xE) = (s16) ((temp_r8_2 & ~0xFF00) | ((temp_r7_2 << 8) & 0xFF00));
                                var_r5_3 += 0x10;
                                var_ctr_3 -= 1;
                            } while (var_ctr_3 != 0);
                        }
                    }
                    temp_r7_3 = var_r6_3 * 2;
                    var_r5_4 = temp_r30 + temp_r7_3;
                    var_r7_2 = (short *)(temp_r0_2 + temp_r7_3);
                    var_ctr_4 = var_r3_2 - var_r6_3;
                    if (var_r6_3 < var_r3_2) {
                        do {
                            temp_r0_4 = M2C_FIELD(var_r5_4, u8 *, 1);
                            temp_r4_3 = M2C_FIELD(var_r5_4, u8 *, 0);
                            var_r5_4 += 2;
                            *var_r7_2 = (temp_r4_3 & ~0xFF00) | ((temp_r0_4 << 8) & 0xFF00);
                            var_r7_2 += 2;
                            var_ctr_4 -= 1;
                        } while (var_ctr_4 != 0);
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
