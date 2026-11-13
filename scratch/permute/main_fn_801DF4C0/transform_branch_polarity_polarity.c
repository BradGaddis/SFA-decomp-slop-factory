#include "types.h"


u32 fn_801DF4C0(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r5;
    s32 temp_r6;
    s32 temp_r7;
    s32 var_r6;
    s32 var_r8;
    u32 var_r3;
    u32 var_r4;

    var_r3 = arg0;
    var_r4 = arg1;
    var_r6 = (arg2 & 0xF) + 1;
    goto loop_2;
block_1:
    temp_r0 = M2C_FIELD(var_r4, M2C_UNK *, 0);
    var_r4 += 4;
    M2C_FIELD(var_r3, M2C_UNK *, 0) = temp_r0;
    var_r3 += 4;
loop_2:
    var_r6 -= 1;
    if (!(var_r6 != 0)) {
        return var_r3;
    }
        goto block_1;
        }
        var_r8 = (arg2 >> 4U) + 1;
        goto loop_5;
        block_4:
        M2C_FIELD(var_r3, s32 *, 0) = (s32) M2C_FIELD(var_r4, s32 *, 0);
        M2C_FIELD(var_r3, s32 *, 4) = (s32) M2C_FIELD(var_r4, s32 *, 4);
        M2C_FIELD(var_r3, s32 *, 8) = (s32) M2C_FIELD(var_r4, s32 *, 8);
        M2C_FIELD(var_r3, s32 *, 0xC) = (s32) M2C_FIELD(var_r4, s32 *, 0xC);
        M2C_FIELD(var_r3, s32 *, 0x10) = (s32) M2C_FIELD(var_r4, s32 *, 0x10);
        M2C_FIELD(var_r3, s32 *, 0x14) = (s32) M2C_FIELD(var_r4, s32 *, 0x14);
        M2C_FIELD(var_r3, s32 *, 0x18) = (s32) M2C_FIELD(var_r4, s32 *, 0x18);
        M2C_FIELD(var_r3, s32 *, 0x1C) = (s32) M2C_FIELD(var_r4, s32 *, 0x1C);
        M2C_FIELD(var_r3, s32 *, 0x20) = (s32) M2C_FIELD(var_r4, s32 *, 0x20);
        M2C_FIELD(var_r3, s32 *, 0x24) = (s32) M2C_FIELD(var_r4, s32 *, 0x24);
        M2C_FIELD(var_r3, s32 *, 0x28) = (s32) M2C_FIELD(var_r4, s32 *, 0x28);
        M2C_FIELD(var_r3, s32 *, 0x2C) = (s32) M2C_FIELD(var_r4, s32 *, 0x2C);
        temp_r0_2 = M2C_FIELD(var_r4, s32 *, 0x30);
        temp_r5 = M2C_FIELD(var_r4, s32 *, 0x34);
        temp_r6 = M2C_FIELD(var_r4, s32 *, 0x38);
        temp_r7 = M2C_FIELD(var_r4, s32 *, 0x3C);
        var_r4 += 0x40;
        M2C_FIELD(var_r3, s32 *, 0x30) = temp_r0_2;
        M2C_FIELD(var_r3, s32 *, 0x34) = temp_r5;
        M2C_FIELD(var_r3, s32 *, 0x38) = temp_r6;
        M2C_FIELD(var_r3, s32 *, 0x3C) = temp_r7;
        var_r3 += 0x40;
        loop_5:
        var_r8 -= 1;
        if (var_r8 != 0) {
        goto block_4;
}
