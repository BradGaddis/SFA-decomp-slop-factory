#include "types.h"

u32 fn_801F7254(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4) {
    u16 s0;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r3;
    s32 var_r3_3;
    s32 var_r5_2;
    s32 var_r6;
    u32 var_r5;
    u32 var_r6_2;
    u8 temp_r0;
    u8 temp_r0_4;
    u8 *var_r3;
    u8 *var_r3_2;
    u8 *var_r4;
    u8 *var_r4_2;
    u8 *var_r6_3;
    u8 *var_r7;

    var_r5 = arg2;
    var_r4 = (unsigned char *)(arg1 - 1);
    var_r6 = ((s32) arg0 * -1) & 3;
    var_r3_2 = (unsigned char *)(arg0 - 1);
    if (var_r6 != 0) {
        var_r5 -= var_r6;
        do {
            temp_r0 = M2C_FIELD(var_r4, u8 *, 1);
            var_r4 += 1;
            var_r6 -= 1;
            var_r3_2 += 1;
            M2C_FIELD(var_r3_2, u8 *, 1) = temp_r0;
        } while (var_r6 != 0);
    }
    var_r6_2 = var_r5 >> 5U;
    var_r7 = var_r4 - 3;
    var_r4_2 = var_r3_2 - 3;
    if (var_r6_2 != 0) {
        do {
            var_r6_2 -= 1;
            M2C_FIELD(var_r4_2, s32 *, 4) = (s32) M2C_FIELD(var_r7, s32 *, 4);
            M2C_FIELD(var_r4_2, s32 *, 8) = (s32) M2C_FIELD(var_r7, s32 *, 8);
            M2C_FIELD(var_r4_2, s32 *, 0xC) = (s32) M2C_FIELD(var_r7, s32 *, 0xC);
            M2C_FIELD(var_r4_2, s32 *, 0x10) = (s32) M2C_FIELD(var_r7, s32 *, 0x10);
            M2C_FIELD(var_r4_2, s32 *, 0x14) = (s32) M2C_FIELD(var_r7, s32 *, 0x14);
            temp_r3 = M2C_FIELD(var_r7, s32 *, 0x1C);
            M2C_FIELD(var_r4_2, s32 *, 0x18) = (s32) M2C_FIELD(var_r7, s32 *, 0x18);
            temp_r0_2 = M2C_FIELD(var_r7, s32 *, 0x20);
            var_r7 += 0x20;
            M2C_FIELD(var_r4_2, s32 *, 0x1C) = temp_r3;
            var_r4_2 += 0x20;
            M2C_FIELD(var_r4_2, s32 *, 0x20) = temp_r0_2;
        } while (var_r6_2 != 0);
    }
    var_r3_3 = (var_r5 >> 2U) & 7;
    if (var_r3_3 != 0) {
        do {
            temp_r0_3 = M2C_FIELD(var_r7, s32 *, 4);
            var_r7 += 4;
            var_r3_3 -= 1;
            var_r4_2 += 4;
            M2C_FIELD(var_r4_2, s32 *, 4) = temp_r0_3;
        } while (var_r3_3 != 0);
    }
    var_r5_2 = var_r5 & 3;
    var_r6_3 = var_r7 + 3;
    var_r3 = var_r4_2 + 3;
    if (var_r5_2 != 0) {
        do {
            temp_r0_4 = M2C_FIELD(var_r6_3, u8 *, 1);
            var_r6_3 += 1;
            var_r5_2 -= 1;
            var_r3 += 1;
            M2C_FIELD(var_r3, u8 *, 1) = temp_r0_4;
        } while (var_r5_2 != 0);
        return (u32) var_r3;
    }
    return (u32) var_r3;
}
