#include "types.h"



#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

extern "C" u32 fn_801EF408(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4) {
    u32 sp18;
    u32 sp14;
    u32 sp10;
    u32 spC;
    u32 sp8;
    s32 var_r31_2;
    u32 var_r30;
    u32 var_r31;

    var_r30 = arg0;
    if (var_r30 == 0) {
        goto block_10;
    }
    M2C_FIELD(var_r30, u32 *, 0) = arg3;
    M2C_FIELD(var_r30, u32 *, 4) = arg4;
    var_r30 += 0x10;
    if (arg1 == 0) {
        goto block_10;
    }
    *((s32 *) &sp18) = arg4;
    var_r31 = var_r30;
    sp8 = var_r30;
    spC = arg3;
    sp10 = arg4;
    sp14 = arg2;
    sp18 = 0;
    goto loop_4;
block_3:
    ((M2C_UNK (*)(u32, M2C_UNK)) arg1)(var_r31, 1);
    var_r31 += arg3;
    sp18 += 1;
loop_4:
    if (sp18 < arg4) {
        goto block_3;
    }
    if (sp10 <= sp18) {
        goto block_10;
    }
    if (sp14 == 0) {
        goto block_10;
    }
    var_r31_2 = sp8 + (spC * sp18);
    goto loop_9;
block_8:
    var_r31_2 -= spC;
    ((M2C_UNK (*)(s32, M2C_UNK)) sp14)(var_r31_2, -1);
    sp18 -= 1;
loop_9:
    if (sp18 != 0) {
        goto block_8;
    }
block_10:
    return var_r30;
}
