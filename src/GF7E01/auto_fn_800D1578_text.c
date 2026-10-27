#include "types.h"

M2C_UNK fn_800D584C(u32 *, M2C_UNK, s32);           /* extern */

void fn_800D1578(void *__restrict arg0, s32 arg1) {
    u32 *temp_r7;
    u32 *var_r3;
    u8 var_r6;
    u8 var_r6_2;

    temp_r7 = M2C_FIELD(arg0, u32 **, 0);
    var_r6 = 0;
    if ((temp_r7 != NULL) && ((u32) *temp_r7 == (u32) M2C_FIELD(arg0, u32 *, 4))) {
        var_r6 = 1;
    }
    if (var_r6 != 0) {
        var_r6_2 = 0;
        if ((temp_r7 != NULL) && ((u32) *temp_r7 == (u32) M2C_FIELD(arg0, u32 *, 4))) {
            var_r6_2 = 1;
        }
        if (var_r6_2 != 0) {
            var_r3 = temp_r7;
        } else {
            var_r3 = NULL;
        }
        fn_800D584C(var_r3, 0x40000, arg1);
    }
}
