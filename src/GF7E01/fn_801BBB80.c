#include "types.h"

u32 fn_801BBB80(u32 arg0, u32 arg1) {
    s32 temp_r31;
    M2C_UNK (*temp_r30)(u32);
    s32 var_r3;

    M2C_FIELD(arg0, s32 *, 0x348) = 0;
    var_r3 = arg1 - 1;
    temp_r31 = M2C_FIELD(arg0, s32 *, 0x334);
    temp_r30 = M2C_FIELD(arg0, M2C_UNK (**)(u32), 0x2D4);
    M2C_FIELD(arg0, s32 *, 0x334) = (s32) (temp_r31 - var_r3);
    M2C_FIELD(arg0, s32 *, 0x33C) = (s32) (M2C_FIELD(arg0, s32 *, 0x33C) - var_r3);
    while ((s32) M2C_FIELD(arg0, s32 *, 0x33C) < 0) {
        M2C_FIELD(arg0, s32 *, 0x33C) += M2C_FIELD(arg0, s32 *, 0x1D8);
        M2C_FIELD(arg0, s32 *, 0x338) -= 1;
    }
    while ((s32) M2C_FIELD(arg0, s32 *, 0x334) < temp_r31) {
        temp_r30(arg0);
        M2C_FIELD(arg0, s32 *, 0x33C) += 1;
        if ((s32) M2C_FIELD(arg0, s32 *, 0x33C) >= (s32) M2C_FIELD(arg0, s32 *, 0x1D8)) {
            M2C_FIELD(arg0, s32 *, 0x33C) = 0;
            M2C_FIELD(arg0, s32 *, 0x338) += 1;
        }
        var_r3 = M2C_FIELD(arg0, s32 *, 0x334);
        M2C_FIELD(arg0, s32 *, 0x334) = (s32) (var_r3 + 1);
    }
    return (u32) var_r3;
}
