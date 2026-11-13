#include "types.h"

extern u32 fn_801DF2A4();                       /* extern */

u32 fn_801CE870(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4) {
    s32 sp8;
    s32 var_r0;
    s32 var_r29;
    u32 temp_r3_2;
    u8 temp_r0;
    u8 temp_r3;
    u8 temp_r4;
    u8 temp_r5;
    u8 *var_r28;

    M2C_FIELD(arg4, M2C_UNK *, 0) = 0U;
    if ((s32) arg1 == 2) {
        goto block_2;
    }
    return 0U;
block_2:
    var_r28 = (unsigned char *) (arg2 - 6);
    temp_r5 = M2C_FIELD(arg2, u8 *, -6);
    temp_r4 = M2C_FIELD(var_r28, u8 *, 1);
    var_r29 = arg3 + 6;
    if ((s32) ((((((temp_r4 & ~0xFF00) | ((temp_r5 << 8) & 0xFF00)) << 8) | M2C_FIELD(var_r28, u8 *, 2)) << 8) | M2C_FIELD(var_r28, u8 *, 3)) == 0x1BF) {
        goto block_5;
    }
    temp_r0 = M2C_FIELD(var_r28, u8 *, -2);
    var_r29 += 2;
    temp_r3 = M2C_FIELD(var_r28, u8 *, -1);
    var_r28 -= 2;
    if ((s32) ((((((temp_r3 & ~0xFF00) | ((temp_r0 << 8) & 0xFF00)) << 8) | temp_r5) << 8) | temp_r4) == 0x1BF) {
        goto block_5;
    }
    return 0U;
block_5:
    temp_r3_2 = fn_801DF2A4(var_r28 - 0xC, var_r29 + 0xC);
    if (!(temp_r3_2 != 0)) {
        return 0U;
    }
        goto block_7;
        }
        var_r0 = 0;
        goto block_10;
        block_7:
        if (fn_801DF00C(temp_r3_2, (u32) &sp8) != 0) {
        goto block_9;
        }
        sp8 = 0;
        block_9:
        fn_801DF278((void *) temp_r3_2);
        var_r0 = sp8;
        block_10:
        if (var_r0 != 0) {
        goto block_12;
block_12:
    M2C_FIELD(arg4, M2C_UNK *, 0) = fn_801CE72C((s32) arg0, (s32) (var_r28 - 0xC), var_r29 + 0xC);
    return 1U;
}
