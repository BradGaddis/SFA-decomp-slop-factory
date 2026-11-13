#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern u64 memset();                /* extern */

u32 fn_801EB1A4(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    s16 sp20;
    s8 sp1C;
    s8 sp18;
    s32 sp14;
    s32 sp10;
    s32 spC;
    u32 sp8;
    s32 temp_r0;
    s32 temp_r3_2;
    u32 temp_r3;
    u32 temp_r3_3;
    u32 temp_r4;
    u32 temp_r4_2;
    u32 temp_r4_3;
    u32 temp_r4_4;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 temp_ret_3;
    u32 temp_ret_4;
    u32 temp_ret_5;
    s32 phi_r31;
    void *phi_r30;
    s32 phi_r4;
    s32 phi_r4_2;
    u32 phi_r31_2;

    u32 saved_reg_r30;
    temp_r4 = (u32) memset(&sp14, 0, 0x40);
    M2C_FIELD(arg2, M2C_UNK *, 0) = 0;
    sp18 = 0xD2;
    temp_ret = strlen((s32) arg0, (s32) temp_r4);
    temp_r4_2 = (u32) (u64) temp_ret;
    temp_r0 = temp_ret + 0x41;
    sp1C = (s8) arg1;
    sp14 = temp_r0;
    sp20 = strlen((s32) arg0, (s32) temp_r4_2) + 1;
    TRKGetFreeBuffer(&spC, &sp8);
    temp_ret_2 = fn_801E95B0(sp8, (u32) &sp14, 0x40U);
    temp_r3 = temp_ret_2;
    temp_r4_3 = (u32) (u64) temp_ret_2;
    phi_r31 = (s32) temp_r3;
    phi_r30 = (void *) (saved_reg_r30);
    phi_r4_2 = (s32) temp_r4_3;
    phi_r31_2 = temp_r3;
    if (temp_r3 == 0) {
        temp_ret_3 = fn_801E95B0(sp8, arg0, strlen((s32) arg0, (s32) temp_r4_3) + 1);
        temp_r3_2 = temp_ret_3;
        phi_r31 = temp_r3_2;
        phi_r4_2 = (s32) (u32) (u64) temp_ret_3;
        phi_r31_2 = (u32) temp_r3_2;
    }
    if (phi_r31 == 0) {
        M2C_FIELD(arg3, M2C_UNK *, 0) = 0;
        temp_ret_4 = fn_801EB2C0(sp8, (u32) &sp10, 7U, 3U, 0U);
        temp_r3_3 = temp_ret_4;
        temp_r4_4 = (u32) (u64) temp_ret_4;
        phi_r4 = (s32) temp_r4_4;
        phi_r31_2 = temp_r3_3;
        if (temp_r3_3 == 0) {
            temp_ret_5 = TRKGetBuffer(sp10, (s32) temp_r4_4);
            phi_r30 = (void *) (temp_ret_5);
            phi_r4 = (s32) (u32) (u64) temp_ret_5;
        }
        M2C_FIELD(arg3, M2C_UNK *, 0) = (s32) M2C_FIELD(phi_r30, u8 ***, 0x20);
        M2C_FIELD(arg2, M2C_UNK *, 0) = (s32) M2C_FIELD(phi_r30, u8 ***, 0x18);
        phi_r4_2 = (s32) (u32) (u64) TRKReleaseBuffer(sp10, phi_r4);
    }
    TRKReleaseBuffer(spC, phi_r4_2);
    return phi_r31_2;
}
