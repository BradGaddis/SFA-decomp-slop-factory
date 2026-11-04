#include "types.h"

M2C_UNK fn_800D624C(u32 *);                         /* extern */

void fn_800D27A8(void *__restrict arg0) {
    u32 *temp_r6;
    u32 *var_r3;
    u8 var_r5;
    u8 var_r5_2;

    temp_r6 = M2C_FIELD(arg0, u32 **, 0);
    var_r5 = 0;
    if ((temp_r6 != NULL) && ((u32) *temp_r6 == (u32) M2C_FIELD(arg0, u32 *, 4))) {
        var_r5 = 1;
    }
    if (var_r5 != 0) {
        var_r5_2 = 0;
        if ((temp_r6 != NULL) && ((u32) *temp_r6 == (u32) M2C_FIELD(arg0, u32 *, 4))) {
            var_r5_2 = 1;
        }
        if (var_r5_2 != 0) {
            var_r3 = temp_r6;
        } else {
            var_r3 = NULL;
        }
        fn_800D624C(var_r3);
    }
}
