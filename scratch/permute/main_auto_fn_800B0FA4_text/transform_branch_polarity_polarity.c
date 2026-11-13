#include "types.h"

extern u32 lbl_80386070;

u32 fn_800B0FA4(u32 arg0) {
    u32 sp8;
    u32 temp_r0;
    u32 temp_r0_2;
    u32 var_r30;
    u32 var_r31;
    u8 *var_r29;

    if ((u32) lbl_80386070 != 0U) {
        goto block_2;
    }
    return 0U;
block_2:
    var_r29 = (unsigned char *) (arg0 + 0x20);
    var_r30 = 0U;
    var_r31 = 0U;
    goto loop_10;
block_3:
    temp_r0 = M2C_FIELD(var_r29, u32 *, 8);
    if (!(temp_r0 == 0)) {
        return 0U;
    }
        goto block_6;
        }
        M2C_FIELD(var_r29, u32 *, 8) = (u32) (temp_r0 + arg0);
        fn_800B0514(M2C_FIELD(var_r29, u32 *, 8), 0U, (u32) &sp8);
        if (sp8 <= var_r30) {
        goto block_6;
        }
        var_r30 = sp8;
        block_6:
        temp_r0_2 = M2C_FIELD(var_r29, u32 *, 0xC);
        if (temp_r0_2 == 0) {
        goto block_9;
        }
        M2C_FIELD(var_r29, u32 *, 0xC) = (u32) (temp_r0_2 + arg0);
        fn_800B0514(M2C_FIELD(var_r29, u32 *, 0xC), 0U, (u32) &sp8);
        if (sp8 <= var_r30) {
        goto block_9;
        }
        var_r30 = sp8;
        block_9:
        var_r31 += 1;
        var_r29 += 0x4C;
        loop_10:
        if (var_r31 < (u32) M2C_FIELD(arg0, M2C_UNK *, 0)) {
        goto block_3;
}
