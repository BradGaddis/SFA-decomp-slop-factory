#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern u32 lbl_80386A7C;

u32 fn_8016B1E8(u32 arg0, u32 arg1) {
    s32 sp14;
    s32 sp10;
    s32 spC;
    s32 sp8;
    s32 temp_r4;
    u32 temp_r3;
    u32 temp_r3_2;
    u8 temp_r4_2;
    u8 temp_r5;
    u8 temp_r6;
    u8 temp_r7_2;
    u8 temp_r8;
    void *temp_r7;

    M2C_FIELD((arg0 + (M2C_FIELD(arg0, u32 *, 0x70) * 4)), s32 *, 0xB4) = (s32) M2C_FIELD(arg0, s32 *, 0);
    temp_r4 = M2C_FIELD(arg0, s32 *, 4);
    M2C_FIELD(arg0, s32 *, 4) = (s32) (temp_r4 + 1);
    M2C_FIELD((arg0 + (M2C_FIELD(arg0, u32 *, 0x70) * 4)), s32 *, 0x104) = temp_r4;
    if ((s32) M2C_FIELD(arg0, s32 *, 8) != 0) {
        M2C_FIELD((arg0 + (M2C_FIELD(arg0, u32 *, 0x70) * 4)), s32 *, 0x154) = 4;
        if ((u32) ((M2C_FIELD(M2C_FIELD(arg0, void **, 0x88), s32 *, 0) & 0x8000000F) + 0x80000000) == 3U) {
            sp8 = 1;
            spC = 0;
            fn_80185370(M2C_FIELD(arg0, u32 *, 0x70), 0xFU, 8U, 0xAU, 0xFU, 0U, 0U, ((u32) M2C_FIELD(M2C_FIELD(arg0, void **, 0x8C), u32 *, 0x10) >> 0x1AU) & 3);
        } else {
            sp8 = 1;
            spC = 0;
            fn_80185370(M2C_FIELD(arg0, u32 *, 0x70), 0xFU, 8U, 0xAU, 0xFU, 0U, 0U, lbl_80386A7C);
        }
        if ((u32) M2C_FIELD(arg0, u32 *, 0xC) != 0U) {
            sp8 = 1;
            spC = 0;
            sp10 = 0;
            sp14 = 0;
            fn_801855BC(M2C_FIELD(arg0, u32 *, 0x70), 7U, 4U, 5U, 7U, 0U, 0U, 0U);
        } else {
            sp8 = 1;
            spC = 0;
            sp10 = 0;
            sp14 = 0;
            fn_801855BC(M2C_FIELD(arg0, u32 *, 0x70), 7U, 7U, 7U, 6U, 0U, 0U, 0U);
        }
    } else {
        M2C_FIELD((arg0 + (M2C_FIELD(arg0, u32 *, 0x70) * 4)), s32 *, 0x154) = 0xFF;
        temp_r3_2 = M2C_FIELD(arg0, u32 *, 0x70);
        if (temp_r3_2 == 0) {
            sp8 = 1;
            spC = 0;
            fn_80185370(temp_r3_2, 0xFU, 0xFU, 0xFU, 8U, 0U, 0U, 0U);
            sp8 = 1;
            spC = 0;
            sp10 = 0;
            sp14 = 0;
            fn_801855BC(M2C_FIELD(arg0, u32 *, 0x70), 7U, 7U, 7U, 4U, 0U, 0U, 0U);
        } else {
            temp_r7 = M2C_FIELD(arg0, void **, 0x88);
            temp_r8 = M2C_FIELD(temp_r7, u8 *, 0x1E);
            if (temp_r8 == 0xFF) {
                sp8 = 1;
                spC = 0;
                fn_80185370(temp_r3_2, 0U, 8U, 9U, 0xFU, 0U, 0U, 0U);
                sp8 = 1;
                spC = 0;
                sp10 = 0;
                sp14 = 0;
                fn_801855BC(M2C_FIELD(arg0, u32 *, 0x70), 7U, 7U, 7U, 0U, 0U, 0U, 0U);
            } else {
                temp_r5 = M2C_FIELD(temp_r7, u8 *, 0x1B);
                temp_r4_2 = M2C_FIELD(temp_r7, u8 *, 0x1A);
                temp_r6 = M2C_FIELD(temp_r7, u8 *, 0x1C);
                temp_r7_2 = M2C_FIELD(temp_r7, u8 *, 0x1D);
                if ((u32) ((temp_r7_2 | (((((temp_r5 << 0x10) & 0xFF0000 & ~0xFF000000) | (temp_r4_2 << 0x18)) & ~0xFF00) | ((temp_r6 << 8) & 0xFF00))) + 0xF0F80000) == 0x10FU) {
                    sp8 = 1;
                    spC = 0;
                    fn_80185370(temp_r3_2, 0xFU, 8U, 0U, 0xFU, 0U, 0U, 0U);
                    sp8 = 1;
                    spC = 0;
                    sp10 = 0;
                    sp14 = 0;
                    fn_801855BC(M2C_FIELD(arg0, u32 *, 0x70), 7U, 7U, 7U, 6U, 0U, 0U, 0U);
                } else {
                    sp8 = 1;
                    spC = 0;
                    fn_80185370(temp_r3_2, (u32) temp_r4_2, (u32) temp_r5, (u32) temp_r6, (u32) temp_r7_2, (u32) temp_r8, 0U, 0U);
                    sp8 = 1;
                    spC = 0;
                    sp10 = 0;
                    sp14 = 0;
                    fn_801855BC(M2C_FIELD(arg0, u32 *, 0x70), 7U, 7U, 7U, 0U, 0U, 0U, 0U);
                }
            }
        }
    }
    ((M2C_UNK (*)(u32)) arg1)(arg0);
    M2C_FIELD(arg0, s32 *, 0) = (s32) (M2C_FIELD(arg0, s32 *, 0) + 1);
    temp_r3 = M2C_FIELD(arg0, u32 *, 0x70);
    M2C_FIELD(arg0, u32 *, 0x70) = (u32) (1 + temp_r3);
    return temp_r3;
}
