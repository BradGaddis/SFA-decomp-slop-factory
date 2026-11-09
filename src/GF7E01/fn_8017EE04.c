#include "types.h"


u32 fn_8017EE04(u32 arg0, u32 arg1, u32 arg2) {
    M2C_UNK *temp_r0_2;
    M2C_UNK *temp_r3_2;
    M2C_UNK *temp_r3_3;
    M2C_UNK *temp_r5;
    M2C_UNK *var_r4;
    s32 temp_r3;
    u32 temp_r0;

    if ((u32) M2C_FIELD(arg0, u32 *, 0xC) <= (u32) M2C_FIELD(arg0, u32 *, 8)) {
        goto block_2;
    }
    return 0U;
block_2:
    temp_r3 = fn_8017C50C((void *) arg0, (s32) arg1) * 4;
    M2C_FIELD(arg0, u32 *, 0x18) = arg1;
    var_r4 = (int *) (temp_r3 + 0x20 + arg0);
    goto loop_6;
block_3:
    if (arg1 <= temp_r0) {
        goto block_5;
    }
    var_r4 = temp_r3_2;
    goto loop_6;
block_5:
    var_r4 = (int *) ((u32) temp_r3_2 + 4);
loop_6:
    temp_r3_2 = (int *) (*var_r4);
    temp_r0 = M2C_FIELD(temp_r3_2, u32 *, 8);
    if (arg1 != temp_r0) {
        goto block_3;
    }
    temp_r0_2 = (int *) (arg0 + 0x10);
    if (temp_r3_2 == temp_r0_2) {
        goto block_9;
    }
    return 0U;
block_9:
    temp_r5 = M2C_FIELD(arg0, M2C_UNK **, 4);
    temp_r3_3 = M2C_FIELD(temp_r5, M2C_UNK **, 0);
    if (temp_r3_3 != NULL) {
        goto block_11;
    }
    return 0U;
block_11:
    M2C_FIELD(arg0, M2C_UNK **, 4) = temp_r3_3;
    M2C_FIELD(temp_r5, u32 *, 8) = arg1;
    M2C_FIELD(temp_r5, M2C_UNK **, 4) = temp_r0_2;
    M2C_FIELD(temp_r5, M2C_UNK **, 0) = temp_r0_2;
    *var_r4 = (int) temp_r5;
    M2C_FIELD(temp_r5, u32 *, 0xC) = arg2;
    M2C_FIELD(arg0, u32 *, 0xC) = (u32) (M2C_FIELD(arg0, u32 *, 0xC) + 1);
    return 1U;
}
