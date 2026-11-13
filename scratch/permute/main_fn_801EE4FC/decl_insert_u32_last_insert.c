#include "types.h"


u32 fn_801EE4FC(u32 arg0, u32 arg1, u32 arg2) {
    s32 sp8;
    s32 temp_cr0_eq;
    s32 temp_cr0_lt;
    u8 temp_r0;
    u8 temp_r3;
    u32 b0;

    if (fn_801EE3A0() != 0) {
        goto block_2;
    }
    return 1U;
block_2:
    if (fn_801EAEF4() != 0) {
        goto block_4;
    }
    return 1U;
block_4:
    sp8 = M2C_FIELD(arg2, M2C_UNK *, 0);
    temp_r3 = fn_801ED3F0();
    temp_r0 = temp_r3;
    temp_cr0_eq = (s32) temp_r0 == 1;
    temp_cr0_lt = (s32) temp_r0 < 1;
    M2C_FIELD(arg2, M2C_UNK *, 0) = sp8;
    if (temp_cr0_eq != 0) {
        goto block_12;
    }
    if (temp_cr0_lt == 0) {
        goto block_8;
    }
    if ((s32) temp_r0 >= 0) {
        goto block_10;
    }
    goto block_12;
block_8:
    if ((s32) temp_r0 >= 3) {
        goto block_12;
    }
    goto block_11;
block_10:
    return 0U;
block_11:
    return 2U;
block_12:
    return 1U;
}
