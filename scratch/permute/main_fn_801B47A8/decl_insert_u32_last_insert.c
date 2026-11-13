#include "types.h"

s32 fn_801B48A8(void *);                            /* extern */

u32 fn_801B47A8(u32 arg0, u32 arg1, u32 arg2) {
    s32 var_r4;
    u32 temp_r31;
    u32 var_r29;
    u8 temp_r3;
    u32 b0;

    var_r29 = arg0;
    temp_r31 = var_r29 - arg1;
    var_r4 = 0;
    goto loop_22;
block_1:
    temp_r3 = M2C_FIELD(var_r29, u8 *, -1);
    var_r29 -= 1;
    if (var_r4 == 2) {
        goto block_11;
    }
    if (var_r4 >= 2) {
        goto block_6;
    }
    if (var_r4 == 0) {
        goto block_8;
    }
    if (var_r4 >= 0) {
        goto block_9;
    }
    goto loop_22;
block_6:
    if (var_r4 >= 4) {
        goto loop_22;
    }
    goto block_15;
block_8:
    var_r4 = 1;
    goto loop_22;
block_9:
    if ((s8) temp_r3 != 1) {
        goto loop_22;
    }
    var_r4 = 2;
    goto loop_22;
block_11:
    if ((s8) temp_r3 != 0) {
        goto block_13;
    }
    var_r4 = 3;
    goto loop_22;
block_13:
    if ((s8) temp_r3 == 1) {
        goto loop_22;
    }
    var_r4 = 1;
    goto loop_22;
block_15:
    if ((s8) temp_r3 != 0) {
        goto block_19;
    }
    if (!(arg2 & fn_801B48A8((void *) var_r29))) {
        goto block_18;
    }
    return var_r29;
block_18:
    var_r4 = 0;
    goto loop_22;
block_19:
    if ((s8) temp_r3 == 1) {
        goto block_21;
    }
    var_r4 = 1;
    goto loop_22;
block_21:
    var_r4 = 2;
loop_22:
    if (temp_r31 < var_r29) {
        goto block_1;
    }
    return 0U;
}
