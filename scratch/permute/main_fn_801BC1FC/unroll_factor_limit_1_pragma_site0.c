#pragma ppc_unroll_factor_limit 1
#include "types.h"


void fn_801BC1FC(u32 arg0, u32 arg1) {
    s32 spC;
    s32 sp8;
    s32 temp_r31;
    s32 temp_r3_2;
    s32 temp_r3;
    s32 temp_r6;
    u32 temp_r6_2;
    u32 temp_r7;
    u8 *temp_r30;
    u32 temp_r8;

    temp_r30 = (unsigned char *) (arg0 + 0x264);
    temp_r3 = arg1 - 1;
    temp_r31 = M2C_FIELD(arg0, s32 *, 0x334);
    M2C_FIELD(arg0, s32 *, 0x334) = (s32) (temp_r31 - temp_r3);
    M2C_FIELD(arg0, s32 *, 0x33C) = (s32) (M2C_FIELD(arg0, s32 *, 0x33C) - temp_r3);
loop_2:
    if ((s32) M2C_FIELD(arg0, s32 *, 0x33C) < 0) {
        M2C_FIELD(arg0, s32 *, 0x33C) = (s32) (M2C_FIELD(arg0, s32 *, 0x33C) + M2C_FIELD(arg0, s32 *, 0x1D8));
        M2C_FIELD(arg0, s32 *, 0x338) = (s32) (M2C_FIELD(arg0, s32 *, 0x338) - 1);
        goto loop_2;
    }
loop_7:
    if ((s32) M2C_FIELD(arg0, s32 *, 0x334) < temp_r31) {
        temp_r6 = M2C_FIELD(arg0, s32 *, 0x338);
        temp_r3_2 = M2C_FIELD(arg0, s32 *, 0x33C);
        temp_r6_2 = temp_r6 * 0x10;
        temp_r8 = temp_r3_2 * 8;
        temp_r7 = temp_r3_2 * 0x10;
        sp8 = temp_r8 + (temp_r6 * 8 * M2C_FIELD(temp_r30, s16 *, 0xC));
        spC = temp_r7 + (temp_r6_2 * M2C_FIELD(temp_r30, s16 *, 0xE));
        fn_801BBC70((u32) &sp8, (u32) temp_r30, temp_r30 + 0x10, temp_r6_2, temp_r7, temp_r8, ((s32)0), ((s32)0));
        M2C_FIELD(arg0, s32 *, 0x33C) = (s32) (M2C_FIELD(arg0, s32 *, 0x33C) + 1);
        if ((s32) M2C_FIELD(arg0, s32 *, 0x33C) >= (s32) M2C_FIELD(arg0, s32 *, 0x1D8)) {
            M2C_FIELD(arg0, s32 *, 0x33C) = 0;
            M2C_FIELD(arg0, s32 *, 0x338) = (s32) (M2C_FIELD(arg0, s32 *, 0x338) + 1);
        }
        M2C_FIELD(arg0, s32 *, 0x334) = (s32) (M2C_FIELD(arg0, s32 *, 0x334) + 1);
        goto loop_7;
    }
}
