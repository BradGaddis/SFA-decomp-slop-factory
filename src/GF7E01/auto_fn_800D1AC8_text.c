#include "types.h"

void fn_800D1AC8(void *arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6, u32 arg7) {
    u32 *temp_r31;
    u32 *var_r3;
    u8 var_r12;
    u8 var_r12_2;

    var_r12 = 0;
    temp_r31 = M2C_FIELD(arg0, u32 **, 0);
    if ((temp_r31 != NULL) && ((u32) *temp_r31 == (u32) M2C_FIELD(arg0, u32 *, 4))) {
        var_r12 = 1;
    }
    if (var_r12 != 0) {
        var_r12_2 = 0;
        if ((temp_r31 != NULL) && ((u32) *temp_r31 == (u32) M2C_FIELD(arg0, u32 *, 4))) {
            var_r12_2 = 1;
        }
        if (var_r12_2 != 0) {
            var_r3 = temp_r31;
        } else {
            var_r3 = NULL;
        }
        fn_800D5A64((u32) var_r3, arg1, arg2, arg3, arg4, arg5, arg6, arg7);
    }
}
