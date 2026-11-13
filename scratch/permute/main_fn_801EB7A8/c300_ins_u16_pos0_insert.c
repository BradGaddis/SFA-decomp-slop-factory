#include "types.h"

u32 fn_801EB7A8(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    u16 s0;
    s32 var_r3_2;
    s32 var_r4_2;
    s32 var_r6;
    u32 var_r3;
    u32 var_r4;
    u32 var_r5;
    u8 var_r7;

    var_r3 = arg0;
    var_r5 = arg2;
    var_r6 = var_r3 - 1;
    var_r7 = (u8) arg1;
    if (var_r5 >= 0x20U) {
        var_r3_2 = ~(var_r6 | var_r6) & 3;
        if (var_r3_2 != 0) {
            var_r5 -= var_r3_2;
            do {
                var_r3_2 -= 1;
                var_r6 += 1;
                M2C_FIELD(var_r6, u8 *, 1) = var_r7;
            } while (var_r3_2 != 0);
        }
        if (var_r7 != 0) {
            var_r7 |= (var_r7 << 8) | ((var_r7 << 0x18) | (var_r7 << 0x10));
        }
        var_r4 = var_r5 >> 5U;
        var_r3 = var_r6 - 3;
        if (var_r4 != 0) {
            do {
                M2C_FIELD(var_r3, s32 *, 4) = (s32) var_r7;
                var_r4 -= 1;
                M2C_FIELD(var_r3, s32 *, 8) = (s32) var_r7;
                M2C_FIELD(var_r3, s32 *, 0xC) = (s32) var_r7;
                M2C_FIELD(var_r3, s32 *, 0x10) = (s32) var_r7;
                M2C_FIELD(var_r3, s32 *, 0x14) = (s32) var_r7;
                M2C_FIELD(var_r3, s32 *, 0x18) = (s32) var_r7;
                M2C_FIELD(var_r3, s32 *, 0x1C) = (s32) var_r7;
                var_r3 += 0x20;
                M2C_FIELD(var_r3, s32 *, 0x20) = (s32) var_r7;
            } while (var_r4 != 0);
        }
        var_r4_2 = (var_r5 >> 2U) & 7;
        if (var_r4_2 != 0) {
            do {
                var_r4_2 -= 1;
                var_r3 += 4;
                M2C_FIELD(var_r3, s32 *, 4) = (s32) var_r7;
            } while (var_r4_2 != 0);
        }
        var_r6 = var_r3 + 3;
        var_r5 &= 3;
    }
    if (var_r5 != 0) {
        do {
            var_r5 -= 1;
            var_r6 += 1;
            M2C_FIELD(var_r6, u8 *, 1) = var_r7;
        } while (var_r5 != 0);
        return var_r3;
    }
    return var_r3;
}
