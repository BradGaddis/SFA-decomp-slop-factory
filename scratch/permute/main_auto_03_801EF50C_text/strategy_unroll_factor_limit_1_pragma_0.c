#pragma ppc_unroll_factor_limit 1
#include "types.h"


u32 fn_801EF50C(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    s32 var_r4;
    u32 var_r6;
    u32 var_r3;
    u8 *var_r3_2;
    u8 *var_r6_2;
    u8 *var_r6_3;
    u8 temp_r0;
    u8 temp_r0_2;
    u8 temp_r0_3;
    u8 temp_r0_4;
    u8 temp_r0_5;
    u8 temp_r0_6;
    u8 temp_r0_7;
    u8 temp_r0_8;
    u8 temp_r4;
    u8 temp_r5;
    u8 temp_r7;
    u32 b0;

    var_r3 = arg0;
    var_r6 = arg1;
    M2C_FIELD(arg2, M2C_UNK *, 0) = 0;
    if (var_r6 != 0) {
        goto block_2;
    }
    return 1U;
block_2:
    if ((s32) M2C_FIELD(arg1, u8 *, 0) != 0x50) {
        goto block_12;
    }
    var_r6_2 = (unsigned char *) (var_r6 + 1);
    if ((s32) M2C_FIELD(var_r6, u8 *, 1) != 0x43) {
        goto block_5;
    }
    var_r6_2 += 1;
block_5:
    if ((s32) var_r6_2[0] != 0x56) {
        goto block_7;
    }
    var_r6_2 += 1;
block_7:
    if ((s32) *var_r6_2 != 0x76) {
        goto block_11;
    }
    temp_r0 = M2C_FIELD(var_r3, M2C_UNK *, 0);
    if ((s8) temp_r0 == 0x50) {
        goto block_10;
    }
    if ((s8) temp_r0 != 0x2A) {
        goto block_11;
    }
block_10:
    return 1U;
block_11:
    var_r6 = arg1;
block_12:
    temp_r0_2 = M2C_FIELD(var_r3, M2C_UNK *, 0);
    if ((s8) temp_r0_2 == 0x2A) {
        goto block_16;
    }
    if ((s8) temp_r0_2 >= 0x2A) {
        goto loop_41;
    }
    if ((s8) temp_r0_2 == 0x21) {
        goto block_16;
    }
    goto loop_41;
block_16:
    var_r3_2 = (unsigned char *) (var_r3 + 1);
    var_r6_3 = (unsigned char *) (var_r6 + 1);
    if ((s8) M2C_FIELD(var_r3, M2C_UNK *, 0) == (s8) M2C_FIELD(var_r6, u8 ***, 0)) {
        goto loop_18;
    }
    return 0U;
loop_18:
    temp_r0_3 = *var_r6_3;
    var_r6_3 += 1;
    temp_r7 = *var_r3_2;
    if ((s8) temp_r7 != (s8) temp_r0_3) {
        goto block_29;
    }
    var_r3_2 += 1;
    if ((s8) temp_r7 != 0x21) {
        goto loop_18;
    }
    var_r4 = 0;
    goto loop_22;
block_21:
    temp_r0_4 = *var_r3_2;
    var_r3_2 += 1;
    var_r4 = (s8) temp_r0_4 + ((var_r4 * 0xA) - 0x30);
loop_22:
    if ((s32) *var_r3_2 != 0x21) {
        goto block_21;
    }
    M2C_FIELD(arg2, M2C_UNK *, 0) = var_r4;
    return 1U;
loop_24:
    temp_r0_5 = *var_r3_2;
    var_r3_2 += 1;
    if ((s32) temp_r0_5 != 0x21) {
        goto loop_24;
    }
loop_25:
    temp_r0_6 = *var_r3_2;
    var_r3_2 += 1;
    if ((s32) temp_r0_6 != 0x21) {
        goto loop_25;
    }
    if ((s8) *var_r3_2 != 0) {
        goto block_28;
    }
    return 0U;
block_28:
    var_r6_3 = (unsigned char *) (arg1 + 1);
    goto loop_18;
block_29:
    temp_r0_7 = M2C_FIELD(var_r6, u8 *, 1);
    var_r6 += 1;
    var_r3 += 1;
    if ((s32) temp_r0_7 != 0x43) {
        goto block_33;
    }
    if ((s32) M2C_FIELD(var_r3, M2C_UNK *, 0) != 0x43) {
        goto block_32;
    }
    var_r3 += 1;
block_32:
    var_r6 += 1;
block_33:
    temp_r0_8 = M2C_FIELD(var_r3, M2C_UNK *, 0);
    if ((s8) temp_r0_8 != 0x43) {
        goto block_35;
    }
    return 0U;
block_35:
    if ((s32) M2C_FIELD(var_r6, M2C_UNK *, 0) != 0x56) {
        goto block_39;
    }
    if ((s8) temp_r0_8 != 0x56) {
        goto block_38;
    }
    var_r3 += 1;
block_38:
    var_r6 += 1;
block_39:
    if ((s32) M2C_FIELD(var_r3, M2C_UNK *, 0) != 0x56) {
        goto loop_41;
    }
    return 0U;
loop_41:
    temp_r4 = M2C_FIELD(var_r3, M2C_UNK *, 0);
    if ((s8) temp_r4 == 0x50) {
        goto block_43;
    }
    if ((s8) temp_r4 != 0x52) {
        goto loop_48;
    }
block_43:
    if ((s8) temp_r4 == (s8) M2C_FIELD(var_r6, u8 *, 0)) {
        goto loop_24;
    }
    goto loop_48;
block_45:
    if ((s8) temp_r5 != 0) {
        goto block_47;
    }
    return 1U;
block_47:
    var_r3 += 1;
    var_r6 += 1;
loop_48:
    temp_r5 = M2C_FIELD(var_r3, M2C_UNK *, 0);
    if ((s8) temp_r5 == (s8) M2C_FIELD(var_r6, M2C_UNK *, 0)) {
        goto block_45;
    }
    return 0U;
}
