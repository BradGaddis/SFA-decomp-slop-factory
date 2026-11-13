#include "types.h"


u32 fn_801F3ACC(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    s16 var_r30;
    s32 temp_r4_2;
    s32 var_ctr;
    s32 var_r0;
    s32 var_r5;
    u32 temp_r3;
    u32 temp_r5_2;
    u32 var_r3;
    u8 *var_r4;
    u8 *var_r4_2;
    u8 temp_r0;
    u8 temp_r3_2;
    u8 temp_r3_3;
    u8 temp_r4;
    u8 *temp_r5;

    var_r30 = M2C_FIELD(arg0, s16 *, 2);
    var_r3 = fn_801F3C70(arg1, ((s32)0));
    if ((u8) M2C_FIELD(arg1, u8 *, 5) > 9U) {
        goto block_29;
    }
    if (var_r30 <= 0x24) {
        goto block_3;
    }
    var_r30 = 0x24;
block_3:
    if (var_r30 <= 0) {
        goto block_23;
    }
    if (var_r30 >= (s32) M2C_FIELD(arg1, u8 *, 4)) {
        goto block_23;
    }
    temp_r5 = (unsigned char *) (arg1 + var_r30);
    temp_r0 = M2C_FIELD(temp_r5, u8 *, 5);
    if (temp_r0 <= 5U) {
        goto block_7;
    }
    var_r0 = 1;
    goto block_16;
block_7:
    if ((temp_r0 >= 5U) != 0) {
        goto block_9;
    }
    var_r0 = -1;
    goto block_16;
block_9:
    var_r4 = temp_r5 + 6;
    temp_r3 = arg1 + (M2C_FIELD(arg1, u8 *, 4) + 5);
    var_ctr = temp_r3 - (u32) var_r4;
    if ((u32) var_r4 >= (unsigned int) temp_r3) {
        goto block_13;
    }
loop_10:
    if ((u8) *var_r4 == 0) {
        goto block_12;
    }
    var_r0 = 1;
    goto block_16;
block_12:
    var_r4 += 1;
    var_ctr -= 1;
    if (var_ctr != 0) {
        goto loop_10;
    }
block_13:
    if (!(M2C_FIELD(temp_r5, u8 *, 4) & 1)) {
        goto block_15;
    }
    var_r0 = 1;
    goto block_16;
block_15:
    var_r0 = -1;
block_16:
    M2C_FIELD(arg1, u8 *, 4) = (u8) var_r30;
    if (var_r0 < 0) {
        goto block_23;
    }
    temp_r5_2 = arg1 + 5;
    var_r4_2 = (unsigned char *) (temp_r5_2 + (var_r30 - 1));
loop_18:
    temp_r3_2 = *var_r4_2;
    if (temp_r3_2 >= 9U) {
        goto block_20;
    }
    *var_r4_2 = temp_r3_2 + 1;
    goto block_23;
block_20:
    if ((u32) var_r4_2 != temp_r5_2) {
        goto block_22;
    }
    *var_r4_2 = 1;
    M2C_FIELD(arg1, s16 *, 2) = (s16) (M2C_FIELD(arg1, s16 *, 2) + 1);
    goto block_23;
block_22:
    *var_r4_2 = 0;
    var_r4_2 -= 1;
    goto loop_18;
block_23:
    goto loop_25;
block_24:
    temp_r4 = M2C_FIELD(arg1, u8 *, 4);
    M2C_FIELD(arg1, u8 *, 4) = (u8) (temp_r4 + 1);
    M2C_FIELD(arg1 + (temp_r4 + 5), M2C_UNK *, 0) = 0;
loop_25:
    temp_r3_3 = M2C_FIELD(arg1, u8 *, 4);
    if ((s32) temp_r3_3 < var_r30) {
        goto block_24;
    }
    var_r3 = temp_r3_3 - 1;
    var_r5 = 0;
    M2C_FIELD(arg1, s16 *, 2) = (s16) (M2C_FIELD(arg1, s16 *, 2) - var_r3);
    goto loop_28;
block_27:
    temp_r4_2 = var_r5 + 5;
    var_r5 += 1;
    var_r3 = (u32) M2C_FIELD(arg1 + temp_r4_2, M2C_UNK *, 0);
    M2C_FIELD(arg1 + temp_r4_2, M2C_UNK *, 0) = var_r3 + 0x30;
loop_28:
    if (var_r5 < (s32) M2C_FIELD(arg1, u8 *, 4)) {
        goto block_27;
    }
block_29:
    return var_r3;
}
