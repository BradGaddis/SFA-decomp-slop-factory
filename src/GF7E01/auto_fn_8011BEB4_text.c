#include "types.h"

u32 fn_8011BEB4(u32 arg0) {
    s32 temp_r0;
    u32 var_r31;
    u32 temp_r30;
    s32 var_r29;
    u32 var_r3;

    temp_r30 = var_r3;
    var_r3 = arg0;
    temp_r0 = M2C_FIELD(var_r3, s32 *, 0x34);
    if (temp_r0 < 0) {
        goto block_2;
    }
    var_r3 = fn_80067B58((u32) temp_r0);
block_2:
    var_r31 = temp_r30;
    var_r29 = 0;
    goto loop_6;
block_3:
    var_r3 = M2C_FIELD(var_r31, u32 *, 0x1C0);
    if ((s32) var_r3 < 0) {
        goto block_5;
    }
    var_r3 = fn_80067B58(var_r3);
block_5:
    var_r31 += 4;
    var_r29 += 1;
loop_6:
    if (var_r29 < (s8) M2C_FIELD(temp_r30, u8 *, 0xE3)) {
        goto block_3;
    }
    return var_r3;
}
