#include "types.h"


u32 fn_801D66D8(u32 arg0, u32 arg1) {
    u16 s0;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r0_4;
    s32 temp_r3;
    s32 temp_r3_2;
    s32 temp_r3_3;
    s32 temp_r4;
    s32 var_r0;
    s32 var_r0_2;
    s32 var_r0_3;
    s32 var_r3;

    var_r3 = 0;
    if ((s32) arg1 == 1) {
        goto block_12;
    }
    if ((s32) arg1 >= 1) {
        goto block_4;
    }
    if ((s32) arg1 >= 0) {
        goto block_19;
    }
    return 0U;
block_4:
    if ((s32) arg1 >= 3) {
        goto block_26;
    }
    if ((s32) M2C_FIELD(arg0, s32 *, 0x48) != 4) {
        goto block_26;
    }
    temp_r0 = M2C_FIELD(arg0, s32 *, 0x4C);
    if (temp_r0 == 3) {
        goto block_9;
    }
    if (temp_r0 == 4) {
        goto block_9;
    }
    var_r0 = 0;
    goto block_11;
block_9:
    fn_801D9DC4((void *) arg0, 2);
    temp_r3 = fn_801DB198((void *) arg0, 7, 8, 2, 0);
    var_r0 = 0;
    if (temp_r3 == 0) {
        goto block_11;
    }
    var_r0 = temp_r3;
block_11:
    return (u32) var_r0;
block_12:
    temp_r4 = M2C_FIELD(arg0, s32 *, 0x54);
    M2C_FIELD(arg0, s32 *, 0x54) = (s32) (temp_r4 + 1);
    if (temp_r4 != 0) {
        goto block_26;
    }
    temp_r0_2 = M2C_FIELD(arg0, s32 *, 0x4C);
    if (temp_r0_2 == 3) {
        goto block_16;
    }
    if (temp_r0_2 == 4) {
        goto block_16;
    }
    var_r0_2 = 0;
    goto block_18;
block_16:
    fn_801D9DC4((void *) arg0, 1);
    temp_r3_2 = fn_801DB198((void *) arg0, 7, 8, 1, 0);
    var_r0_2 = 0;
    if (temp_r3_2 == 0) {
        goto block_18;
    }
    var_r0_2 = temp_r3_2;
block_18:
    return (u32) var_r0_2;
block_19:
    temp_r0_3 = M2C_FIELD(arg0, s32 *, 0x54) - 1;
    M2C_FIELD(arg0, s32 *, 0x54) = temp_r0_3;
    if (temp_r0_3 != 0) {
        goto block_26;
    }
    temp_r0_4 = M2C_FIELD(arg0, s32 *, 0x4C);
    if (temp_r0_4 == 3) {
        goto block_23;
    }
    if (temp_r0_4 == 4) {
        goto block_23;
    }
    var_r0_3 = 0;
    goto block_25;
block_23:
    fn_801D9DC4((void *) arg0, 0);
    temp_r3_3 = fn_801DB198((void *) arg0, 7, 8, 0, 0);
    var_r0_3 = 0;
    if (temp_r3_3 == 0) {
        goto block_25;
    }
    var_r0_3 = temp_r3_3;
block_25:
    var_r3 = var_r0_3;
block_26:
    return (u32) var_r3;
}
