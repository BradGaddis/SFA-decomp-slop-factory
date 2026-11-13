#pragma ppc_unroll_factor_limit 1
#include "types.h"


u32 fn_801FA700(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    u16 s0;
    u32 temp_r0;
    u32 temp_r0_2;
    u32 temp_r0_3;
    u32 temp_r0_4;
    u32 temp_r0_5;
    u32 temp_r6;
    u32 var_ctr;
    u32 var_r3;
    u32 var_r4;
    u32 var_r7;
    u32 var_r8;
    u8 temp_r0_6;
    u8 temp_r0_7;
    u8 temp_r5;
    u8 var_r5;
    u8 temp_r5_2;
    u32 b0;

    var_r3 = arg0;
    var_r4 = arg1;
    var_r5 = M2C_FIELD(var_r3, M2C_UNK *, 0);
    temp_r0 = var_r5 - M2C_FIELD(var_r4, M2C_UNK *, 0);
    if (temp_r0 == 0) {
        goto block_2;
    }
    return temp_r0;
block_2:
    temp_r6 = var_r3 & 3;
    if ((u32) (var_r4 & 3) != temp_r6) {
        goto block_21;
    }
    if (!temp_r6) {
        goto block_13;
    }
    if (var_r5 != 0) {
        goto block_6;
    }
    return 0U;
block_6:
    temp_r0_5 = 3 - temp_r6;
    var_ctr = temp_r0_5;
    if (temp_r0_5 == 0U) {
        goto block_12;
    }
loop_7:
    temp_r5 = M2C_FIELD(var_r3, u8 *, 1);
    var_r3 += 1;
    temp_r0_6 = M2C_FIELD(var_r4, u8 *, 1);
    var_r4 += 1;
    temp_r0_2 = temp_r5 - temp_r0_6;
    if (!temp_r0_2) {
        goto block_9;
    }
    return temp_r0_2;
block_9:
    if (temp_r5 != 0) {
        goto block_11;
    }
    return 0U;
block_11:
    var_ctr -= 1;
    if (var_ctr != 0U) {
        goto loop_7;
    }
block_12:
    var_r3 += 1;
    var_r4 += 1;
block_13:
    var_r7 = M2C_FIELD(var_r3, M2C_UNK *, 0);
    var_r8 = M2C_FIELD(var_r4, M2C_UNK *, 0);
    if ((var_r7 + 0xFEFEFEFF) & 0x80808080) {
        goto block_19;
    }
    goto loop_16;
block_15:
    var_r7 = M2C_FIELD(var_r3, u32 *, 4);
    var_r3 += 4;
    var_r8 = M2C_FIELD(var_r4, u32 *, 4);
    var_r4 += 4;
    if ((var_r7 + 0xFEFEFEFF) & 0x80808080) {
        goto block_19;
    }
loop_16:
    if (var_r7 == var_r8) {
        goto block_15;
    }
    if ((var_r8 >= var_r7) != 0) {
        goto block_28;
    }
    return 1U;
block_19:
    var_r5 = M2C_FIELD(var_r3, M2C_UNK *, 0);
    temp_r0_3 = var_r5 - M2C_FIELD(var_r4, M2C_UNK *, 0);
    if (temp_r0_3 == 0) {
        goto block_21;
    }
    return temp_r0_3;
block_21:
    if (var_r5 != 0) {
        goto loop_23;
    }
    return 0U;
loop_23:
    temp_r5_2 = M2C_FIELD(var_r3, u8 *, 1);
    var_r3 += 1;
    temp_r0_7 = M2C_FIELD(var_r4, u8 *, 1);
    var_r4 += 1;
    temp_r0_4 = temp_r5_2 - temp_r0_7;
    if (temp_r0_4 == 0) {
        goto block_25;
    }
    return temp_r0_4;
block_25:
    if (temp_r5_2 != 0) {
        goto loop_23;
    }
    return 0U;
block_28:
    return -1U;
}
