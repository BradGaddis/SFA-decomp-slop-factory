#include "types.h"
extern u32 sp;
extern u32 sp35;

u32 fn_801BD318(u32 arg0, u32 arg1, u32 arg2) {
    s32 temp_r0;
    s32 temp_r10;
    s32 temp_r10_3;
    s32 temp_r10_4;
    s32 temp_r11;
    s32 temp_r11_2;
    s32 temp_r11_3;
    s32 temp_r11_4;
    s32 temp_r12_2;
    s32 temp_r12_4;
    s32 temp_r12_6;
    s32 temp_r20;
    s32 temp_r20_3;
    s32 temp_r21;
    s32 temp_r21_2;
    s32 temp_r21_3;
    s32 temp_r21_4;
    s32 temp_r22;
    s32 temp_r22_2;
    s32 temp_r22_3;
    s32 temp_r22_4;
    s32 temp_r23_2;
    s32 temp_r24;
    s32 temp_r24_2;
    s32 temp_r24_3;
    s32 temp_r27;
    s32 temp_r27_2;
    s32 temp_r27_3;
    s32 temp_r27_4;
    s32 temp_r27_5;
    s32 temp_r27_6;
    s32 temp_r28;
    s32 temp_r29_2;
    s32 temp_r31;
    s32 temp_r31_2;
    s32 temp_r31_4;
    s32 temp_r5;
    s32 temp_r7;
    s32 temp_r7_2;
    s32 temp_r7_3;
    s32 temp_r7_4;
    s32 temp_r8;
    s32 temp_r8_2;
    s32 temp_r8_3;
    s32 temp_r8_4;
    s32 temp_r8_5;
    s32 temp_r8_6;
    s32 temp_r8_7;
    s32 temp_r9;
    s32 temp_r9_2;
    s32 temp_r9_3;
    s32 temp_r9_4;
    s32 var_ctr;
    s32 var_ctr_2;
    s32 var_ctr_3;
    s32 var_ctr_4;
    s32 var_r4;
    s32 var_r7;
    s32 var_r7_2;
    s32 var_r9;
    s32 var_r9_2;
    u32 temp_r10_2;
    u32 temp_r12;
    u32 temp_r12_3;
    u32 temp_r12_5;
    u32 temp_r20_2;
    u32 temp_r23;
    u32 temp_r23_3;
    u32 temp_r29;
    u32 temp_r29_3;
    u32 temp_r29_4;
    u32 temp_r30;
    u32 temp_r30_2;
    u32 temp_r30_3;
    u32 temp_r30_4;
    u32 temp_r31_3;
    u8 *var_r3;
    u8 *var_r4_2;
    u8 *var_r4_3;
    u8 *var_r4_4;

    var_r4 = M2C_FIELD(arg0, s32 *, 0x24);
    temp_r0 = M2C_FIELD(arg0, s32 *, 0x20);
    temp_r5 = var_r4 & 3;
    var_r3 = M2C_FIELD(arg0, void **, 0x18);
    if (temp_r5 != 2) {
        if (temp_r5 < 2) {
            if (temp_r5 != 0) {
                if (temp_r5 < 0) {
                    return (u32) var_r3;
                }
                var_r7 = 0;
                var_ctr = 0x10;
                var_r4_2 = (unsigned char *)(var_r4 - 1);
                do {
                    M2C_PREFETCH(var_r4_2 + temp_r0);
                    temp_r23 = M2C_FIELD(var_r4_2, u32 *, 4);
                    temp_r29 = M2C_FIELD(var_r4_2, u32 *, 8);
                    temp_r22 = M2C_FIELD(var_r4_2, s32 *, 0);
                    temp_r30 = M2C_FIELD(var_r4_2, u32 *, 0xC);
                    temp_r12 = M2C_FIELD(var_r4_2, u32 *, 0x10);
                    temp_r21 = ((temp_r23 >> 0x18U) & ~0xFFFFFF00) | (temp_r22 << 8);
                    temp_r20 = ((temp_r23 >> 0x10U) & ~0xFFFF0000) | (temp_r22 << 0x10);
                    temp_r24 = temp_r21 ^ temp_r20;
                    temp_r10 = ((temp_r29 >> 0x18U) & ~0xFFFFFF00) | (temp_r23 << 8);
                    temp_r31 = ((temp_r29 >> 0x10U) & ~0xFFFF0000) | (temp_r23 << 0x10);
                    temp_r27 = temp_r10 ^ temp_r31;
                    M2C_FIELD(var_r3, s32 *, 0) = (s32) ((temp_r21 & temp_r20) + (((u32) (temp_r24 & 0xFEFEFEFE) >> 1U) + (temp_r24 & 0x01010101)));
                    temp_r8 = ((temp_r30 >> 0x18U) & ~0xFFFFFF00) | (temp_r29 << 8);
                    temp_r11 = ((temp_r30 >> 0x10U) & ~0xFFFF0000) | (temp_r29 << 0x10);
                    temp_r27_2 = temp_r8 ^ temp_r11;
                    temp_r9 = ((temp_r12 >> 0x18U) & ~0xFFFFFF00) | (temp_r30 << 8);
                    temp_r12_2 = ((temp_r12 >> 0x10U) & ~0xFFFF0000) | (temp_r30 << 0x10);
                    temp_r27_3 = temp_r9 ^ temp_r12_2;
                    M2C_FIELD(var_r3, s32 *, 4) = (s32) ((temp_r10 & temp_r31) + (((u32) (temp_r27 & 0xFEFEFEFE) >> 1U) + (temp_r27 & 0x01010101)));
                    M2C_FIELD(var_r3, s32 *, 0x40) = (s32) ((temp_r8 & temp_r11) + (((u32) (temp_r27_2 & 0xFEFEFEFE) >> 1U) + (temp_r27_2 & 0x01010101)));
                    temp_r9_2 = temp_r9 & temp_r12_2;
                    temp_r8_2 = ((u32) (temp_r27_3 & 0xFEFEFEFE) >> 1U) + (temp_r27_3 & 0x01010101);
                    var_r4_2 += temp_r0;
                    M2C_FIELD(var_r3, s32 *, 0x44) = (s32) (temp_r9_2 + temp_r8_2);
                    var_r3 += 8;
                    if (var_r7 == 7) {
                        var_r3 += 0x40;
                    }
                    var_r7 += 1;
                    var_ctr -= 1;
                } while (var_ctr != 0);
                return (u32) var_r3;
            }
            var_r9 = 0;
            var_ctr_2 = 0x10;
            do {
                M2C_PREFETCH(var_r4 + temp_r0);
                temp_r10_2 = M2C_FIELD(var_r4, u32 *, 4);
                temp_r12_3 = M2C_FIELD(var_r4, u32 *, 8);
                temp_r21_2 = M2C_FIELD(var_r4, s32 *, 0);
                temp_r30_2 = M2C_FIELD(var_r4, u32 *, 0xC);
                temp_r22_2 = ((temp_r10_2 >> 0x18U) & ~0xFFFFFF00) | (temp_r21_2 << 8);
                temp_r24_2 = temp_r21_2 ^ temp_r22_2;
                temp_r11_2 = ((temp_r12_3 >> 0x18U) & ~0xFFFFFF00) | (temp_r10_2 << 8);
                temp_r28 = temp_r10_2 ^ temp_r11_2;
                temp_r29_2 = ((temp_r30_2 >> 0x18U) & ~0xFFFFFF00) | (temp_r12_3 << 8);
                temp_r31_2 = temp_r12_3 ^ temp_r29_2;
                temp_r8_3 = (M2C_FIELD(var_r4, u8 *, 0x10) & ~0xFFFFFF00) | (temp_r30_2 << 8);
                temp_r7 = temp_r30_2 ^ temp_r8_3;
                M2C_FIELD(var_r3, s32 *, 0) = (s32) ((temp_r21_2 & temp_r22_2) + (((u32) (temp_r24_2 & 0xFEFEFEFE) >> 1U) + (temp_r24_2 & 0x01010101)));
                M2C_FIELD(var_r3, s32 *, 4) = (s32) ((temp_r10_2 & temp_r11_2) + (((u32) (temp_r28 & 0xFEFEFEFE) >> 1U) + (temp_r28 & 0x01010101)));
                M2C_FIELD(var_r3, s32 *, 0x40) = (s32) ((temp_r12_3 & temp_r29_2) + (((u32) (temp_r31_2 & 0xFEFEFEFE) >> 1U) + (temp_r31_2 & 0x01010101)));
                temp_r7_2 = (temp_r30_2 & temp_r8_3) + (((u32) (temp_r7 & 0xFEFEFEFE) >> 1U) + (temp_r7 & 0x01010101));
                var_r4 += temp_r0;
                M2C_FIELD(var_r3, s32 *, 0x44) = temp_r7_2;
                var_r3 += 8;
                if (var_r9 == 7) {
                    var_r3 += 0x40;
                }
                var_r9 += 1;
                var_ctr_2 -= 1;
            } while (var_ctr_2 != 0);
            return (u32) var_r3;
        }
        if (temp_r5 < 4) {
            var_r9_2 = 0;
            var_ctr_3 = 0x10;
            var_r4_3 = (unsigned char *)(var_r4 - 3);
            do {
                M2C_PREFETCH(var_r4_3 + temp_r0);
                temp_r20_2 = M2C_FIELD(var_r4_3, u32 *, 4);
                temp_r31_3 = M2C_FIELD(var_r4_3, u32 *, 8);
                temp_r30_3 = M2C_FIELD(var_r4_3, u32 *, 0xC);
                temp_r21_3 = ((temp_r20_2 >> 8U) & ~0xFF000000) | (M2C_FIELD(var_r4_3, s32 *, 0) << 0x18);
                temp_r29_3 = M2C_FIELD(var_r4_3, u32 *, 0x10);
                temp_r23_2 = temp_r21_3 ^ temp_r20_2;
                temp_r10_3 = ((temp_r31_3 >> 8U) & ~0xFF000000) | (temp_r20_2 << 0x18);
                temp_r22_3 = temp_r10_3 ^ temp_r31_3;
                temp_r11_3 = ((temp_r30_3 >> 8U) & ~0xFF000000) | (temp_r31_3 << 0x18);
                temp_r7_3 = temp_r11_3 ^ temp_r30_3;
                temp_r12_4 = ((temp_r29_3 >> 8U) & ~0xFF000000) | (temp_r30_3 << 0x18);
                M2C_FIELD(var_r3, s32 *, 0) = (s32) ((temp_r21_3 & temp_r20_2) + (((u32) (temp_r23_2 & 0xFEFEFEFE) >> 1U) + (temp_r23_2 & 0x01010101)));
                temp_r8_4 = temp_r12_4 ^ temp_r29_3;
                M2C_FIELD(var_r3, s32 *, 4) = (s32) ((temp_r10_3 & temp_r31_3) + (((u32) (temp_r22_3 & 0xFEFEFEFE) >> 1U) + (temp_r22_3 & 0x01010101)));
                M2C_FIELD(var_r3, s32 *, 0x40) = (s32) ((temp_r11_3 & temp_r30_3) + (((u32) (temp_r7_3 & 0xFEFEFEFE) >> 1U) + (temp_r7_3 & 0x01010101)));
                temp_r8_5 = temp_r12_4 & temp_r29_3;
                temp_r7_4 = ((u32) (temp_r8_4 & 0xFEFEFEFE) >> 1U) + (temp_r8_4 & 0x01010101);
                var_r4_3 += temp_r0;
                M2C_FIELD(var_r3, s32 *, 0x44) = (s32) (temp_r8_5 + temp_r7_4);
                var_r3 += 8;
                if (var_r9_2 == 7) {
                    var_r3 += 0x40;
                }
                var_r9_2 += 1;
                var_ctr_3 -= 1;
            } while (var_ctr_3 != 0);
        }
        return (u32) var_r3;
    }
    var_r7_2 = 0;
    var_ctr_4 = 0x10;
    var_r4_4 = (unsigned char *)(var_r4 - 2);
    do {
        M2C_PREFETCH(var_r4_4 + temp_r0);
        temp_r23_3 = M2C_FIELD(var_r4_4, u32 *, 4);
        temp_r30_4 = M2C_FIELD(var_r4_4, u32 *, 8);
        temp_r22_4 = M2C_FIELD(var_r4_4, s32 *, 0);
        temp_r29_4 = M2C_FIELD(var_r4_4, u32 *, 0xC);
        temp_r12_5 = M2C_FIELD(var_r4_4, u32 *, 0x10);
        temp_r21_4 = ((temp_r23_3 >> 0x10U) & ~0xFFFF0000) | (temp_r22_4 << 0x10);
        temp_r20_3 = ((temp_r23_3 >> 8U) & ~0xFF000000) | (temp_r22_4 << 0x18);
        temp_r24_3 = temp_r21_4 ^ temp_r20_3;
        temp_r10_4 = ((temp_r30_4 >> 0x10U) & ~0xFFFF0000) | (temp_r23_3 << 0x10);
        temp_r31_4 = ((temp_r30_4 >> 8U) & ~0xFF000000) | (temp_r23_3 << 0x18);
        temp_r27_4 = temp_r10_4 ^ temp_r31_4;
        M2C_FIELD(var_r3, s32 *, 0) = (s32) ((temp_r21_4 & temp_r20_3) + (((u32) (temp_r24_3 & 0xFEFEFEFE) >> 1U) + (temp_r24_3 & 0x01010101)));
        temp_r8_6 = ((temp_r29_4 >> 0x10U) & ~0xFFFF0000) | (temp_r30_4 << 0x10);
        temp_r11_4 = ((temp_r29_4 >> 8U) & ~0xFF000000) | (temp_r30_4 << 0x18);
        temp_r27_5 = temp_r8_6 ^ temp_r11_4;
        temp_r9_3 = ((temp_r12_5 >> 0x10U) & ~0xFFFF0000) | (temp_r29_4 << 0x10);
        temp_r12_6 = ((temp_r12_5 >> 8U) & ~0xFF000000) | (temp_r29_4 << 0x18);
        temp_r27_6 = temp_r9_3 ^ temp_r12_6;
        M2C_FIELD(var_r3, s32 *, 4) = (s32) ((temp_r10_4 & temp_r31_4) + (((u32) (temp_r27_4 & 0xFEFEFEFE) >> 1U) + (temp_r27_4 & 0x01010101)));
        M2C_FIELD(var_r3, s32 *, 0x40) = (s32) ((temp_r8_6 & temp_r11_4) + (((u32) (temp_r27_5 & 0xFEFEFEFE) >> 1U) + (temp_r27_5 & 0x01010101)));
        temp_r9_4 = temp_r9_3 & temp_r12_6;
        temp_r8_7 = ((u32) (temp_r27_6 & 0xFEFEFEFE) >> 1U) + (temp_r27_6 & 0x01010101);
        var_r4_4 += temp_r0;
        M2C_FIELD(var_r3, s32 *, 0x44) = (s32) (temp_r9_4 + temp_r8_7);
        var_r3 += 8;
        if (var_r7_2 == 7) {
            var_r3 += 0x40;
        }
        var_r7_2 += 1;
        var_ctr_4 -= 1;
    } while (var_ctr_4 != 0);
    return (u32) var_r3;
}
