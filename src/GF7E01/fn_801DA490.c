#include "types.h"

u32 fn_801DA490(u32 arg0, u32 arg1, u32 arg2) {
    s32 spC;
    s32 sp8;
    s32 temp_r0;
    s32 var_r0;
    s32 var_r3;
    s32 var_r4;
    u32 (*temp_r12)(s32, s32 *, s32 *);
    u32 temp_r3;

    temp_r0 = M2C_FIELD(arg0, s32 *, 0x48);
    if ((temp_r0 != 4) && (temp_r0 != -4) && (temp_r0 != 6) && (temp_r0 != -6)) {
        M2C_FIELD(arg1, M2C_UNK *, 0) = -1;
        var_r3 = 0;
        M2C_FIELD(arg2, M2C_UNK *, 0) = 1;
    } else {
        var_r3 = 1;
    }
    if (var_r3 == 0) {
        return 0U;
    }
    temp_r12 = M2C_FIELD(arg0, u32 (**)(s32, s32 *, s32 *), 0xFFC);
    if (temp_r12 == NULL) {
        M2C_FIELD(arg1, M2C_UNK *, 0) = -2;
        M2C_FIELD(arg2, M2C_UNK *, 0) = 1;
        return 0U;
    }
    temp_r3 = temp_r12(M2C_FIELD(arg0, s32 *, 0x1010), &spC, &sp8);
    if ((s32) M2C_FIELD(arg0, s32 *, 0x48) != 4) {
        var_r0 = 0;
    } else if ((s32) M2C_FIELD(arg0, s32 *, 0x50) != 0) {
        var_r0 = 0;
    } else if ((s32) M2C_FIELD(arg0, s32 *, 0x96C) != 0) {
        var_r0 = 0;
    } else {
        var_r0 = 1;
    }
    if ((var_r0 != 0) && ((s32) M2C_FIELD(arg0, s32 *, 0x1000) != -5)) {
        var_r4 = spC - M2C_FIELD(arg0, s32 *, 0x1000);
        if (var_r4 < 0) {
            var_r4 = var_r4 + (M2C_FIELD(arg0, s32 *, 0x100C) + 1);
        }
        M2C_FIELD(arg0, s32 *, 0x1004) = (s32) (M2C_FIELD(arg0, s32 *, 0x1004) + var_r4);
    }
    M2C_FIELD(arg0, s32 *, 0x1000) = spC;
    M2C_FIELD(arg0, s32 *, 0x1008) = sp8;
    M2C_FIELD(arg1, M2C_UNK *, 0) = (s32) M2C_FIELD(arg0, u8 ***, 0x1004);
    M2C_FIELD(arg2, M2C_UNK *, 0) = (s32) M2C_FIELD(arg0, u8 ***, 0x1008);
    return temp_r3;
}
