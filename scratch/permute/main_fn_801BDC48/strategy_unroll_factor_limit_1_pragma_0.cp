#pragma ppc_unroll_factor_limit 1
#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

extern "C" void fn_801BDC48(void *arg0) {
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r3_3;
    s32 temp_r5;
    s32 temp_r5_2;
    s32 temp_r5_3;
    s32 temp_r6;
    s32 temp_r6_2;
    s32 temp_r6_3;
    s32 var_ctr;
    s32 var_ctr_2;
    s32 var_ctr_3;
    s32 var_r6;
    s32 var_r6_2;
    s32 var_r6_3;
    s32 var_r8;
    s32 var_r8_2;
    s32 var_r8_3;
    u32 temp_r0;
    u32 temp_r10;
    u32 temp_r10_2;
    u32 temp_r10_3;
    u32 temp_r10_4;
    u32 temp_r10_5;
    u32 temp_r10_6;
    u32 temp_r11;
    u32 temp_r11_2;
    u32 temp_r11_3;
    u32 temp_r11_4;
    u8 *temp_r8;
    u32 temp_r11_6;
    u32 temp_r9;
    u32 temp_r9_2;
    u32 temp_r9_3;
    u32 temp_r9_4;
    u32 temp_r9_5;
    u32 temp_r9_6;
    void *temp_r3;
    void *temp_r3_2;
    u8 *temp_r4;
    u8 *temp_r4_10;
    u8 *temp_r4_11;
    u8 *temp_r4_12;
    u8 *temp_r4_13;
    u8 *temp_r4_14;
    void *temp_r4_15;
    u8 *temp_r4_16;
    u8 *temp_r4_17;
    u8 *temp_r4_18;
    u8 *temp_r4_19;
    u8 *temp_r4_20;
    u8 *temp_r4_21;
    u8 *temp_r4_22;
    u8 *temp_r4_23;
    u8 *temp_r4_24;
    u8 *temp_r4_25;
    u8 *temp_r4_26;
    u8 *temp_r4_27;
    u8 *temp_r4_28;
    u8 *temp_r4_29;
    u8 *temp_r4_2;
    void *temp_r4_30;
    u8 *temp_r4_3;
    u8 *temp_r4_4;
    u8 *temp_r4_5;
    u8 *temp_r4_6;
    u8 *temp_r4_7;
    u8 *temp_r4_8;
    u8 *temp_r4_9;
    u32 temp_r11_5;
    u8 *temp_r8_2;
    u8 *temp_r8_3;
    u8 *var_r7;
    u8 *var_r7_2;
    u8 *var_r7_3;
    u8 *var_r7_4;
    u8 *var_r7_5;
    u8 *var_r7_6;

    temp_r5 = M2C_FIELD(arg0, s32 *, 0x24);
    M2C_PREFETCH(temp_r5);
    temp_r0 = temp_r5 & 7;
    switch (temp_r0) {
    case 0:
        temp_r3 = M2C_FIELD(arg0, void **, 0x18);
        temp_r0_2 = M2C_FIELD(arg0, s32 *, 0x20) & 0xFFFFFFF8;
        temp_r4 = (unsigned char *) (temp_r5 + temp_r0_2);
        temp_r4_2 = temp_r4 + temp_r0_2;
        M2C_FIELD(temp_r3, f64 *, 0) = (f64) M2C_FIELD(temp_r5, f64 *, 0);
        M2C_FIELD(temp_r3, f64 *, 0x40) = (f64) M2C_FIELD(temp_r5, f64 *, 8);
        temp_r4_3 = temp_r4_2 + temp_r0_2;
        M2C_FIELD(temp_r3, f64 *, 8) = (f64) M2C_FIELD(temp_r4, f64 *, 0);
        M2C_FIELD(temp_r3, f64 *, 0x48) = (f64) M2C_FIELD(temp_r4, f64 *, 8);
        temp_r4_4 = temp_r4_3 + temp_r0_2;
        M2C_FIELD(temp_r3, f64 *, 0x10) = (f64) M2C_FIELD(temp_r4_2, f64 *, 0);
        M2C_FIELD(temp_r3, f64 *, 0x50) = (f64) M2C_FIELD(temp_r4_2, f64 *, 8);
        temp_r4_5 = temp_r4_4 + temp_r0_2;
        M2C_FIELD(temp_r3, f64 *, 0x18) = (f64) M2C_FIELD(temp_r4_3, f64 *, 0);
        M2C_FIELD(temp_r3, f64 *, 0x58) = (f64) M2C_FIELD(temp_r4_3, f64 *, 8);
        temp_r4_6 = temp_r4_5 + temp_r0_2;
        M2C_FIELD(temp_r3, f64 *, 0x20) = (f64) M2C_FIELD(temp_r4_4, f64 *, 0);
        M2C_FIELD(temp_r3, f64 *, 0x60) = (f64) M2C_FIELD(temp_r4_4, f64 *, 8);
        temp_r4_7 = temp_r4_6 + temp_r0_2;
        M2C_FIELD(temp_r3, f64 *, 0x28) = (f64) M2C_FIELD(temp_r4_5, f64 *, 0);
        M2C_FIELD(temp_r3, f64 *, 0x68) = (f64) M2C_FIELD(temp_r4_5, f64 *, 8);
        temp_r4_8 = temp_r4_7 + temp_r0_2;
        M2C_FIELD(temp_r3, f64 *, 0x30) = (f64) M2C_FIELD(temp_r4_6, f64 *, 0);
        M2C_FIELD(temp_r3, f64 *, 0x70) = (f64) M2C_FIELD(temp_r4_6, f64 *, 8);
        temp_r4_9 = temp_r4_8 + temp_r0_2;
        M2C_FIELD(temp_r3, f64 *, 0x38) = (f64) M2C_FIELD(temp_r4_7, f64 *, 0);
        M2C_FIELD(temp_r3, f64 *, 0x78) = (f64) M2C_FIELD(temp_r4_7, f64 *, 8);
        temp_r4_10 = temp_r4_9 + temp_r0_2;
        M2C_FIELD(temp_r3, f64 *, 0x80) = (f64) M2C_FIELD(temp_r4_8, f64 *, 0);
        M2C_FIELD(temp_r3, f64 *, 0xC0) = (f64) M2C_FIELD(temp_r4_8, f64 *, 8);
        temp_r4_11 = temp_r4_10 + temp_r0_2;
        M2C_FIELD(temp_r3, f64 *, 0x88) = (f64) M2C_FIELD(temp_r4_9, f64 *, 0);
        M2C_FIELD(temp_r3, f64 *, 0xC8) = (f64) M2C_FIELD(temp_r4_9, f64 *, 8);
        temp_r4_12 = temp_r4_11 + temp_r0_2;
        M2C_FIELD(temp_r3, f64 *, 0x90) = (f64) M2C_FIELD(temp_r4_10, f64 *, 0);
        M2C_FIELD(temp_r3, f64 *, 0xD0) = (f64) M2C_FIELD(temp_r4_10, f64 *, 8);
        temp_r4_13 = temp_r4_12 + temp_r0_2;
        M2C_FIELD(temp_r3, f64 *, 0x98) = (f64) M2C_FIELD(temp_r4_11, f64 *, 0);
        M2C_FIELD(temp_r3, f64 *, 0xD8) = (f64) M2C_FIELD(temp_r4_11, f64 *, 8);
        temp_r4_14 = temp_r0_2 + temp_r4_13;
        M2C_FIELD(temp_r3, f64 *, 0xA0) = (f64) M2C_FIELD(temp_r4_12, f64 *, 0);
        M2C_FIELD(temp_r3, f64 *, 0xE0) = (f64) M2C_FIELD(temp_r4_12, f64 *, 8);
        temp_r4_15 = temp_r4_14 + temp_r0_2;
        M2C_FIELD(temp_r3, f64 *, 0xA8) = (f64) M2C_FIELD(temp_r4_13, f64 *, 0);
        M2C_FIELD(temp_r3, f64 *, 0xE8) = (f64) M2C_FIELD(temp_r4_13, f64 *, 8);
        M2C_FIELD(temp_r3, f64 *, 0xB0) = (f64) M2C_FIELD(temp_r4_14, f64 *, 0);
        M2C_FIELD(temp_r3, f64 *, 0xF0) = (f64) M2C_FIELD(temp_r4_14, f64 *, 8);
        M2C_FIELD(temp_r3, f64 *, 0xB8) = (f64) M2C_FIELD(temp_r4_15, f64 *, 0);
        M2C_FIELD(temp_r3, f64 *, 0xF8) = (f64) M2C_FIELD(temp_r4_15, f64 *, 8);
        return;
    case 4:
        temp_r3_2 = M2C_FIELD(arg0, void **, 0x18);
        temp_r0_3 = M2C_FIELD(arg0, s32 *, 0x20) & 0xFFFFFFFC;
        temp_r4_16 = (unsigned char *) (temp_r5 + temp_r0_3);
        M2C_FIELD(temp_r3_2, f64 *, 0) = M2C_BITWISE(s32, M2C_FIELD(temp_r5, f64 *, 0));
        M2C_FIELD(temp_r3_2, s32 *, 4) = (s32) M2C_FIELD(temp_r5, s32 *, 4);
        M2C_FIELD(temp_r3_2, f64 *, 0x40) = M2C_BITWISE(s32, M2C_FIELD(temp_r5, f64 *, 8));
        M2C_FIELD(temp_r3_2, s32 *, 0x44) = (s32) M2C_FIELD(temp_r5, s32 *, 0xC);
        temp_r4_17 = temp_r4_16 + temp_r0_3;
        M2C_FIELD(temp_r3_2, f64 *, 8) = (s32) M2C_FIELD(temp_r4_16, s32 *, 0);
        M2C_FIELD(temp_r3_2, s32 *, 0xC) = (s32) M2C_FIELD(temp_r4_16, s32 *, 4);
        M2C_FIELD(temp_r3_2, f64 *, 0x48) = (s32) M2C_FIELD(temp_r4_16, s32 *, 8);
        M2C_FIELD(temp_r3_2, s32 *, 0x4C) = (s32) M2C_FIELD(temp_r4_16, s32 *, 0xC);
        temp_r4_18 = temp_r4_17 + temp_r0_3;
        M2C_FIELD(temp_r3_2, f64 *, 0x10) = (s32) M2C_FIELD(temp_r4_17, s32 *, 0);
        M2C_FIELD(temp_r3_2, s32 *, 0x14) = (s32) M2C_FIELD(temp_r4_17, s32 *, 4);
        M2C_FIELD(temp_r3_2, f64 *, 0x50) = (s32) M2C_FIELD(temp_r4_17, s32 *, 8);
        M2C_FIELD(temp_r3_2, s32 *, 0x54) = (s32) M2C_FIELD(temp_r4_17, s32 *, 0xC);
        temp_r4_19 = temp_r4_18 + temp_r0_3;
        M2C_FIELD(temp_r3_2, f64 *, 0x18) = (s32) M2C_FIELD(temp_r4_18, s32 *, 0);
        M2C_FIELD(temp_r3_2, s32 *, 0x1C) = (s32) M2C_FIELD(temp_r4_18, s32 *, 4);
        M2C_FIELD(temp_r3_2, f64 *, 0x58) = (s32) M2C_FIELD(temp_r4_18, s32 *, 8);
        M2C_FIELD(temp_r3_2, s32 *, 0x5C) = (s32) M2C_FIELD(temp_r4_18, s32 *, 0xC);
        temp_r4_20 = temp_r4_19 + temp_r0_3;
        M2C_FIELD(temp_r3_2, f64 *, 0x20) = (s32) M2C_FIELD(temp_r4_19, s32 *, 0);
        M2C_FIELD(temp_r3_2, s32 *, 0x24) = (s32) M2C_FIELD(temp_r4_19, s32 *, 4);
        M2C_FIELD(temp_r3_2, f64 *, 0x60) = (s32) M2C_FIELD(temp_r4_19, s32 *, 8);
        M2C_FIELD(temp_r3_2, s32 *, 0x64) = (s32) M2C_FIELD(temp_r4_19, s32 *, 0xC);
        temp_r4_21 = temp_r4_20 + temp_r0_3;
        M2C_FIELD(temp_r3_2, f64 *, 0x28) = (s32) M2C_FIELD(temp_r4_20, s32 *, 0);
        M2C_FIELD(temp_r3_2, s32 *, 0x2C) = (s32) M2C_FIELD(temp_r4_20, s32 *, 4);
        M2C_FIELD(temp_r3_2, f64 *, 0x68) = (s32) M2C_FIELD(temp_r4_20, s32 *, 8);
        M2C_FIELD(temp_r3_2, s32 *, 0x6C) = (s32) M2C_FIELD(temp_r4_20, s32 *, 0xC);
        temp_r4_22 = temp_r4_21 + temp_r0_3;
        M2C_FIELD(temp_r3_2, f64 *, 0x30) = (s32) M2C_FIELD(temp_r4_21, s32 *, 0);
        M2C_FIELD(temp_r3_2, s32 *, 0x34) = (s32) M2C_FIELD(temp_r4_21, s32 *, 4);
        M2C_FIELD(temp_r3_2, f64 *, 0x70) = (s32) M2C_FIELD(temp_r4_21, s32 *, 8);
        M2C_FIELD(temp_r3_2, s32 *, 0x74) = (s32) M2C_FIELD(temp_r4_21, s32 *, 0xC);
        temp_r4_23 = temp_r4_22 + temp_r0_3;
        M2C_FIELD(temp_r3_2, f64 *, 0x38) = (s32) M2C_FIELD(temp_r4_22, s32 *, 0);
        M2C_FIELD(temp_r3_2, s32 *, 0x3C) = (s32) M2C_FIELD(temp_r4_22, s32 *, 4);
        M2C_FIELD(temp_r3_2, f64 *, 0x78) = (s32) M2C_FIELD(temp_r4_22, s32 *, 8);
        M2C_FIELD(temp_r3_2, s32 *, 0x7C) = (s32) M2C_FIELD(temp_r4_22, s32 *, 0xC);
        temp_r4_24 = temp_r4_23 + temp_r0_3;
        M2C_FIELD(temp_r3_2, f64 *, 0x80) = (s32) M2C_FIELD(temp_r4_23, s32 *, 0);
        M2C_FIELD(temp_r3_2, s32 *, 0x84) = (s32) M2C_FIELD(temp_r4_23, s32 *, 4);
        M2C_FIELD(temp_r3_2, f64 *, 0xC0) = (s32) M2C_FIELD(temp_r4_23, s32 *, 8);
        M2C_FIELD(temp_r3_2, s32 *, 0xC4) = (s32) M2C_FIELD(temp_r4_23, s32 *, 0xC);
        temp_r4_25 = temp_r4_24 + temp_r0_3;
        M2C_FIELD(temp_r3_2, f64 *, 0x88) = (s32) M2C_FIELD(temp_r4_24, s32 *, 0);
        M2C_FIELD(temp_r3_2, s32 *, 0x8C) = (s32) M2C_FIELD(temp_r4_24, s32 *, 4);
        M2C_FIELD(temp_r3_2, f64 *, 0xC8) = (s32) M2C_FIELD(temp_r4_24, s32 *, 8);
        M2C_FIELD(temp_r3_2, s32 *, 0xCC) = (s32) M2C_FIELD(temp_r4_24, s32 *, 0xC);
        temp_r4_26 = temp_r4_25 + temp_r0_3;
        M2C_FIELD(temp_r3_2, f64 *, 0x90) = (s32) M2C_FIELD(temp_r4_25, s32 *, 0);
        M2C_FIELD(temp_r3_2, s32 *, 0x94) = (s32) M2C_FIELD(temp_r4_25, s32 *, 4);
        M2C_FIELD(temp_r3_2, f64 *, 0xD0) = (s32) M2C_FIELD(temp_r4_25, s32 *, 8);
        M2C_FIELD(temp_r3_2, s32 *, 0xD4) = (s32) M2C_FIELD(temp_r4_25, s32 *, 0xC);
        temp_r4_27 = temp_r4_26 + temp_r0_3;
        M2C_FIELD(temp_r3_2, f64 *, 0x98) = (s32) M2C_FIELD(temp_r4_26, s32 *, 0);
        M2C_FIELD(temp_r3_2, s32 *, 0x9C) = (s32) M2C_FIELD(temp_r4_26, s32 *, 4);
        M2C_FIELD(temp_r3_2, f64 *, 0xD8) = (s32) M2C_FIELD(temp_r4_26, s32 *, 8);
        M2C_FIELD(temp_r3_2, s32 *, 0xDC) = (s32) M2C_FIELD(temp_r4_26, s32 *, 0xC);
        temp_r4_28 = temp_r4_27 + temp_r0_3;
        M2C_FIELD(temp_r3_2, f64 *, 0xA0) = (s32) M2C_FIELD(temp_r4_27, s32 *, 0);
        M2C_FIELD(temp_r3_2, s32 *, 0xA4) = (s32) M2C_FIELD(temp_r4_27, s32 *, 4);
        M2C_FIELD(temp_r3_2, f64 *, 0xE0) = (s32) M2C_FIELD(temp_r4_27, s32 *, 8);
        M2C_FIELD(temp_r3_2, s32 *, 0xE4) = (s32) M2C_FIELD(temp_r4_27, s32 *, 0xC);
        temp_r4_29 = temp_r4_28 + temp_r0_3;
        M2C_FIELD(temp_r3_2, f64 *, 0xA8) = (s32) M2C_FIELD(temp_r4_28, s32 *, 0);
        M2C_FIELD(temp_r3_2, s32 *, 0xAC) = (s32) M2C_FIELD(temp_r4_28, s32 *, 4);
        M2C_FIELD(temp_r3_2, f64 *, 0xE8) = (s32) M2C_FIELD(temp_r4_28, s32 *, 8);
        M2C_FIELD(temp_r3_2, s32 *, 0xEC) = (s32) M2C_FIELD(temp_r4_28, s32 *, 0xC);
        temp_r4_30 = temp_r4_29 + temp_r0_3;
        M2C_FIELD(temp_r3_2, f64 *, 0xB0) = (s32) M2C_FIELD(temp_r4_29, s32 *, 0);
        M2C_FIELD(temp_r3_2, s32 *, 0xB4) = (s32) M2C_FIELD(temp_r4_29, s32 *, 4);
        M2C_FIELD(temp_r3_2, f64 *, 0xF0) = (s32) M2C_FIELD(temp_r4_29, s32 *, 8);
        M2C_FIELD(temp_r3_2, s32 *, 0xF4) = (s32) M2C_FIELD(temp_r4_29, s32 *, 0xC);
        M2C_FIELD(temp_r3_2, f64 *, 0xB8) = (s32) M2C_FIELD(temp_r4_30, s32 *, 0);
        M2C_FIELD(temp_r3_2, s32 *, 0xBC) = (s32) M2C_FIELD(temp_r4_30, s32 *, 4);
        M2C_FIELD(temp_r3_2, f64 *, 0xF8) = (s32) M2C_FIELD(temp_r4_30, s32 *, 8);
        M2C_FIELD(temp_r3_2, s32 *, 0xFC) = (s32) M2C_FIELD(temp_r4_30, s32 *, 0xC);
        return;
    case 2:
    case 6:
        var_r8 = temp_r5;
        var_r7 = (unsigned char *) (M2C_FIELD(arg0, void **, 0x18));
        temp_r3_3 = M2C_FIELD(arg0, s32 *, 0x20) & 0xFFFFFFFE;
        var_r6 = 0;
        var_ctr = 8;
        do {
            temp_r9 = M2C_FIELD(var_r8, u32 *, 2);
            temp_r11 = M2C_FIELD(var_r8, u32 *, 0xA);
            temp_r10 = M2C_FIELD(var_r8, u32 *, 6);
            M2C_FIELD(var_r7, s32 *, 0) = (s32) (((temp_r9 >> 0x10U) & ~0xFFFF0000) | (M2C_FIELD(var_r8, u16 *, 0) << 0x10));
            temp_r8 = (unsigned char *) (var_r8 + temp_r3_3);
            M2C_FIELD(var_r7, s32 *, 4) = (s32) (((temp_r10 >> 0x10U) & ~0xFFFF0000) | (temp_r9 << 0x10));
            M2C_FIELD(var_r7, s32 *, 0x40) = (s32) (((temp_r11 >> 0x10U) & ~0xFFFF0000) | (temp_r10 << 0x10));
            M2C_FIELD(var_r7, s32 *, 0x44) = (s32) ((M2C_FIELD(var_r8, u16 *, 0xE) & ~0xFFFF0000) | (temp_r11 << 0x10));
            var_r7_2 = var_r7 + 8;
            if (var_r6 == 7) {
                var_r7_2 += 0x40;
            }
            temp_r9_2 = M2C_FIELD(temp_r8, u32 *, 2);
            temp_r6 = var_r6 + 1;
            temp_r11_2 = M2C_FIELD(temp_r8, u32 *, 0xA);
            temp_r10_2 = M2C_FIELD(temp_r8, u32 *, 6);
            M2C_FIELD(var_r7_2, s32 *, 0) = (s32) (((temp_r9_2 >> 0x10U) & ~0xFFFF0000) | (M2C_FIELD(temp_r8, u16 *, 0) << 0x10));
            var_r8 = (s32) (temp_r8 + temp_r3_3);
            M2C_FIELD(var_r7_2, s32 *, 4) = (s32) (((temp_r10_2 >> 0x10U) & ~0xFFFF0000) | (temp_r9_2 << 0x10));
            M2C_FIELD(var_r7_2, s32 *, 0x40) = (s32) (((temp_r11_2 >> 0x10U) & ~0xFFFF0000) | (temp_r10_2 << 0x10));
            M2C_FIELD(var_r7_2, s32 *, 0x44) = (s32) ((M2C_FIELD(temp_r8, u16 *, 0xE) & ~0xFFFF0000) | (temp_r11_2 << 0x10));
            var_r7 = var_r7_2 + 8;
            if (temp_r6 == 7) {
                var_r7 += 0x40;
            }
            var_r6 = temp_r6 + 1;
            var_ctr -= 1;
        } while (var_ctr != 0);
        return;
    case 1:
    case 5:
        var_r8_2 = temp_r5;
        var_r7_3 = (unsigned char *) (M2C_FIELD(arg0, void **, 0x18));
        var_r6_2 = 0;
        temp_r5_2 = M2C_FIELD(arg0, s32 *, 0x20);
        var_ctr_2 = 8;
        do {
            M2C_PREFETCH(var_r8_2 + temp_r5_2);
            temp_r9_3 = M2C_FIELD(var_r8_2, u32 *, 3);
            temp_r10_3 = M2C_FIELD(var_r8_2, u32 *, 7);
            temp_r11_3 = M2C_FIELD(var_r8_2, u32 *, 0xB);
            M2C_FIELD(var_r7_3, s32 *, 0) = (s32) (((temp_r9_3 >> 0x18U) & ~0xFFFFFF00) | (M2C_FIELD(var_r8_2, s32 *, -1) << 8));
            temp_r8_2 = (unsigned char *) (var_r8_2 + temp_r5_2);
            M2C_FIELD(var_r7_3, s32 *, 4) = (s32) (((temp_r10_3 >> 0x18U) & ~0xFFFFFF00) | (temp_r9_3 << 8));
            M2C_FIELD(var_r7_3, s32 *, 0x40) = (s32) (((temp_r11_3 >> 0x18U) & ~0xFFFFFF00) | (temp_r10_3 << 8));
            M2C_FIELD(var_r7_3, s32 *, 0x44) = (s32) ((M2C_FIELD(var_r8_2, u8 *, 0xF) & ~0xFFFFFF00) | (temp_r11_3 << 8));
            var_r7_4 = var_r7_3 + 8;
            if (var_r6_2 == 7) {
                var_r7_4 += 0x40;
            }
            temp_r6_2 = var_r6_2 + 1;
            M2C_PREFETCH(temp_r8_2 + temp_r5_2);
            temp_r9_4 = M2C_FIELD(temp_r8_2, u32 *, 3);
            temp_r10_4 = M2C_FIELD(temp_r8_2, u32 *, 7);
            temp_r11_4 = M2C_FIELD(temp_r8_2, u32 *, 0xB);
            M2C_FIELD(var_r7_4, s32 *, 0) = (s32) (((temp_r9_4 >> 0x18U) & ~0xFFFFFF00) | (M2C_FIELD(temp_r8_2, s32 *, -1) << 8));
            var_r8_2 = (s32) (temp_r8_2 + temp_r5_2);
            M2C_FIELD(var_r7_4, s32 *, 4) = (s32) (((temp_r10_4 >> 0x18U) & ~0xFFFFFF00) | (temp_r9_4 << 8));
            M2C_FIELD(var_r7_4, s32 *, 0x40) = (s32) (((temp_r11_4 >> 0x18U) & ~0xFFFFFF00) | (temp_r10_4 << 8));
            M2C_FIELD(var_r7_4, s32 *, 0x44) = (s32) ((M2C_FIELD(temp_r8_2, u8 *, 0xF) & ~0xFFFFFF00) | (temp_r11_4 << 8));
            var_r7_3 = var_r7_4 + 8;
            if (temp_r6_2 == 7) {
                var_r7_3 += 0x40;
            }
            var_r6_2 = temp_r6_2 + 1;
            var_ctr_2 -= 1;
        } while (var_ctr_2 != 0);
        return;
    case 3:
    case 7:
        var_r8_3 = temp_r5;
        var_r7_5 = (unsigned char *) (M2C_FIELD(arg0, void **, 0x18));
        var_r6_3 = 0;
        temp_r5_3 = M2C_FIELD(arg0, s32 *, 0x20);
        var_ctr_3 = 8;
        do {
            M2C_PREFETCH(var_r8_3 + temp_r5_3);
            temp_r9_5 = M2C_FIELD(var_r8_3, u32 *, 1);
            temp_r10_5 = M2C_FIELD(var_r8_3, u32 *, 5);
            temp_r11_5 = M2C_FIELD(var_r8_3, u32 *, 9);
            M2C_FIELD(var_r7_5, s32 *, 0) = (s32) (((temp_r9_5 >> 8U) & ~0xFF000000) | (M2C_FIELD(var_r8_3, s32 *, -3) << 0x18));
            temp_r8_3 = (unsigned char *) (var_r8_3 + temp_r5_3);
            M2C_FIELD(var_r7_5, s32 *, 4) = (s32) (((temp_r10_5 >> 8U) & ~0xFF000000) | (temp_r9_5 << 0x18));
            M2C_FIELD(var_r7_5, s32 *, 0x40) = (s32) (((temp_r11_5 >> 8U) & ~0xFF000000) | (temp_r10_5 << 0x18));
            M2C_FIELD(var_r7_5, s32 *, 0x44) = (s32) ((((u32) M2C_FIELD(var_r8_3, u32 *, 0xD) >> 8U) & ~0xFF000000) | (temp_r11_5 << 0x18));
            var_r7_6 = var_r7_5 + 8;
            if (var_r6_3 == 7) {
                var_r7_6 += 0x40;
            }
            temp_r6_3 = var_r6_3 + 1;
            M2C_PREFETCH(temp_r8_3 + temp_r5_3);
            temp_r9_6 = M2C_FIELD(temp_r8_3, u32 *, 1);
            temp_r10_6 = M2C_FIELD(temp_r8_3, u32 *, 5);
            temp_r11_6 = M2C_FIELD(temp_r8_3, u32 *, 9);
            M2C_FIELD(var_r7_6, s32 *, 0) = (s32) (((temp_r9_6 >> 8U) & ~0xFF000000) | (M2C_FIELD(temp_r8_3, s32 *, -3) << 0x18));
            var_r8_3 = (s32) (temp_r8_3 + temp_r5_3);
            M2C_FIELD(var_r7_6, s32 *, 4) = (s32) (((temp_r10_6 >> 8U) & ~0xFF000000) | (temp_r9_6 << 0x18));
            M2C_FIELD(var_r7_6, s32 *, 0x40) = (s32) (((temp_r11_6 >> 8U) & ~0xFF000000) | (temp_r10_6 << 0x18));
            M2C_FIELD(var_r7_6, s32 *, 0x44) = (s32) ((((u32) M2C_FIELD(temp_r8_3, u32 *, 0xD) >> 8U) & ~0xFF000000) | (temp_r11_6 << 0x18));
            var_r7_5 = var_r7_6 + 8;
            if (temp_r6_3 == 7) {
                var_r7_5 += 0x40;
            }
            var_r6_3 = temp_r6_3 + 1;
            var_ctr_3 -= 1;
        } while (var_ctr_3 != 0);
        return;
    default:
        return;
    }
}
