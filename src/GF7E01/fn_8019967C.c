#include "types.h"
extern u32 saved_reg_lr;

u32 fn_8019967C(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6, u32 arg7) {
    s16 *var_r5_2;
    s16 *var_r6;
    s16 *var_r6_2;
    s32 temp_r0;
    s32 temp_r10;
    s32 temp_r3;
    s32 temp_r4;
    s32 temp_r5;
    s32 temp_r6_2;
    s32 temp_r9_2;
    s32 var_r4_3;
    s32 var_r7;
    s32 var_r8;
    u32 temp_r30;
    u32 var_r3;
    u8 *var_r5_3;
    u8 temp_r3_2;
    u8 temp_r3_3;
    u8 temp_r9;
    u8 *temp_r0_2;
    u8 *temp_r31;
    u8 *temp_r6;
    void *__restrict temp_r6_3;
    u8 *var_r3_2;
    u8 *var_r3_3;
    u8 *var_r4;
    u8 *var_r4_2;
    u8 *var_r5;

    var_r3 = arg0;
    temp_r30 = var_r3;
    temp_r31 = M2C_FIELD(var_r3, void **, 0x48);
    if ((s32) M2C_FIELD(var_r3, s32 *, 4) == 1) {
        var_r3 = fn_801A4ADC(M2C_FIELD(temp_r30, void **, 8));
        if ((s32) var_r3 == 0) {
            M2C_FIELD(temp_r30, M2C_UNK (**)(s32, s32, s32, s32), 0x78)(M2C_FIELD(temp_r30, s32 *, 0x7C), temp_r30 + 0x68, temp_r30 + 0x6C, temp_r30 + 0x70);
            temp_r4 = M2C_FIELD(temp_r30, s32 *, 0x68);
            temp_r3 = M2C_FIELD(temp_r30, s32 *, 0x6C);
            var_r8 = M2C_FIELD(temp_r30, s32 *, 0x60) - temp_r4;
            if (var_r8 > temp_r3) {
                var_r8 = temp_r3;
            }
            temp_r0 = M2C_FIELD(temp_r30, s32 *, 0x4C);
            if (var_r8 > temp_r0) {
                var_r8 = temp_r0;
            }
            temp_r5 = M2C_FIELD(temp_r30, s32 *, 0x5C);
            temp_r0_2 = (unsigned char *)(temp_r5 + (temp_r4 * 2));
            if ((s8) M2C_FIELD(temp_r30, u8 *, 0xE) == 2) {
                var_r7 = 0;
                temp_r6 = (unsigned char *)(temp_r5 + ((M2C_FIELD(temp_r30, s32 *, 0x64) + temp_r4) * 2));
                if (var_r8 > 0) {
                    temp_r10 = var_r8 - 8;
                    if (var_r8 > 8) {
                        var_r3_2 = temp_r31;
                        var_r4 = temp_r0_2;
                        var_r5 = temp_r6;
                        for (; var_r7 < temp_r10; var_r7 += 8) {
                            M2C_FIELD(var_r4, s16 *, 0) = (s16) (((M2C_FIELD(var_r3_2, u8 *, 0) - 0x80) << 8) & 0xFF00);
                            M2C_FIELD(var_r5, s16 *, 0) = (s16) (((M2C_FIELD(var_r3_2, u8 *, 1) - 0x80) << 8) & 0xFF00);
                            M2C_FIELD(var_r4, s16 *, 2) = (s16) (((M2C_FIELD(var_r3_2, u8 *, 2) - 0x80) << 8) & 0xFF00);
                            M2C_FIELD(var_r5, s16 *, 2) = (s16) (((M2C_FIELD(var_r3_2, u8 *, 3) - 0x80) << 8) & 0xFF00);
                            M2C_FIELD(var_r4, s16 *, 4) = (s16) (((M2C_FIELD(var_r3_2, u8 *, 4) - 0x80) << 8) & 0xFF00);
                            M2C_FIELD(var_r5, s16 *, 4) = (s16) (((M2C_FIELD(var_r3_2, u8 *, 5) - 0x80) << 8) & 0xFF00);
                            M2C_FIELD(var_r4, s16 *, 6) = (s16) (((M2C_FIELD(var_r3_2, u8 *, 6) - 0x80) << 8) & 0xFF00);
                            M2C_FIELD(var_r5, s16 *, 6) = (s16) (((M2C_FIELD(var_r3_2, u8 *, 7) - 0x80) << 8) & 0xFF00);
                            M2C_FIELD(var_r4, s16 *, 8) = (s16) (((M2C_FIELD(var_r3_2, u8 *, 8) - 0x80) << 8) & 0xFF00);
                            M2C_FIELD(var_r5, s16 *, 8) = (s16) (((M2C_FIELD(var_r3_2, u8 *, 9) - 0x80) << 8) & 0xFF00);
                            M2C_FIELD(var_r4, s16 *, 0xA) = (s16) (((M2C_FIELD(var_r3_2, u8 *, 0xA) - 0x80) << 8) & 0xFF00);
                            M2C_FIELD(var_r5, s16 *, 0xA) = (s16) (((M2C_FIELD(var_r3_2, u8 *, 0xB) - 0x80) << 8) & 0xFF00);
                            M2C_FIELD(var_r4, s16 *, 0xC) = (s16) (((M2C_FIELD(var_r3_2, u8 *, 0xC) - 0x80) << 8) & 0xFF00);
                            M2C_FIELD(var_r5, s16 *, 0xC) = (s16) (((M2C_FIELD(var_r3_2, u8 *, 0xD) - 0x80) << 8) & 0xFF00);
                            M2C_FIELD(var_r4, s16 *, 0xE) = (s16) (((M2C_FIELD(var_r3_2, u8 *, 0xE) - 0x80) << 8) & 0xFF00);
                            var_r4 += 0x10;
                            temp_r9 = M2C_FIELD(var_r3_2, u8 *, 0xF);
                            var_r3_2 += 0x10;
                            M2C_FIELD(var_r5, s16 *, 0xE) = (s16) (((temp_r9 - 0x80) << 8) & 0xFF00);
                            var_r5 += 0x10;
                        }
                    }
                    temp_r9_2 = var_r7 * 2;
                    var_r4_2 = temp_r31 + temp_r9_2;
                    var_r5_2 = (short *)(temp_r0_2 + temp_r9_2);
                    var_r6 = (short *)(temp_r6 + temp_r9_2);
                    for (; var_r7 < var_r8; var_r7++) {
                        *var_r5_2 = ((M2C_FIELD(var_r4_2, u8 *, 0) - 0x80) << 8) & 0xFF00;
                        var_r5_2 += 1;
                        temp_r3_2 = M2C_FIELD(var_r4_2, u8 *, 1);
                        var_r4_2 += 2;
                        *var_r6 = ((temp_r3_2 - 0x80) << 8) & 0xFF00;
                        var_r6 += 1;
                    }
                }
            } else {
                var_r4_3 = 0;
                if (var_r8 > 0) {
                    temp_r6_2 = var_r8 - 8;
                    if (var_r8 > 8) {
                        var_r3_3 = temp_r0_2;
                        for (; var_r4_3 < temp_r6_2; var_r4_3 += 8) {
                            temp_r6_3 = temp_r31 + var_r4_3;
                            M2C_FIELD(var_r3_3, s16 *, 0) = (s16) (((M2C_FIELD(temp_r6_3, u8 *, 0) - 0x80) << 8) & 0xFF00);
                            M2C_FIELD(var_r3_3, s16 *, 2) = (s16) (((M2C_FIELD(temp_r6_3, u8 *, 1) - 0x80) << 8) & 0xFF00);
                            M2C_FIELD(var_r3_3, s16 *, 4) = (s16) (((M2C_FIELD(temp_r6_3, u8 *, 2) - 0x80) << 8) & 0xFF00);
                            M2C_FIELD(var_r3_3, s16 *, 6) = (s16) (((M2C_FIELD(temp_r6_3, u8 *, 3) - 0x80) << 8) & 0xFF00);
                            M2C_FIELD(var_r3_3, s16 *, 8) = (s16) (((M2C_FIELD(temp_r6_3, u8 *, 4) - 0x80) << 8) & 0xFF00);
                            M2C_FIELD(var_r3_3, s16 *, 0xA) = (s16) (((M2C_FIELD(temp_r6_3, u8 *, 5) - 0x80) << 8) & 0xFF00);
                            M2C_FIELD(var_r3_3, s16 *, 0xC) = (s16) (((M2C_FIELD(temp_r6_3, u8 *, 6) - 0x80) << 8) & 0xFF00);
                            M2C_FIELD(var_r3_3, s16 *, 0xE) = (s16) (((M2C_FIELD(temp_r6_3, u8 *, 7) - 0x80) << 8) & 0xFF00);
                            var_r3_3 += 0x10;
                        }
                    }
                    var_r6_2 = (short *)(temp_r0_2 + (var_r4_3 * 2));
                    var_r5_3 = temp_r31 + var_r4_3;
                    for (; var_r4_3 < var_r8; var_r4_3++) {
                        temp_r3_3 = *var_r5_3;
                        var_r5_3 += 1;
                        *var_r6_2 = ((temp_r3_3 - 0x80) << 8) & 0xFF00;
                        var_r6_2 += 1;
                    }
                }
            }
            M2C_FIELD(temp_r30, s32 *, 0x90) = var_r8;
            var_r3 = var_r8 * (s8) M2C_FIELD(temp_r30, u8 *, 0xE);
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
