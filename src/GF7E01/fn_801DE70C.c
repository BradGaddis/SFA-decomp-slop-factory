#include "types.h"

s32 fn_801DE70C(void *arg0, s32 *arg1) {
    s32 temp_r0;
    s32 temp_r3;
    void *temp_r5;
    s32 var_r0;
    s32 var_r0_2;
    s32 var_r6;

    var_r6 = 0;
    *arg1 = var_r6;
    temp_r0 = M2C_FIELD(arg0, s32 *, 0);
    temp_r5 = M2C_FIELD(arg0, void **, 4);
    if (temp_r0 < 2) {
        if (temp_r0 < -1) {
            var_r6 = 1;
        }
    } else {
        var_r6 = 1;
    }
    if (var_r6 == 0) {
        var_r0 = 0;
    } else {
        temp_r3 = M2C_FIELD(arg0, s32 *, 0xC);
        var_r0_2 = 0;
        if ((temp_r3 == 0x6B) || (temp_r3 >= 0x6E)) {
            var_r0_2 = 1;
        }
        if (var_r0_2 == 0) {
            var_r0 = 0;
        } else {
            var_r0 = 1;
        }
    }
    if (var_r0 == 0) {
        return 0;
    }
    *arg1 = (s32) M2C_FIELD(temp_r5, u8 *, 0xB0);
    return 1;
}
