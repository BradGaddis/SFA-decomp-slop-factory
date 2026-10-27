#include "types.h"

__declspec(section ".data") extern u32 lbl_8037EED8;
__declspec(section ".data") extern u32 lbl_8037EEDC;

u32 fn_801DA8B0(void *arg0, u32 arg1, s32 *arg2) {
    s32 temp_r0;
    s32 var_r31;
    u32 temp_r3;
    u32 var_r5;

    *arg2 = M2C_FIELD(arg0, s32 *, 0x118);
    if ((s32) *arg2 == 0) {
        goto block_2;
    }
    var_r31 = M2C_FIELD(arg0, s32 *, 0x13C);
    var_r5 = M2C_FIELD(arg0, u32 *, 0x140);
    goto block_5;
block_2:
    temp_r0 = M2C_FIELD(arg0, s32 *, 0x110);
    if (temp_r0 < 0) {
        goto block_4;
    }
    var_r5 = M2C_FIELD(arg0, u32 *, 0x114);
    var_r31 = temp_r0;
    goto block_5;
block_4:
    return -1U;
block_5:
    temp_r3 = fn_801DF5FC((u32) var_r31, arg1, var_r5);
    lbl_8037EEDC = (u32) var_r31;
    lbl_8037EED8 = temp_r3;
    return temp_r3;
}
