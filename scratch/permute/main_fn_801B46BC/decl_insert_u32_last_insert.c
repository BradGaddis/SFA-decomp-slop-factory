#include "types.h"

extern s32 fn_801B48A8();                            /* extern */

u32 fn_801B46BC(u32 arg0, u32 arg1, u32 arg2) {
    s32 var_r4;
    u32 temp_r31;
    u32 var_r29;
    u8 temp_r3;
    u32 b0;

    var_r29 = arg0;
    temp_r31 = var_r29 + arg1;
    var_r4 = 0;
loop_20:
    if (var_r29 >= temp_r31) {
        return 0U;
    }
    temp_r3 = M2C_FIELD(var_r29, M2C_UNK *, 0);
    var_r29 += 1;
    if (var_r4 != 2) {
        if (var_r4 < 2) {
            if (var_r4 != 0) {
                if (var_r4 < 0) {

                } else if ((s8) temp_r3 == 0) {
                    var_r4 = 2;
                } else {
                    var_r4 = 0;
                }
            } else if ((s8) temp_r3 == 0) {
                var_r4 = 1;
            }
            goto loop_20;
        }
        if (var_r4 < 4) {
            if (arg2 & fn_801B48A8(var_r29 - 4)) {
                return var_r29 - 4;
            }
            var_r4 = 0;
            goto loop_20;
        }
        goto loop_20;
    }
    if ((s8) temp_r3 == 1) {
        var_r4 = 3;
    } else if ((s8) temp_r3) {
        var_r4 = 0;
    }
    goto loop_20;
}
