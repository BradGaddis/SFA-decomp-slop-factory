#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern M2C_UNK memset();            /* extern */

void fn_801EAFAC(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    s8 sp24;
    s32 sp20;
    u32 sp1C;
    s8 sp18;
    s32 sp14;
    s32 sp10;
    s32 spC;
    u32 sp8;
    u32 temp_r3;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 temp_ret_3;
    u32 temp_ret_4;
    u32 var_r31;
    u32 var_r4;
    u32 var_r4_2;

    memset(&sp14, 0, 0x40);
    sp18 = 0xD4;
    sp14 = 0x40;
    sp1C = arg0;
    sp20 = M2C_FIELD(arg1, M2C_UNK *, 0);
    sp24 = (s8) arg2;
    temp_ret = TRKGetFreeBuffer(&spC, &sp8);
    var_r4 = (u32) (u64) temp_ret;
    var_r31 = temp_ret;
    if (var_r31 == 0) {
        temp_ret_2 = fn_801E95B0(sp8, (u32) &sp14, 0x40U);
        var_r4 = (u32) (u64) temp_ret_2;
        var_r31 = temp_ret_2;
    }
    if ((s32) var_r31 == 0) {
        M2C_FIELD(arg3, M2C_UNK *, 0) = 0;
        M2C_FIELD(arg1, M2C_UNK *, 0) = -1;
        temp_ret_3 = fn_801EB2C0(sp8, (u32) &sp10, 3U, 3U, 0U);
        var_r4_2 = (u32) (u64) temp_ret_3;
        if (temp_ret_3 == 0) {
            temp_ret_4 = TRKGetBuffer(sp10, (s32) var_r4_2);
            temp_r3 = temp_ret_4;
            var_r4_2 = (u32) (u64) temp_ret_4;
            if (temp_r3 != 0) {
                M2C_FIELD(arg3, M2C_UNK *, 0) = (s32) M2C_FIELD(temp_r3, u8 ***, 0x20);
                M2C_FIELD(arg1, M2C_UNK *, 0) = (s32) M2C_FIELD(temp_r3, u8 ***, 0x28);
            }
        }
        var_r4 = (u32) (u64) TRKReleaseBuffer(sp10, (s32) var_r4_2);
    }
    TRKReleaseBuffer(spC, (s32) var_r4);
}
