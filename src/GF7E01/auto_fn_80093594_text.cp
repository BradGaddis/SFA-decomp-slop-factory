#include "types.h"


extern "C" {
M2C_UNK fn_800134B4(s32, void *, s32);           /* extern */
M2C_UNK fn_800139B8(void *, s32, M2C_UNK, s32);  /* extern */
M2C_UNK fn_8001475C(s32, void *);                /* extern */

s32 fn_80093594(s32 arg0, s32 arg1, s32 arg2, u8 *arg3) {
    u8 sp8[0x30];
    s32 var_r28;
    s32 var_r29;
    s32 var_r30;
    u8 *var_r31;
    u8 temp_r0;

    var_r31 = arg3;
    var_r30 = arg2;
    var_r29 = arg1;
    var_r28 = arg0;
    goto loop_5;
block_1:
    fn_800139B8(&sp8, var_r29, 0, var_r30);
    temp_r0 = *var_r31;
    if ((s8) temp_r0 < 0) {
        goto block_3;
    }
    fn_800134B4(var_r28, &sp8, arg0 + ((s8) temp_r0 * 0x30));
    goto block_4;
block_3:
    fn_8001475C(var_r28, &sp8);
block_4:
    var_r30 += 0xC;
    var_r29 += 6;
    var_r28 += 0x30;
    var_r31 += 1;
loop_5:
    if ((s8) *var_r31 != -2) {
        goto block_1;
    }
    return 0;
}
}
