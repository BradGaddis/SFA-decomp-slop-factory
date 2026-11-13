#include "types.h"


s32 fn_801DE5F4(void *arg0, s32 *arg1) {
    s32 temp_r0;
    s32 temp_r3;
    s32 var_r0;
    s32 var_r0_2;
    s32 var_r6;

    var_r6 = 0;
    *arg1 = 0;
    temp_r0 = M2C_FIELD(arg0, s32 *, 0);
    if (!(temp_r0 >= 2)) {
        return 0;
    }
        goto block_4;
        }
        if (temp_r0 >= -1) {
        goto block_5;
        }
        block_4:
        var_r6 = 1;
        block_5:
        if (var_r6 != 0) {
        goto block_7;
        }
        var_r0 = 0;
        goto block_13;
        block_7:
        temp_r3 = M2C_FIELD(arg0, s32 *, 0xC);
        var_r0_2 = 0;
        if (temp_r3 == 0x6B) {
        goto block_9;
        }
        if (temp_r3 < 0x6E) {
        goto block_10;
        }
        block_9:
        var_r0_2 = 1;
        block_10:
        if (var_r0_2 != 0) {
        goto block_12;
        }
        var_r0 = 0;
        goto block_13;
        block_12:
        var_r0 = 1;
        block_13:
        if (var_r0 != 0) {
        goto block_15;
block_15:
    *arg1 = (s32) M2C_FIELD(M2C_FIELD(arg0, void **, 4), u8 *, 0xB2);
    return 1;
}