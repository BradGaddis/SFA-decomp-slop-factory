#include "types.h"

extern M2C_UNK memset();            /* extern */

u32 fn_801EB4A0(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5) {
    u16 sp20;
    u32 sp1C;
    s8 sp18;
    s32 sp14;
    s32 sp10;
    s32 spC;
    u32 sp8;
    s32 temp_ret_6;
    s32 var_r0_2;
    s32 var_r0_3;
    s32 var_r21;
    s32 var_r29;
    s8 var_r0;
    u16 temp_r0;
    u16 temp_r19;
    u16 var_r31;
    u16 var_r3;
    u32 temp_r3;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 temp_ret_3;
    u32 temp_ret_4;
    u32 temp_ret_5;
    u32 var_r22;
    u32 var_r30;
    u32 var_r4;
    u8 temp_r20;
    u32 var_r4_2;

    u32 saved_reg_r22;
    var_r22 = saved_reg_r22;
    if (arg1 == 0) {
        goto block_2;
    }
    if ((u32) M2C_FIELD(arg2, M2C_UNK *, 0) != 0U) {
        goto block_3;
    }
block_2:
    return 2U;
block_3:
    var_r29 = 0;
    M2C_FIELD(arg3, M2C_UNK *, 0) = 0;
    var_r30 = 0U;
    var_r21 = 0;
    goto loop_30;
block_4:
    memset(&sp14, 0, 0x40);
    var_r3 = 0x800;
    temp_r0 = M2C_FIELD(arg2, M2C_UNK *, 0) - var_r30;
    if (temp_r0 > 0x800U) {
        goto block_6;
    }
    var_r3 = temp_r0;
block_6:
    var_r31 = var_r3;
    var_r0 = 0xD0;
    if ((s32) arg5 == 0) {
        goto block_8;
    }
    var_r0 = 0xD1;
block_8:
    sp18 = var_r0;
    var_r0_2 = 0x40;
    if ((s32) arg5 != 0) {
        goto block_10;
    }
    var_r0_2 = var_r31 + 0x40;
block_10:
    sp14 = var_r0_2;
    sp1C = arg0;
    sp20 = var_r31;
    TRKGetFreeBuffer(&spC, &sp8);
    temp_ret = fn_801E95B0(sp8, (u32) &sp14, 0x40U);
    var_r4 = (u32) (u64) temp_ret;
    var_r21 = temp_ret;
    if ((s32) arg5 != 0) {
        goto block_13;
    }
    if (var_r21 != 0) {
        goto block_13;
    }
    temp_ret_2 = fn_801E95B0(sp8, arg1 + var_r30, (u32) var_r31);
    var_r4 = (u32) (u64) temp_ret_2;
    var_r21 = temp_ret_2;
block_13:
    if (var_r21 != 0) {
        goto block_29;
    }
    if ((s32) arg4 == 0) {
        goto block_28;
    }
    var_r0_3 = 0;
    if ((s32) arg5 == 0) {
        goto block_18;
    }
    if (arg0 != 0) {
        goto block_18;
    }
    var_r0_3 = 1;
block_18:
    temp_ret_3 = fn_801EB2C0(sp8, (u32) &sp10, 5U, 3U, !var_r0_3);
    var_r4_2 = (u32) (u64) temp_ret_3;
    var_r21 = temp_ret_3;
    if (var_r21 != 0) {
        goto block_20;
    }
    temp_ret_4 = TRKGetBuffer(sp10, (s32) var_r4_2);
    temp_r3 = temp_ret_4;
    var_r4_2 = (u32) (u64) temp_ret_4;
    var_r22 = temp_r3;
block_20:
    temp_r19 = M2C_FIELD(var_r22, u16 *, 0x24);
    temp_r20 = (u8) M2C_FIELD(var_r22, s32 *, 0x20);
    if ((s32) arg5 == 0) {
        goto block_25;
    }
    if (var_r21 != 0) {
        goto block_25;
    }
    if ((temp_r19 > var_r31) != 0) {
        goto block_25;
    }
    TRKSetBufferPosition((s32) var_r22, 0x40);
    /* add `extern f32 fn_801E9334(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_ret_5 = fn_801E9334((s32) var_r22, arg1 + var_r30, (s32) temp_r19);
    var_r4_2 = (u32) (u64) temp_ret_5;
    var_r21 = temp_ret_5;
    if (var_r21 != 0x302) {
        goto block_25;
    }
    var_r21 = 0;
block_25:
    if (temp_r19 == var_r31) {
        goto block_27;
    }
    var_r31 = temp_r19;
    var_r29 = 1;
block_27:
    M2C_FIELD(arg3, M2C_UNK *, 0) = (s32) temp_r20;
    var_r4 = (u32) (u64) TRKReleaseBuffer(sp10, (s32) var_r4_2);
    goto block_29;
block_28:
    temp_ret_6 = TRKMessageSend((void *) sp8);
    var_r4 = (u32) (u64) temp_ret_6;
    var_r21 = temp_ret_6;
block_29:
    TRKReleaseBuffer(spC, (s32) var_r4);
    var_r30 += var_r31;
loop_30:
    if (var_r29 != 0) {
        goto block_34;
    }
    if (var_r30 >= (u32) M2C_FIELD(arg2, M2C_UNK *, 0)) {
        goto block_34;
    }
    if (var_r21 != 0) {
        goto block_34;
    }
    if ((s32) M2C_FIELD(arg3, M2C_UNK *, 0) == 0) {
        goto block_4;
    }
block_34:
    M2C_FIELD(arg2, M2C_UNK *, 0) = var_r30;
    return (u32) var_r21;
}
