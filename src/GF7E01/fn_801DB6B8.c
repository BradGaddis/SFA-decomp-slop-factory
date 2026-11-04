#include "types.h"

u32 fn_801DB6B8(u32 arg0) {
    u32 var_r0;
    s32 var_r31;
    u32 var_r30;
    void *temp_r3;

    var_r31 = var_r0 = 0;
    var_r30 = arg0;
loop_1:
    temp_r3 = (void *) (M2C_FIELD(var_r30, M2C_UNK *, 0));
    if (temp_r3 != NULL) {
        var_r0 = M2C_FIELD(temp_r3, u32 (**)(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK), 4)(0, 0, 0, 0);
        if (var_r0 == 0) {
            var_r31 += 1;
            var_r30 += 4;
            if (var_r31 < 0xF) {
                goto loop_1;
            }
        }
    }
    return var_r0;
}
