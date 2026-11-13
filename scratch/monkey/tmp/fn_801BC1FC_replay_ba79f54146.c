#include "types.h"


u32 fn_801BC1FC(u32 arg0, u32 arg1) {
    s32 spC;
    s32 sp8;
    s32 temp_r31;
    s32 temp_r3;
    s32 temp_r6;
    s32 var_r3;
    u32 temp_r6_2;
    u32 temp_r7;
    u32 temp_r8;
    u8 *temp_r30;

    temp_r30 = (unsigned char *) (arg0 + 0x264);
    var_r3 = arg1 - 1;
    temp_r31 = M2C_FIELD(arg0, s32 *, 0x334);
    M2C_FIELD(arg0, s32 *, 0x334) = (s32) (temp_r31 - var_r3);
    M2C_FIELD(arg0, s32 *, 0x33C) = (s32) (M2C_FIELD(arg0, s32 *, 0x33C) - var_r3);
    goto loop_2;
block_1:
    M2C_FIELD(arg0, s32 *, 0x33C) = (s32) (M2C_FIELD(arg0, s32 *, 0x33C) + M2C_FIELD(arg0, s32 *, 0x1D8));
    var_r3 = M2C_FIELD(arg0, s32 *, 0x338);
    M2C_FIELD(arg0, s32 *, 0x338) = (s32) (var_r3 - 1);
loop_2:
    if ((s32) M2C_FIELD(arg0, s32 *, 0x33C) < 0) {
        goto block_1;
    }
    goto loop_7;
block_4:
    temp_r6 = M2C_FIELD(arg0, s32 *, 0x338);
    temp_r3 = M2C_FIELD(arg0, s32 *, 0x33C);
    temp_r6_2 = temp_r6 * 0x10;
    temp_r8 = temp_r3 * 8;
    temp_r7 = temp_r3 * 0x10;
    sp8 = temp_r8 + (temp_r6 * 8 * M2C_FIELD(temp_r30, s16 *, 0xC));
    spC = temp_r7 + (temp_r6_2 * M2C_FIELD(temp_r30, s16 *, 0xE));
    fn_801BBC70((u32) &sp8, (u32) temp_r30, temp_r30 + 0x10, temp_r6_2, temp_r7, temp_r8, ((s32)0), ((s32)0));
    M2C_FIELD(arg0, s32 *, 0x33C) = (s32) (M2C_FIELD(arg0, s32 *, 0x33C) + 1);
    if ((s32) M2C_FIELD(arg0, s32 *, 0x33C) < (s32) M2C_FIELD(arg0, s32 *, 0x1D8)) {
        goto block_6;
    }
    M2C_FIELD(arg0, s32 *, 0x33C) = 0;
    M2C_FIELD(arg0, s32 *, 0x338) = (s32) (M2C_FIELD(arg0, s32 *, 0x338) + 1);
block_6:
    var_r3 = M2C_FIELD(arg0, s32 *, 0x334);
    M2C_FIELD(arg0, s32 *, 0x334) = (s32) (var_r3 + 1);
loop_7:
    if ((s32) M2C_FIELD(arg0, s32 *, 0x334) < temp_r31) {
        goto block_4;
    }
    return (u32) var_r3;
}
