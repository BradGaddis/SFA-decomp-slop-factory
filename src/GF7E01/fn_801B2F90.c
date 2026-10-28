#include "types.h"

s32 fn_801B2F90(u32 arg0) {
    s32 temp_r0;
    s16 temp_r0_2;
    s32 var_r4;
    u8 *temp_r5;

    temp_r5 = (u8 *)arg0 + 0x124;
    var_r4 = 4;
    if (M2C_FIELD(arg0, s32 *, 0x1A4) == 0) {
        var_r4 = -1;
    }
    M2C_FIELD(arg0, s32 *, 0x120) = var_r4;
    temp_r0 = M2C_FIELD(arg0, s16 *, 0x280);
    M2C_FIELD(temp_r5, s32 *, 4) = temp_r0;
    M2C_FIELD(temp_r5, s32 *, 0xC) = temp_r0;
    temp_r0_2 = M2C_FIELD(arg0, s16 *, 0x282);
    M2C_FIELD(temp_r5, s32 *, 0x14) = temp_r0_2;
    M2C_FIELD(temp_r5, s32 *, 0x1C) = temp_r0_2;
    M2C_FIELD(temp_r5, s32 *, 0x24) = temp_r0_2;
    M2C_FIELD(temp_r5, s32 *, 0x2C) = temp_r0_2;
    return arg0;
}
