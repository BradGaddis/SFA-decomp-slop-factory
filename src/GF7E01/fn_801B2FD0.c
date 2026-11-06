#include "types.h"

u32 fn_801B2FD0(u32 arg0) {
    s32 temp_r4;
    u32 var_r3;
    void *temp_r5;

    fn_801B8ACC(arg0 + 0xCC);
    fn_801BE2A8(arg0 + 0xCC);
    temp_r5 = (void *)(arg0 + 0x158);
    temp_r4 = arg0 + 0xD00;
    var_r3 = 4;
    if ((s32) M2C_FIELD(arg0, s32 *, 0x1A4) == 0) {
        var_r3 = -1U;
    }
    M2C_FIELD(arg0, u32 *, 0x154) = var_r3;
    M2C_FIELD(temp_r5, s32 *, 0) = temp_r4;
    M2C_FIELD(temp_r5, s32 *, 8) = temp_r4;
    M2C_FIELD(temp_r5, s32 *, 0x10) = temp_r4;
    M2C_FIELD(temp_r5, s32 *, 0x18) = temp_r4;
    M2C_FIELD(temp_r5, s32 *, 0x20) = temp_r4;
    M2C_FIELD(temp_r5, s32 *, 0x28) = temp_r4;
    M2C_FIELD(temp_r5, s32 *, 4) = 8;
    M2C_FIELD(temp_r5, s32 *, 0xC) = 8;
    M2C_FIELD(temp_r5, s32 *, 0x14) = 8;
    M2C_FIELD(temp_r5, s32 *, 0x1C) = 8;
    M2C_FIELD(temp_r5, s32 *, 0x24) = 8;
    M2C_FIELD(temp_r5, s32 *, 0x2C) = 8;
    return var_r3;
}
