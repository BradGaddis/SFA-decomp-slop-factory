#pragma ppc_unroll_factor_limit 1
#include "types.h"


void fn_801AB8C8(u32 arg0, u32 arg1, u32 arg2) {
    s16 sp14;
    s16 sp12;
    s16 sp10;
    s16 spE;
    s16 spC;
    u16 spA;
    u16 sp8;
    s32 temp_r5;
    s32 var_r27;
    u32 var_r31;

    if (arg0 == 0) {
        goto block_13;
    }
    temp_r5 = arg1 * 0x464;
    M2C_FIELD(arg0, u32 *, 0x24) = arg1;
    var_r31 = arg0;
    var_r27 = 0;
    goto loop_12;
block_2:
    fn_801AB718();
    if ((void *) M2C_FIELD(var_r31, void **, 8) == NULL) {
        goto block_11;
    }
    if ((s16) M2C_FIELD(arg0, s16 *, 0xA0) != 1) {
        goto block_9;
    }
    if ((s32) arg1 != 0x7D00) {
        goto block_8;
    }
    if ((s16) M2C_FIELD(arg0, s16 *, 0xA2) != 0) {
        goto block_8;
    }
    if (arg0 == 0) {
        goto block_8;
    }
    M2C_FIELD(arg0, s32 *, 0xA4) = 0;
    M2C_FIELD(arg0, s16 *, 0xA2) = 1;
block_8:
    spA = (((temp_r5 + 0x464) / 1125) << 8) / 125;
    sp8 = ((temp_r5 + 0x464) / 1125) / 32000;
    goto block_10;
block_9:
    sp8 = arg1 / 32000;
    spA = (arg1 << 8) / 125;
block_10:
    spC = 0;
    spE = 0;
    sp10 = 0;
    sp12 = 0;
    sp14 = 0;
    fn_80148814(M2C_FIELD(var_r31, void **, 8), M2C_FIELD(arg0, s32 *, 0xA4));
    fn_80148B34((u32) M2C_FIELD(var_r31, void **, 8), (u32) &sp8);
block_11:
    fn_801AB6F8();
    var_r31 += 4;
    var_r27 += 1;
loop_12:
    if (var_r27 < (s8) M2C_FIELD(arg0, u8 *, 2)) {
        goto block_2;
    }
block_13:
    return;
}