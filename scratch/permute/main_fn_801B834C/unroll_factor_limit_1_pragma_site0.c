#pragma ppc_unroll_factor_limit 1
#include "types.h"


void fn_801B834C(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6, u32 arg7) {
    s32 temp_r0;
    s32 temp_r11_2;
    s32 temp_r11_4;
    s32 temp_r12;
    s32 temp_r12_2;
    s32 temp_r28;
    s32 temp_r28_2;
    s32 temp_r28_3;
    s32 temp_r28_4;
    s32 temp_r28_5;
    s32 temp_r29;
    u8 *var_r5_4;
    s32 temp_r29_3;
    s32 temp_r29_4;
    s32 temp_r29_5;
    s32 temp_r31;
    s32 temp_r31_2;
    s32 temp_r3;
    s32 temp_r3_2;
    s32 temp_r3_3;
    s32 temp_r3_4;
    s32 temp_r7;
    s32 temp_r7_2;
    s32 temp_r7_3;
    s32 temp_r7_5;
    s32 temp_r7_6;
    s32 temp_r7_7;
    s32 temp_r8;
    s32 temp_r8_2;
    s32 temp_r8_3;
    s32 temp_r8_4;
    s32 temp_r8_5;
    s32 temp_r8_6;
    s32 temp_r9;
    s32 temp_r9_2;
    s32 temp_r9_3;
    s32 temp_r9_4;
    s32 temp_r9_5;
    s32 var_ctr;
    s32 var_ctr_2;
    s32 var_ctr_3;
    s32 var_ctr_4;
    s32 var_r5;
    u32 temp_r11;
    u32 temp_r11_3;
    u32 temp_r30;
    u32 temp_r30_2;
    u32 temp_r30_3;
    u32 temp_r31_3;
    u32 temp_r3_5;
    u32 temp_r7_4;
    u8 *temp_r5;
    u8 *temp_r6;
    u8 *var_r4;
    u8 *var_r5_2;
    u8 *var_r5_3;
    s32 temp_r29_2;
    u8 *var_r6;
    u8 *var_r6_2;
    u8 *var_r6_3;
    u8 *var_r6_4;

    var_r5 = M2C_FIELD(arg0, s32 *, 0x24);
    var_r6 = M2C_FIELD(arg0, void **, 0x28);
    temp_r7 = var_r5 & 3;
    var_r4 = M2C_FIELD(arg0, void **, 0x18);
    temp_r0 = M2C_FIELD(arg0, s32 *, 0x20);
    switch (temp_r7) {                              /* irregular */
    case 0:
        var_ctr = 4;
        do {
            temp_r8 = M2C_FIELD(var_r5, s32 *, 0);
            temp_r9 = M2C_FIELD(var_r6, s32 *, 0);
            temp_r28 = M2C_FIELD(var_r5, s32 *, 4);
            temp_r5 = (unsigned char *) (var_r5 + temp_r0);
            temp_r29 = M2C_FIELD(var_r6, s32 *, 4);
            temp_r7_2 = temp_r8 ^ temp_r9;
            temp_r12 = temp_r28 ^ temp_r29;
            M2C_FIELD(var_r4, s32 *, 0) = (s32) ((temp_r8 & temp_r9) + (((u32) (temp_r7_2 & 0xFEFEFEFE) >> 1U) + (temp_r7_2 & ~0xFEFEFEFE)));
            temp_r6 = var_r6 + temp_r0;
            M2C_FIELD(var_r4, s32 *, 4) = (s32) ((temp_r28 & temp_r29) + (((u32) (temp_r12 & 0xFEFEFEFE) >> 1U) + (temp_r12 & 0x01010101)));
            temp_r8_2 = M2C_FIELD(temp_r5, s32 *, 0);
            temp_r9_2 = M2C_FIELD(temp_r6, s32 *, 0);
            temp_r28_2 = M2C_FIELD(temp_r5, s32 *, 4);
            var_r5 = (s32) (temp_r5 + temp_r0);
            temp_r29_2 = M2C_FIELD(temp_r6, s32 *, 4);
            temp_r7_3 = temp_r8_2 ^ temp_r9_2;
            temp_r12_2 = temp_r28_2 ^ temp_r29_2;
            M2C_FIELD(var_r4, s32 *, 8) = (s32) ((temp_r8_2 & temp_r9_2) + (((u32) (temp_r7_3 & 0xFEFEFEFE) >> 1U) + (temp_r7_3 & 0x01010101)));
            var_r6 = temp_r6 + temp_r0;
            M2C_FIELD(var_r4, s32 *, 0xC) = (s32) ((temp_r28_2 & temp_r29_2) + (((u32) (temp_r12_2 & 0xFEFEFEFE) >> 1U) + (temp_r12_2 & 0x01010101)));
            var_r4 += 0x10;
            var_ctr -= 1;
        } while (var_ctr != 0);
        return;
    case 1:
        var_ctr_2 = 8;
        var_r5_2 = (unsigned char *) (var_r5 - 1);
        var_r6_2 = var_r6 - 1;
        do {
            temp_r11 = M2C_FIELD(var_r5_2, u32 *, 4);
            temp_r30 = M2C_FIELD(var_r6_2, u32 *, 4);
            temp_r3 = ((temp_r11 >> 0x18U) & ~0xFFFFFF00) | (M2C_FIELD(var_r5_2, s32 *, 0) << 8);
            temp_r9_3 = ((temp_r30 >> 0x18U) & ~0xFFFFFF00) | (M2C_FIELD(var_r6_2, s32 *, 0) << 8);
            temp_r29_3 = (M2C_FIELD(var_r5_2, u8 *, 8) & ~0xFFFFFF00) | (temp_r11 << 8);
            temp_r8_3 = temp_r3 ^ temp_r9_3;
            temp_r28_3 = (M2C_FIELD(var_r6_2, u8 *, 8) & ~0xFFFFFF00) | (temp_r30 << 8);
            temp_r9_4 = temp_r3 & temp_r9_3;
            temp_r31 = temp_r29_3 ^ temp_r28_3;
            temp_r11_2 = temp_r8_3 & 0x01010101;
            temp_r7_4 = (u32) (temp_r8_3 & 0xFEFEFEFE) >> 1U;
            var_r5_2 += temp_r0;
            var_r6_2 += temp_r0;
            M2C_FIELD(var_r4, s32 *, 0) = (s32) (temp_r9_4 + (temp_r7_4 + temp_r11_2));
            M2C_FIELD(var_r4, s32 *, 4) = (s32) ((temp_r29_3 & temp_r28_3) + (((u32) (temp_r31 & 0xFEFEFEFE) >> 1U) + (temp_r31 & 0x01010101)));
            var_r4 += 8;
            var_ctr_2 -= 1;
        } while (var_ctr_2 != 0);
        return;
    case 2:
        var_ctr_3 = 8;
        var_r5_3 = (unsigned char *) (var_r5 - 2);
        var_r6_3 = var_r6 - 2;
        do {
            temp_r11_3 = M2C_FIELD(var_r5_3, u32 *, 4);
            temp_r30_2 = M2C_FIELD(var_r6_3, u32 *, 4);
            temp_r3_2 = ((temp_r11_3 >> 0x10U) & ~0xFFFF0000) | (M2C_FIELD(var_r5_3, s32 *, 0) << 0x10);
            temp_r29_4 = (M2C_FIELD(var_r5_3, u16 *, 8) & ~0xFFFF0000) | (temp_r11_3 << 0x10);
            temp_r9_5 = ((temp_r30_2 >> 0x10U) & ~0xFFFF0000) | (M2C_FIELD(var_r6_3, s32 *, 0) << 0x10);
            temp_r28_4 = (M2C_FIELD(var_r6_3, u16 *, 8) & ~0xFFFF0000) | (temp_r30_2 << 0x10);
            temp_r8_4 = temp_r3_2 ^ temp_r9_5;
            var_r5_3 += temp_r0;
            temp_r31_2 = temp_r29_4 ^ temp_r28_4;
            temp_r7_5 = temp_r29_4 & temp_r28_4;
            M2C_FIELD(var_r4, s32 *, 0) = (s32) ((temp_r3_2 & temp_r9_5) + (((u32) (temp_r8_4 & 0xFEFEFEFE) >> 1U) + (temp_r8_4 & 0x01010101)));
            temp_r3_3 = ((u32) (temp_r31_2 & 0xFEFEFEFE) >> 1U) + (temp_r31_2 & 0x01010101);
            var_r6_3 += temp_r0;
            M2C_FIELD(var_r4, s32 *, 4) = (s32) (temp_r7_5 + temp_r3_3);
            var_r4 += 8;
            var_ctr_3 -= 1;
        } while (var_ctr_3 != 0);
        return;
    case 3:
        var_ctr_4 = 8;
        var_r5_4 = (unsigned char *) (var_r5 - 3);
        var_r6_4 = var_r6 - 3;
        do {
            temp_r31_3 = M2C_FIELD(var_r5_4, u32 *, 4);
            temp_r30_3 = M2C_FIELD(var_r6_4, u32 *, 4);
            temp_r3_4 = ((temp_r31_3 >> 8U) & ~0xFF000000) | (M2C_FIELD(var_r5_4, s32 *, 0) << 0x18);
            temp_r8_5 = ((temp_r30_3 >> 8U) & ~0xFF000000) | (M2C_FIELD(var_r6_4, s32 *, 0) << 0x18);
            temp_r29_5 = (((u32) M2C_FIELD(var_r5_4, u32 *, 8) >> 8U) & ~0xFF000000) | (temp_r31_3 << 0x18);
            var_r5_4 += temp_r0;
            temp_r7_6 = temp_r3_4 ^ temp_r8_5;
            temp_r11_4 = temp_r3_4 & temp_r8_5;
            temp_r3_5 = temp_r7_6 & 0xFEFEFEFE;
            temp_r28_5 = (((u32) M2C_FIELD(var_r6_4, u32 *, 8) >> 8U) & ~0xFF000000) | (temp_r30_3 << 0x18);
            temp_r7_7 = temp_r7_6 & 0x01010101;
            var_r6_4 += temp_r0;
            temp_r8_6 = temp_r28_5 ^ temp_r29_5;
            M2C_FIELD(var_r4, s32 *, 0) = (s32) (temp_r11_4 + ((temp_r3_5 >> 1U) + temp_r7_7));
            M2C_FIELD(var_r4, s32 *, 4) = (s32) ((temp_r29_5 & temp_r28_5) + (((u32) (temp_r8_6 & 0xFEFEFEFE) >> 1U) + (temp_r8_6 & 0x01010101)));
            var_r4 += 8;
            var_ctr_4 -= 1;
        } while (var_ctr_4 != 0);
        return;
    }
}
