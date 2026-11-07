#include "types.h"

M2C_UNK fn_80003488(s32, s32, u32);                 /* extern */

u32 fn_801E9334(u32 arg0, u32 arg1, u32 arg2) {
    s32 temp_r3;
    s32 var_r29;
    s32 var_r31;
    s32 var_r3;
    u32 temp_r0;
    u32 var_r30;

    var_r29 = 0;
    var_r3 = 0;
    goto loop_4;
block_1:
    temp_r3 = M2C_FIELD(arg0, s32 *, 0xC);
    var_r30 = 1U;
    var_r31 = 0;
    temp_r0 = M2C_FIELD(arg0, s32 *, 8) - temp_r3;
    if (var_r30 <= temp_r0) {
        goto block_3;
    }
    var_r31 = 0x302;
    var_r30 = temp_r0;
block_3:
    fn_80003488(arg1 + var_r29, arg0 + temp_r3 + 0x10, var_r30);
    var_r3 = var_r31;
    var_r29 += 1;
    M2C_FIELD(arg0, s32 *, 0xC) = (s32) (M2C_FIELD(arg0, s32 *, 0xC) + var_r30);
loop_4:
    if (var_r3 != 0) {
        goto block_6;
    }
    if (var_r29 < (s32) arg2) {
        goto block_1;
    }
block_6:
    return (u32) var_r3;
}
