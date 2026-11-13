#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8036A2D8;

u32 fn_801B09E8(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5) {
    M2C_UNK *var_r9;
    f64 temp_f0;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r10;
    s32 temp_r4;
    s32 temp_r4_2;
    s32 var_ctr;
    s32 var_r10;
    s32 var_r4;
    s32 var_r4_2;
    s32 var_r8;
    s32 var_r8_2;
    u32 temp_r5;
    u32 temp_r5_2;
    u32 temp_r6;
    u32 temp_r6_2;
    u32 temp_r7;
    u32 temp_r7_2;
    u32 b0;

    var_r9 = &lbl_8036A2D8;
    var_r10 = 0;
    var_ctr = 0x20;
loop_1:
    var_r8 = var_r10 / 8;
    temp_r7 = (u32) var_r10 >> 0x1FU;
    temp_r5 = (u32) var_r8 >> 0x1FU;
    temp_r6 = (var_r10 << 0x1D) - temp_r7;
    temp_r4 = ((temp_r6 << 3) | (temp_r6 >> 0x1DU)) + temp_r7;
    if ((((var_r8 & 1) ^ temp_r5) - temp_r5) == 0) {
        var_r4 = temp_r4 * 2;
    } else {
        var_r8 -= 1;
        var_r4 = (temp_r4 * 2) + 1;
    }
    temp_r0 = var_r4 + (var_r8 * 8);
    if ((temp_r0 < 0) || (temp_r0 >= 0x100)) {
loop_6:
        goto loop_6;
    }
    temp_r10 = var_r10 + 1;
    var_r8_2 = temp_r10 / 8;
    temp_r5_2 = (u32) var_r8_2 >> 0x1FU;
    temp_r7_2 = (u32) temp_r10 >> 0x1FU;
    temp_r6_2 = (temp_r10 << 0x1D) - temp_r7_2;
    M2C_FIELD(arg0 + (temp_r0 * 4), M2C_UNK *, 0) = (f32) M2C_FIELD(var_r9, f64 *, 0);
    temp_r4_2 = ((temp_r6_2 << 3) | (temp_r6_2 >> 0x1DU)) + temp_r7_2;
    if ((((var_r8_2 & 1) ^ temp_r5_2) - temp_r5_2) == 0) {
        var_r4_2 = temp_r4_2 * 2;
    } else {
        var_r8_2 -= 1;
        var_r4_2 = (temp_r4_2 * 2) + 1;
    }
    temp_r0_2 = var_r4_2 + (var_r8_2 * 8);
    if ((temp_r0_2 < 0) || (temp_r0_2 >= 0x100)) {
loop_12:
        goto loop_12;
    }
    temp_f0 = M2C_FIELD(var_r9, f64 *, 8);
    var_r10 = temp_r10 + 1;
    var_r9 = var_r9 + 8 + 8;
    *((u8 *) (arg0) + (temp_r0_2 * 4)) = (f32) temp_f0;
    var_ctr -= 1;
    if (var_ctr == 0) {
extern u8 arg0[];
    }
    goto loop_1;
}
