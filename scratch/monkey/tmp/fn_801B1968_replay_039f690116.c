#include "types.h"

u32 fn_801B1968(u32 arg0, u32 arg1, s32 *arg2) {
    s32 temp_r4;
    u32 var_r7_7;
    u32 var_r7_6;
    u32 var_r12;
    u32 var_r9;
    u32 var_r7_9;
    s32 var_r6;
    u32 var_r7;
    u32 var_r8_2;
    s32 var_r6_3;
    u32 temp_r7;
    u8 *var_r4;
    s32 temp_r6;
    s32 var_r6_5;
    u32 var_r7_4;
    u32 var_r7_2;
    s32 var_r6_8;
    s32 var_r7_8;
    s32 var_r6_4;
    u32 var_r10;
    s32 temp_r0;
    s32 var_r6_2;
    s32 var_r6_6;
    u32 var_r7_5;
    u32 var_r7_3;
    u32 var_r11;
    s32 var_r6_7;
    u32 var_r8;
    s32 var_r6_9;

    temp_r0 = arg1 + 4;
    temp_r4 = temp_r0 & 0xFFFFFFFC;
    temp_r6 = (temp_r0 - temp_r4) * 8;
    var_r8 = M2C_FIELD(temp_r4, u32 *, 4);
    var_r4 = (u8 *)(temp_r4 + 8);
    temp_r7 = M2C_FIELD(temp_r4, s32 *, 0) << temp_r6;
    if (temp_r6 >= 0x1E) {
        var_r6 = temp_r6 - 0x1E;
        if (var_r6 != 0) {
            var_r9 = (u32) (temp_r7 | (var_r8 >> 1U)) >> 0x1EU;
            var_r7 = var_r8 * 2;
        } else {
            var_r9 = temp_r7 >> 0x1EU;
            var_r7 = var_r8;
        }
        var_r8 = M2C_FIELD(temp_r4, u32 *, 8);
        var_r4 += 4;
    } else {
        var_r9 = temp_r7 >> 0x1EU;
        var_r7 = temp_r7 * 4;
        var_r6 = temp_r6 + 2;
    }
    var_r6_2 = var_r6 + 2;
    if (var_r6_2 >= 0x20) {
        var_r6_2 -= 0x20;
        var_r7_2 = var_r8 << var_r6_2;
        var_r8 = M2C_FIELD(var_r4, u32 *, 0);
        var_r4 += 4;
    } else {
        var_r7_2 = var_r7 * 4;
    }
    if (var_r6_2 >= 0x1D) {
        var_r6_3 = var_r6_2 - 0x1D;
        if (var_r6_3 != 0) {
            var_r10 = (u32) (var_r7_2 | (var_r8 >> (3 - var_r6_3))) >> 0x1DU;
            var_r7_3 = var_r8 << var_r6_3;
        } else {
            var_r10 = var_r7_2 >> 0x1DU;
            var_r7_3 = var_r8;
        }
        var_r8 = M2C_FIELD(var_r4, u32 *, 0);
        var_r4 += 4;
    } else {
        var_r10 = var_r7_2 >> 0x1DU;
        var_r7_3 = var_r7_2 * 8;
        var_r6_3 = var_r6_2 + 3;
    }
    var_r6_4 = var_r6_3 + 1;
    if (var_r6_4 >= 0x20) {
        var_r6_4 -= 0x20;
        var_r7_4 = var_r8 << var_r6_4;
        var_r8 = M2C_FIELD(var_r4, u32 *, 0);
        var_r4 += 4;
    } else {
        var_r7_4 = var_r7_3 * 2;
    }
    if (var_r6_4 >= 0x11) {
        var_r6_5 = var_r6_4 - 0x11;
        if (var_r6_5 != 0) {
            var_r11 = (u32) (var_r7_4 | (var_r8 >> (0xF - var_r6_5))) >> 0x11U;
            var_r7_5 = var_r8 << var_r6_5;
        } else {
            var_r11 = var_r7_4 >> 0x11U;
            var_r7_5 = var_r8;
        }
        var_r8 = M2C_FIELD(var_r4, u32 *, 0);
        var_r4 += 4;
    } else {
        var_r11 = var_r7_4 >> 0x11U;
        var_r7_5 = var_r7_4 << 0xF;
        var_r6_5 = var_r6_4 + 0xF;
    }
    var_r6_6 = var_r6_5 + 1;
    if (var_r6_6 >= 0x20) {
        var_r6_6 -= 0x20;
        var_r7_6 = var_r8 << var_r6_6;
        var_r8 = M2C_FIELD(var_r4, u32 *, 0);
        var_r4 += 4;
    } else {
        var_r7_6 = var_r7_5 * 2;
    }
    if (var_r6_6 >= 0x11) {
        var_r6_7 = var_r6_6 - 0x11;
        if (var_r6_7 != 0) {
            var_r12 = (u32) (var_r7_6 | (var_r8 >> (0xF - var_r6_7))) >> 0x11U;
            var_r7_7 = var_r8 << var_r6_7;
        } else {
            var_r12 = var_r7_6 >> 0x11U;
            var_r7_7 = var_r8;
        }
        var_r8 = M2C_FIELD(var_r4, u32 *, 0);
        var_r4 += 4;
    } else {
        var_r12 = var_r7_6 >> 0x11U;
        var_r7_7 = var_r7_6 << 0xF;
        var_r6_7 = var_r6_6 + 0xF;
    }
    var_r6_8 = var_r6_7 + 1;
    if (var_r6_8 >= 0x20) {
        var_r6_8 -= 0x20;
        var_r7_8 = var_r8 << var_r6_8;
        var_r8 = M2C_FIELD(var_r4, u32 *, 0);
        var_r4 += 4;
    } else {
        var_r7_8 = var_r7_7 * 2;
    }
    var_r6_9 = var_r6_8 + 1;
    if (var_r6_9 >= 0x20) {
        var_r6_9 -= 0x20;
        var_r7_9 = var_r8 << var_r6_9;
        var_r8 = M2C_FIELD(var_r4, u32 *, 0);
    } else {
        var_r7_9 = var_r7_8 * 2;
    }
    if (var_r6_9 >= 0xA) {
        if ((var_r6_9 - 0xA) != 0) {
            var_r8_2 = (u32) (var_r7_9 | (var_r8 >> (0x16 - (var_r6_9 - 0xA)))) >> 0xAU;
        } else {
            var_r8_2 = var_r7_9 >> 0xAU;
        }
    } else {
        var_r8_2 = var_r7_9 >> 0xAU;
    }
    M2C_FIELD(arg0, s32 *, 0x1C) = (s32) (var_r12 | ((var_r10 << 0x1E) | (var_r11 << 0xF)));
    M2C_FIELD(arg0, s32 *, 0x18) = (s32) ((0 & ~0x3FFFFFFF) | (var_r10 >> 2U) | ((0 & ~0x7FFF) | (var_r11 >> 0x11U)));
    M2C_FIELD(arg0, s32 *, 0x20) = (s32) (var_r9 == 0);
    M2C_FIELD(arg0, u32 *, 0x24) = var_r8_2;
    M2C_FIELD(arg2, s32 *, 0) = 0xC;
    return arg0;
}
