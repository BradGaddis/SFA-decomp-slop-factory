#include "types.h"

u32 fn_801F7040(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6) {
    s32 temp_r3;
    s32 temp_r7;
    s32 temp_r8;
    s32 temp_r9;
    s32 var_r11;
    s32 var_r3_2;
    s32 var_r5_2;
    u32 temp_r0_2;
    u32 var_r3;
    u32 var_r4;
    u32 var_r5;
    u32 var_r6;
    u8 temp_r0;
    u8 temp_r0_3;
    u8 *temp_r10;
    u8 *var_r10;
    u8 *var_r10_2;
    u8 *var_r10_3;

    var_r5 = arg2;
    var_r11 = arg0 + var_r5;
    var_r10 = (unsigned char *)(arg1 + var_r5);
    var_r3_2 = var_r11 & 3;
    if (!(var_r3_2 != 0)) {
        return var_r3;
    }
        var_r5 -= var_r3_2;
        do {
        temp_r0 = M2C_FIELD(var_r10, u8 *, -1);
        var_r10 -= 1;
        var_r3_2 -= 1;
        var_r11 -= 1;
        M2C_FIELD(var_r11, u8 *, -1) = temp_r0;
        } while (var_r3_2 != 0);
        }
        temp_r8 = ((s32) var_r10 * 8) & 0x18;
        temp_r7 = (s32) var_r10 & 3;
        temp_r9 = 0x20 - temp_r8;
        var_r6 = var_r5 >> 3U;
        temp_r10 = var_r10 + (4 - temp_r7);
        var_r4 = M2C_FIELD(temp_r10, u32 *, -4);
        var_r10_2 = temp_r10 - 4;
        do {
        temp_r0_2 = M2C_FIELD(var_r10_2, u32 *, -4);
        var_r6 -= 1;
        M2C_FIELD(var_r11, s32 *, -4) = (s32) ((temp_r0_2 << temp_r8) | (var_r4 >> temp_r9));
        var_r4 = M2C_FIELD(var_r10_2, u32 *, -8);
        var_r10_2 -= 8;
        var_r3 = var_r4 << temp_r8;
        var_r11 -= 8;
        M2C_FIELD(var_r11, s32 *, -8) = (s32) (var_r3 | (temp_r0_2 >> temp_r9));
        } while (var_r6 != 0);
        if (var_r5 & 4) {
        temp_r3 = M2C_FIELD(var_r10_2, s32 *, -4);
        var_r10_2 -= 4;
        var_r3 = temp_r3 << temp_r8;
        var_r11 -= 4;
        M2C_FIELD(var_r11, s32 *, -4) = (s32) (var_r3 | (var_r4 >> temp_r9));
        }
        var_r5_2 = var_r5 & 3;
        if (var_r5_2 != 0) {
        var_r10_3 = var_r10_2 + temp_r7;
        do {
        temp_r0_3 = M2C_FIELD(var_r10_3, u8 *, -1);
        var_r10_3 -= 1;
        var_r5_2 -= 1;
        var_r11 -= 1;
        M2C_FIELD(var_r11, u8 *, -1) = temp_r0_3;
        } while (var_r5_2 != 0);
        return var_r3;
}
