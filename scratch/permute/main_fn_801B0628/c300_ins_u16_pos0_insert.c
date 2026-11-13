#include "types.h"

u32 fn_801B0628(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5) {
    u16 s0;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r5_2;
    s32 temp_r5_4;
    s32 var_ctr;
    s32 var_r5;
    s32 var_r5_2;
    s32 var_r8;
    s32 var_r8_2;
    u32 temp_r5;
    u32 temp_r5_3;
    u32 temp_r6;
    u32 temp_r6_2;
    u32 temp_r7_2;
    u32 temp_r7_4;
    u32 var_r3;
    u32 var_r4;
    u8 temp_r7;
    u8 temp_r7_3;

    var_r3 = arg0;
    var_r4 = arg1;
    var_ctr = 0x20;
loop_1:
    temp_r7 = M2C_FIELD(var_r3, u8 *, 0);
    var_r8 = (s8) temp_r7 / 8;
    temp_r5 = (u32) var_r8 >> 0x1FU;
    temp_r7_2 = (u32) (s8) temp_r7 >> 0x1FU;
    temp_r6 = ((s8) temp_r7 << 0x1D) - temp_r7_2;
    temp_r5_2 = ((temp_r6 << 3) | (temp_r6 >> 0x1DU)) + temp_r7_2;
    if ((((var_r8 & 1) ^ temp_r5) - temp_r5) == 0) {
        var_r5 = temp_r5_2 * 2;
    } else {
        var_r8 -= 1;
        var_r5 = (temp_r5_2 * 2) + 1;
    }
    temp_r0 = var_r5 + (var_r8 * 8);
    if ((temp_r0 < 0) || (temp_r0 >= 0x100)) {
loop_6:
        goto loop_6;
    }
    temp_r7_3 = M2C_FIELD(var_r3, u8 *, 1);
    M2C_FIELD(var_r4, s8 *, 0) = (s8) temp_r0;
    var_r8_2 = (s8) temp_r7_3 / 8;
    temp_r5_3 = (u32) var_r8_2 >> 0x1FU;
    temp_r7_4 = (u32) (s8) temp_r7_3 >> 0x1FU;
    temp_r6_2 = ((s8) temp_r7_3 << 0x1D) - temp_r7_4;
    temp_r5_4 = ((temp_r6_2 << 3) | (temp_r6_2 >> 0x1DU)) + temp_r7_4;
    if ((((var_r8_2 & 1) ^ temp_r5_3) - temp_r5_3) == 0) {
        var_r5_2 = temp_r5_4 * 2;
    } else {
        var_r8_2 -= 1;
        var_r5_2 = (temp_r5_4 * 2) + 1;
    }
    temp_r0_2 = var_r5_2 + (var_r8_2 * 8);
    if ((temp_r0_2 < 0) || (temp_r0_2 >= 0x100)) {
loop_12:
        goto loop_12;
    }
    M2C_FIELD(var_r4, s8 *, 1) = (s8) temp_r0_2;
    var_r4 += 2;
    var_r3 += 2;
    var_ctr -= 1;
    if (var_ctr == 0) {
        return var_r3;
    }
    goto loop_1;
}
