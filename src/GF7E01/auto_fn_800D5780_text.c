#pragma opt_common_subs off
#include "types.h"

void fn_800D5780(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    s32 var_r31;
    u32 var_r30;

    var_r30 = arg3;
    if ((u16) **M2C_FIELD(arg0, u16 ***, 0x38) != 0x2A5) {
        goto block_7;
    }
    if ((s32) arg1 < 4) {
        goto block_7;
    }
    var_r31 = 0;
    goto loop_6;
block_3:
    if (!(var_r30 & 1)) {
        goto block_5;
    }
    fn_800D8FBC(M2C_FIELD(arg0, s32 *, 0x1D8) + (M2C_FIELD(arg0, u16 *, 0x1D4) * var_r31), (s32) arg1, (s32) arg2);
block_5:
    var_r30 = (u32) ((s32) var_r30 >> 1);
    var_r31 += 1;
loop_6:
    if (var_r31 < (s32) M2C_FIELD(arg0, u8 *, 0x1D6)) {
        goto block_3;
    }
block_7:
    return;
}
