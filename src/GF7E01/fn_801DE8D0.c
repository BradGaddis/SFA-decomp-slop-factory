#include "types.h"

s32 fn_801DE8D0(void *__restrict arg0, s32 *arg1) {
    s32 temp_r0;
    s32 temp_r3;
    s32 var_r0;
    s32 var_r0_2;
    s32 var_r0_3;

    *arg1 = -1;
    temp_r0 = M2C_FIELD(arg0, s32 *, 0);
    if (temp_r0 < 2) {
        if (temp_r0 < -1) {
            goto block_4;
        }
        var_r0 = 0;
    } else {
block_4:
        var_r0 = 1;
    }
    if (var_r0 == 0) {
        var_r0_2 = 0;
    } else {
        temp_r3 = M2C_FIELD(arg0, s32 *, 0xC);
        var_r0_3 = 0;
        if ((temp_r3 == 0x6B) || (temp_r3 >= 0x6E)) {
            var_r0_3 = 1;
        }
        if (var_r0_3 == 0) {
            var_r0_2 = 0;
        } else {
            var_r0_2 = 1;
        }
    }
    if (var_r0_2 == 0) {
        return 0;
    }
    *arg1 = (s32) M2C_FIELD(M2C_FIELD(arg0, void **, 4), u8 *, 0x84);
    return 1;
}
