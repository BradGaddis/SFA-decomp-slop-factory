#include "types.h"

u32 fn_801F70EC(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6, u32 arg7) {
    u16 s0;
    s32 temp_r10;
    s32 temp_r11;
    s32 temp_r9;
    s32 var_r5_2;
    s32 var_r6;
    u32 temp_r0_3;
    u32 temp_r3;
    u32 var_r4;
    u32 var_r5;
    u32 var_r7;
    u8 temp_r0;
    u8 temp_r0_4;
    void *temp_r0_2;
    u8 *temp_r8;
    u8 *var_r3;
    u8 *var_r3_2;
    u8 *var_r4_2;
    u8 *var_r6_2;
    u8 *var_r8;
    u8 *var_r8_2;

    var_r5 = arg2;
    var_r8 = (unsigned char *)(arg1 - 1);
    var_r6 = ((s32) arg0 * -1) & 3;
    var_r3_2 = (unsigned char *)(arg0 - 1);
    if (var_r6 != 0) {
        var_r5 -= var_r6;
        do {
            temp_r0 = M2C_FIELD(var_r8, u8 *, 1);
            var_r8 += 1;
            var_r6 -= 1;
            var_r3_2 += 1;
            M2C_FIELD(var_r3_2, u8 *, 1) = temp_r0;
        } while (var_r6 != 0);
    }
    temp_r0_2 = var_r8 + 1;
    var_r6_2 = var_r3_2 - 3;
    temp_r9 = (s32) temp_r0_2 & 3;
    var_r7 = var_r5 >> 3U;
    temp_r8 = var_r8 - temp_r9;
    temp_r10 = ((s32) temp_r0_2 * 8) & 0x18;
    var_r4 = M2C_FIELD(temp_r8, u32 *, 1);
    var_r8_2 = temp_r8 + 1;
    temp_r11 = 0x20 - temp_r10;
    do {
        temp_r3 = M2C_FIELD(var_r8_2, u32 *, 4);
        var_r7 -= 1;
        M2C_FIELD(var_r6_2, s32 *, 4) = (s32) ((var_r4 << temp_r10) | (temp_r3 >> temp_r11));
        var_r4 = M2C_FIELD(var_r8_2, u32 *, 8);
        var_r8_2 += 8;
        var_r6_2 += 8;
        M2C_FIELD(var_r6_2, s32 *, 8) = (s32) ((temp_r3 << temp_r10) | (var_r4 >> temp_r11));
    } while (var_r7 != 0);
    if (var_r5 & 4) {
        temp_r0_3 = M2C_FIELD(var_r8_2, u32 *, 4);
        var_r8_2 += 4;
        var_r6_2 += 4;
        M2C_FIELD(var_r6_2, s32 *, 4) = (s32) ((var_r4 << temp_r10) | (temp_r0_3 >> temp_r11));
    }
    var_r5_2 = var_r5 & 3;
    var_r3 = var_r6_2 + 3;
    if (var_r5_2 != 0) {
        var_r4_2 = (var_r8_2 + 3) - (4 - temp_r9);
        do {
            temp_r0_4 = M2C_FIELD(var_r4_2, u8 *, 1);
            var_r4_2 += 1;
            var_r5_2 -= 1;
            var_r3 += 1;
            M2C_FIELD(var_r3, u8 *, 1) = temp_r0_4;
        } while (var_r5_2 != 0);
        return (u32) var_r3;
    }
    return (u32) var_r3;
}
