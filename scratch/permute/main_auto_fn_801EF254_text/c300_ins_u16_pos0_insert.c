#include "types.h"


u32 fn_801EF254(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4) {
    u16 s0;
    u32 sp18;
    u32 sp14;
    u32 sp10;
    u32 spC;
    u32 sp8;
    s32 var_r31_2;
    u32 var_r31;
    u32 var_r3;

    *((s32 *) &var_r3) = arg0;
    var_r31 = var_r3;
    sp18 = arg4;
    sp8 = var_r3;
    spC = arg3;
    sp10 = arg4;
    sp14 = arg2;
    sp18 = 0;
    goto loop_2;
block_1:
    ((M2C_UNK (*)(u32, M2C_UNK)) arg1)(var_r31, 1);
    var_r3 = sp18;
    var_r31 += arg3;
    sp18 = var_r3 + 1;
loop_2:
    if (arg4 > sp18) {
        goto block_1;
    }
    if (sp18 >= sp10) {
        goto block_8;
    }
    if (sp14 == 0) {
        goto block_8;
    }
    var_r3 = sp8;
    var_r31_2 = var_r3 + (spC * sp18);
    goto loop_7;
block_6:
    var_r31_2 -= spC;
    ((M2C_UNK (*)(s32, M2C_UNK)) sp14)(var_r31_2, -1);
    var_r3 = sp18;
    sp18 = var_r3 - 1;
loop_7:
    if (sp18 != 0) {
        goto block_6;
    }
block_8:
    return var_r3;
}
