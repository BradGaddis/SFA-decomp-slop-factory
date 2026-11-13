#pragma ppc_unroll_factor_limit 1
#include "types.h"


void fn_8016B914(u32 arg0, u32 arg1) {
    u8 sp1F;
    s32 sp8;
    s32 sp14;
    s32 sp10;
    s32 spC;
    s32 sp18;
    s32 temp_r6;
    u32 temp_r3;
    u8 *temp_r7;

    u8 *sp1C;
    temp_r7 = M2C_FIELD(arg0, void **, 0x90);
    M2C_FIELD(arg0, s32 *, 0x88) = (s32) (temp_r7 + 0x100);
    if ((u8) M2C_FIELD(temp_r7, u8 *, 0x13) >= 0xFFU) {
        fn_8016BC3C((void *) arg0, (s32) arg1);
        return;
    }
    M2C_FIELD((arg0 + (M2C_FIELD(arg0, u32 *, 0x70) * 4)), s32 *, 0xB4) = (s32) M2C_FIELD(arg0, s32 *, 0);
    temp_r6 = M2C_FIELD(arg0, s32 *, 4);
    M2C_FIELD(arg0, s32 *, 4) = (s32) (1 + temp_r6);
    M2C_FIELD((arg0 + (M2C_FIELD(arg0, u32 *, 0x70) * 4)), s32 *, 0x104) = temp_r6;
    M2C_FIELD((arg0 + (M2C_FIELD(arg0, u32 *, 0x70) * 4)), s32 *, 0x154) = 0xFF;
    M2C_FIELD((arg0 + (M2C_FIELD(arg0, u32 *, 0x70) * 4)), s32 *, 0x194) = (s32) (*M2C_FIELD(arg0, u32 **, 0x84) + 0x1C);
    sp1F = M2C_FIELD(temp_r7, u8 *, 0x13);
    sp18 = (s32) sp1C;
    fn_80185B24(*M2C_FIELD(arg0, u32 **, 0x84));
    if ((u32) M2C_FIELD(arg0, u32 *, 0x7C) == 3U) {
        sp8 = 1;
        spC = 3;
        fn_80185370(M2C_FIELD(arg0, u32 *, 0x70), 0xFU, 8U, 0xCU, 0xFU, 0U, 0U, 0U);
        sp8 = 1;
        spC = 0;
        sp10 = 0;
        sp14 = 0;
        fn_801855BC(M2C_FIELD(arg0, u32 *, 0x70), 7U, 4U, 6U, 7U, 0U, 0U, 0U);
    } else {
        temp_r3 = M2C_FIELD(arg0, u32 *, 0x70);
        if (temp_r3 == 0) {
            sp8 = 1;
            spC = 3;
            fn_80185370(temp_r3, 0xFU, 8U, 0xCU, 0xFU, 0U, 0U, 0U);
            sp8 = 1;
            spC = 0;
            sp10 = 0;
            sp14 = 0;
            fn_801855BC(M2C_FIELD(arg0, u32 *, 0x70), 7U, 4U, 6U, 7U, 0U, 0U, 0U);
        } else {
            sp8 = 1;
            spC = 3;
            fn_80185370(temp_r3, 0xFU, 8U, 0xCU, 0xFU, 0U, 0U, 0U);
            sp8 = 1;
            spC = 3;
            sp10 = 0;
            sp14 = 0;
            fn_801855BC(M2C_FIELD(arg0, u32 *, 0x70), 7U, 4U, 6U, 7U, 0U, 0U, 0U);
        }
    }
    ((M2C_UNK (*)(u32)) arg1)(arg0);
    M2C_FIELD(arg0, s32 *, 0) = (s32) (M2C_FIELD(arg0, s32 *, 0) + 1);
    M2C_FIELD(arg0, u32 *, 0x70) = (u32) (M2C_FIELD(arg0, u32 *, 0x70) + 1);
    M2C_FIELD((arg0 + (M2C_FIELD(arg0, u32 *, 0x70) * 4)), s32 *, 0xB4) = 0xFF;
    M2C_FIELD((arg0 + (M2C_FIELD(arg0, u32 *, 0x70) * 4)), s32 *, 0x104) = 0xFF;
    M2C_FIELD((arg0 + (M2C_FIELD(arg0, u32 *, 0x70) * 4)), s32 *, 0x154) = 0xFF;
    sp8 = 1;
    spC = 0;
    fn_80185370(M2C_FIELD(arg0, u32 *, 0x70), 0U, 6U, 7U, 0xFU, 0U, 0U, 0U);
    sp8 = 1;
    spC = 0;
    sp10 = 0;
    sp14 = 0;
    fn_801855BC(M2C_FIELD(arg0, u32 *, 0x70), 7U, 7U, 7U, 0U, 0U, 0U, 0U);
    ((M2C_UNK (*)(u32)) arg1)(arg0);
    M2C_FIELD(arg0, u32 *, 0x70) = (u32) (M2C_FIELD(arg0, u32 *, 0x70) + 1);
}
