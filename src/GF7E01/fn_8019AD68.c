#include "types.h"

__declspec(section ".data") extern s16 lbl_80296FA0[];

u32 fn_8019AD68(u32 arg0) {
    s16 *var_r6_2;
    s16 *var_r7;
    s16 *var_r7_2;
    s32 temp_r0;
    s32 temp_r10_2;
    s32 temp_r11;
    s32 temp_r3;
    s32 temp_r4;
    s32 temp_r5;
    s32 temp_r7_2;
    s32 var_ctr_2;
    s32 var_ctr_4;
    s32 var_r6_3;
    s32 var_r8;
    s32 var_r9;
    u32 temp_r30;
    u32 var_ctr;
    u32 var_ctr_3;
    u32 var_r3;
    u8 *var_r4_3;
    u8 temp_r0_3;
    u8 temp_r0_4;
    u8 temp_r10;
    u8 *temp_r0_2;
    u8 *temp_r31;
    void *__restrict temp_r5_2;
    u8 *temp_r7;
    u8 *var_r4;
    u8 *var_r4_2;
    u8 *var_r5;
    u8 *var_r5_2;
    u8 *var_r6;

    var_r3 = arg0;
    temp_r30 = var_r3;
    temp_r31 = M2C_FIELD(var_r3, void **, 0x48);
    if ((s32) M2C_FIELD(var_r3, s32 *, 4) == 1) {
        var_r3 = fn_801A4ADC(M2C_FIELD(temp_r30, void **, 8));
        if ((s32) var_r3 == 0) {
            M2C_FIELD(temp_r30, M2C_UNK (**)(s32, s32, s32, s32), 0x78)(M2C_FIELD(temp_r30, s32 *, 0x7C), temp_r30 + 0x68, temp_r30 + 0x6C, temp_r30 + 0x70);
            temp_r4 = M2C_FIELD(temp_r30, s32 *, 0x68);
            temp_r3 = M2C_FIELD(temp_r30, s32 *, 0x6C);
            var_r9 = M2C_FIELD(temp_r30, s32 *, 0x60) - temp_r4;
            if (var_r9 > temp_r3) {
                var_r9 = temp_r3;
            }
            temp_r0 = M2C_FIELD(temp_r30, s32 *, 0x4C);
            if (var_r9 > temp_r0) {
                var_r9 = temp_r0;
            }
            temp_r5 = M2C_FIELD(temp_r30, s32 *, 0x5C);
            temp_r0_2 = (unsigned char *)(temp_r5 + (temp_r4 * 2));
            if ((s8) M2C_FIELD(temp_r30, u8 *, 0xE) == 2) {
                var_r8 = 0;
                temp_r7 = (unsigned char *)(temp_r5 + ((M2C_FIELD(temp_r30, s32 *, 0x64) + temp_r4) * 2));
                if (var_r9 > 0) {
                    temp_r11 = var_r9 - 8;
                    if (var_r9 > 8) {
                        var_r4 = temp_r31;
                        var_r5 = temp_r0_2;
                        var_r6 = temp_r7;
                        for (; var_r8 < temp_r11; var_r8 += 8) {
                                M2C_FIELD(var_r5, s16 *, 0) = (s16) lbl_80296FA0[M2C_FIELD(var_r4, u8 *, 0)];
                                M2C_FIELD(var_r6, s16 *, 0) = (s16) lbl_80296FA0[M2C_FIELD(var_r4, u8 *, 1)];
                                M2C_FIELD(var_r5, s16 *, 2) = (s16) lbl_80296FA0[M2C_FIELD(var_r4, u8 *, 2)];
                                M2C_FIELD(var_r6, s16 *, 2) = (s16) lbl_80296FA0[M2C_FIELD(var_r4, u8 *, 3)];
                                M2C_FIELD(var_r5, s16 *, 4) = (s16) lbl_80296FA0[M2C_FIELD(var_r4, u8 *, 4)];
                                M2C_FIELD(var_r6, s16 *, 4) = (s16) lbl_80296FA0[M2C_FIELD(var_r4, u8 *, 5)];
                                M2C_FIELD(var_r5, s16 *, 6) = (s16) lbl_80296FA0[M2C_FIELD(var_r4, u8 *, 6)];
                                M2C_FIELD(var_r6, s16 *, 6) = (s16) lbl_80296FA0[M2C_FIELD(var_r4, u8 *, 7)];
                                M2C_FIELD(var_r5, s16 *, 8) = (s16) lbl_80296FA0[M2C_FIELD(var_r4, u8 *, 8)];
                                M2C_FIELD(var_r6, s16 *, 8) = (s16) lbl_80296FA0[M2C_FIELD(var_r4, u8 *, 9)];
                                M2C_FIELD(var_r5, s16 *, 0xA) = (s16) lbl_80296FA0[M2C_FIELD(var_r4, u8 *, 0xA)];
                                M2C_FIELD(var_r6, s16 *, 0xA) = (s16) lbl_80296FA0[M2C_FIELD(var_r4, u8 *, 0xB)];
                                M2C_FIELD(var_r5, s16 *, 0xC) = (s16) lbl_80296FA0[M2C_FIELD(var_r4, u8 *, 0xC)];
                                M2C_FIELD(var_r6, s16 *, 0xC) = (s16) lbl_80296FA0[M2C_FIELD(var_r4, u8 *, 0xD)];
                                M2C_FIELD(var_r5, s16 *, 0xE) = (s16) lbl_80296FA0[M2C_FIELD(var_r4, u8 *, 0xE)];
                                var_r5 += 0x10;
                                M2C_FIELD(var_r6, s16 *, 0xE) = (s16) lbl_80296FA0[M2C_FIELD(var_r4, u8 *, 0xF)];
                                var_r4 += 0x10;
                                var_r6 += 0x10;
                        }
                    }
                    temp_r10_2 = var_r8 * 2;
                    var_r5_2 = temp_r31 + temp_r10_2;
                    var_r6_2 = (short *)(temp_r0_2 + temp_r10_2);
                    var_r7 = (short *)(temp_r7 + temp_r10_2);
                    for (; var_r8 < var_r9; var_r8++) {
                        *var_r6_2 = lbl_80296FA0[M2C_FIELD(var_r5_2, u8 *, 0)];
                        var_r6_2 += 1;
                        *var_r7 = lbl_80296FA0[M2C_FIELD(var_r5_2, u8 *, 1)];
                        var_r5_2 += 2;
                        var_r7 += 1;
                    }
                }
            } else {
                var_r6_3 = 0;
                if (var_r9 > 0) {
                    temp_r7_2 = var_r9 - 8;
                    if (var_r9 > 8) {
                        var_r4_2 = temp_r0_2;
                        for (; var_r6_3 < temp_r7_2; var_r6_3 += 8) {
                                temp_r5_2 = temp_r31 + var_r6_3;
                                M2C_FIELD(var_r4_2, s16 *, 0) = (s16) lbl_80296FA0[M2C_FIELD(temp_r5_2, u8 *, 0)];
                                M2C_FIELD(var_r4_2, s16 *, 2) = (s16) lbl_80296FA0[M2C_FIELD(temp_r5_2, u8 *, 1)];
                                M2C_FIELD(var_r4_2, s16 *, 4) = (s16) lbl_80296FA0[M2C_FIELD(temp_r5_2, u8 *, 2)];
                                M2C_FIELD(var_r4_2, s16 *, 6) = (s16) lbl_80296FA0[M2C_FIELD(temp_r5_2, u8 *, 3)];
                                M2C_FIELD(var_r4_2, s16 *, 8) = (s16) lbl_80296FA0[M2C_FIELD(temp_r5_2, u8 *, 4)];
                                M2C_FIELD(var_r4_2, s16 *, 0xA) = (s16) lbl_80296FA0[M2C_FIELD(temp_r5_2, u8 *, 5)];
                                M2C_FIELD(var_r4_2, s16 *, 0xC) = (s16) lbl_80296FA0[M2C_FIELD(temp_r5_2, u8 *, 6)];
                                M2C_FIELD(var_r4_2, s16 *, 0xE) = (s16) lbl_80296FA0[M2C_FIELD(temp_r5_2, u8 *, 7)];
                                var_r4_2 += 0x10;
                        }
                    }
                    var_r4_3 = temp_r31 + var_r6_3;
                    var_r7_2 = (short *)(temp_r0_2 + (var_r6_3 * 2));
                    for (; var_r6_3 < var_r9; var_r6_3++) {
                        *var_r7_2 = lbl_80296FA0[*var_r4_3];
                        var_r4_3 += 1;
                        var_r7_2 += 1;
                    }
                }
            }
            M2C_FIELD(temp_r30, s32 *, 0x90) = var_r9;
            var_r3 = var_r9 * (s8) M2C_FIELD(temp_r30, u8 *, 0xE);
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
