#include "types.h"

u32 fn_8019D4B8(u32 arg0) {
    s32 temp_r0;
    s32 temp_r3;
    s32 temp_r4;
    s32 temp_r6;
    s32 temp_r6_3;
    s32 temp_r7;
    s32 temp_r7_2;
    s32 temp_r9;
    s32 var_ctr_2;
    s32 var_ctr_4;
    s32 var_r4;
    s32 var_r5;
    s32 var_r8_3;
    u16 *var_r3_2;
    u16 *var_r4_2;
    u16 *var_r6_2;
    u16 *var_r8_2;
    u16 temp_r0_3;
    u16 temp_r0_4;
    u16 temp_r3_3;
    u16 temp_r6_2;
    u32 temp_r30;
    u32 var_ctr;
    u32 var_ctr_3;
    u32 var_r3;
    u8 *temp_r0_2;
    u8 *temp_r31;
    u8 *temp_r3_2;
    u8 *var_r10;
    u8 *var_r6;
    u8 *var_r7;
    u8 *var_r7_2;
    u8 *var_r8;
    u8 *var_r9;

    var_r3 = arg0;
    temp_r30 = var_r3;
    temp_r31 = M2C_FIELD(var_r3, void **, 0x48);
    if ((s32) M2C_FIELD(var_r3, s32 *, 4) == 1) {
        var_r3 = fn_801A4ADC(M2C_FIELD(temp_r30, void **, 8));
        if ((s32) var_r3 == 0) {
            M2C_FIELD(temp_r30, M2C_UNK (**)(s32, s32, s32, s32), 0x78)(M2C_FIELD(temp_r30, s32 *, 0x7C), temp_r30 + 0x68, temp_r30 + 0x6C, temp_r30 + 0x70);
            temp_r6 = M2C_FIELD(temp_r30, s32 *, 0x68);
            temp_r3 = M2C_FIELD(temp_r30, s32 *, 0x6C);
            var_r5 = M2C_FIELD(temp_r30, s32 *, 0x60) - temp_r6;
            if (var_r5 > temp_r3) {
                var_r5 = temp_r3;
            }
            temp_r0 = M2C_FIELD(temp_r30, s32 *, 0x4C);
            if (var_r5 > temp_r0) {
                var_r5 = temp_r0;
            }
            temp_r7 = M2C_FIELD(temp_r30, s32 *, 0x5C);
            temp_r0_2 = (unsigned char *)(temp_r7 + (temp_r6 * 2));
            if ((s8) M2C_FIELD(temp_r30, u8 *, 0xE) == 2) {
                var_r4 = 0;
                temp_r3_2 = (unsigned char *)(temp_r7 + ((M2C_FIELD(temp_r30, s32 *, 0x64) + temp_r6) * 2));
                if (var_r5 > 0) {
                    temp_r7_2 = var_r5 - 8;
                    if (var_r5 > 8) {
                        var_r8 = temp_r31;
                        var_r9 = temp_r0_2;
                        var_r10 = temp_r3_2;
                        for (; var_r4 < temp_r7_2; var_r4 += 8) {
                                M2C_FIELD(var_r9, u16 *, 0) = (u16) M2C_FIELD(var_r8, u16 *, 0);
                                M2C_FIELD(var_r10, u16 *, 0) = (u16) M2C_FIELD(var_r8, u16 *, 2);
                                M2C_FIELD(var_r9, u16 *, 2) = (u16) M2C_FIELD(var_r8, u16 *, 4);
                                M2C_FIELD(var_r10, u16 *, 2) = (u16) M2C_FIELD(var_r8, u16 *, 6);
                                M2C_FIELD(var_r9, u16 *, 4) = (u16) M2C_FIELD(var_r8, u16 *, 8);
                                M2C_FIELD(var_r10, u16 *, 4) = (u16) M2C_FIELD(var_r8, u16 *, 0xA);
                                M2C_FIELD(var_r9, u16 *, 6) = (u16) M2C_FIELD(var_r8, u16 *, 0xC);
                                M2C_FIELD(var_r10, u16 *, 6) = (u16) M2C_FIELD(var_r8, u16 *, 0xE);
                                M2C_FIELD(var_r9, u16 *, 8) = (u16) M2C_FIELD(var_r8, u16 *, 0x10);
                                M2C_FIELD(var_r10, u16 *, 8) = (u16) M2C_FIELD(var_r8, u16 *, 0x12);
                                M2C_FIELD(var_r9, u16 *, 0xA) = (u16) M2C_FIELD(var_r8, u16 *, 0x14);
                                M2C_FIELD(var_r10, u16 *, 0xA) = (u16) M2C_FIELD(var_r8, u16 *, 0x16);
                                M2C_FIELD(var_r9, u16 *, 0xC) = (u16) M2C_FIELD(var_r8, u16 *, 0x18);
                                M2C_FIELD(var_r10, u16 *, 0xC) = (u16) M2C_FIELD(var_r8, u16 *, 0x1A);
                                M2C_FIELD(var_r9, u16 *, 0xE) = (u16) M2C_FIELD(var_r8, u16 *, 0x1C);
                                var_r9 += 0x10;
                                temp_r6_2 = M2C_FIELD(var_r8, u16 *, 0x1E);
                                var_r8 += 0x20;
                                M2C_FIELD(var_r10, u16 *, 0xE) = temp_r6_2;
                                var_r10 += 0x10;
                        }
                    }
                    temp_r9 = var_r4 * 2;
                    var_r7 = temp_r31 + (var_r4 * 4);
                    var_r8_2 = (unsigned short *)(temp_r0_2 + temp_r9);
                    var_r3_2 = (unsigned short *)(temp_r3_2 + temp_r9);
                    for (; var_r4 < var_r5; var_r4++) {
                        *var_r8_2 = M2C_FIELD(var_r7, u16 *, 0);
                        var_r8_2 += 1;
                        temp_r0_3 = M2C_FIELD(var_r7, u16 *, 2);
                        var_r7 += 4;
                        *var_r3_2 = temp_r0_3;
                        var_r3_2 += 1;
                    }
                }
            } else {
                var_r8_3 = 0;
                if (var_r5 > 0) {
                    temp_r4 = var_r5 - 8;
                    if (var_r5 > 8) {
                        var_r6 = temp_r31;
                        var_r7_2 = temp_r0_2;
                        for (; var_r8_3 < temp_r4; var_r8_3 += 8) {
                                M2C_FIELD(var_r7_2, u16 *, 0) = (u16) M2C_FIELD(var_r6, u16 *, 0);
                                M2C_FIELD(var_r7_2, u16 *, 2) = (u16) M2C_FIELD(var_r6, u16 *, 2);
                                M2C_FIELD(var_r7_2, u16 *, 4) = (u16) M2C_FIELD(var_r6, u16 *, 4);
                                M2C_FIELD(var_r7_2, u16 *, 6) = (u16) M2C_FIELD(var_r6, u16 *, 6);
                                M2C_FIELD(var_r7_2, u16 *, 8) = (u16) M2C_FIELD(var_r6, u16 *, 8);
                                M2C_FIELD(var_r7_2, u16 *, 0xA) = (u16) M2C_FIELD(var_r6, u16 *, 0xA);
                                M2C_FIELD(var_r7_2, u16 *, 0xC) = (u16) M2C_FIELD(var_r6, u16 *, 0xC);
                                temp_r3_3 = M2C_FIELD(var_r6, u16 *, 0xE);
                                var_r6 += 0x10;
                                M2C_FIELD(var_r7_2, u16 *, 0xE) = temp_r3_3;
                                var_r7_2 += 0x10;
                        }
                    }
                    temp_r6_3 = var_r8_3 * 2;
                    var_r4_2 = (unsigned short *)(temp_r31 + temp_r6_3);
                    var_r6_2 = (unsigned short *)(temp_r0_2 + temp_r6_3);
                    for (; var_r8_3 < var_r5; var_r8_3++) {
                        temp_r0_4 = *var_r4_2;
                        var_r4_2 += 1;
                        *var_r6_2 = temp_r0_4;
                        var_r6_2 += 1;
                    }
                }
            }
            M2C_FIELD(temp_r30, s32 *, 0x90) = var_r5;
            var_r3 = (s8) M2C_FIELD(temp_r30, u8 *, 0xE) * (var_r5 * 2);
            M2C_FIELD(temp_r30, u32 *, 0x94) = var_r3;
            M2C_FIELD(temp_r30, s32 *, 4) = 2;
        }
    }
    if ((s32) M2C_FIELD(temp_r30, s32 *, 4) == 2) {
        var_r3 = M2C_FIELD(temp_r30, u32 (**)(s32, u32, s32), 0x80)(M2C_FIELD(temp_r30, s32 *, 0x84), M2C_FIELD(temp_r30, u32 *, 0x94), M2C_FIELD(temp_r30, s32 *, 0x90));
        M2C_FIELD(temp_r30, s32 *, 4) = 3;
    }
    return var_r3;
}
