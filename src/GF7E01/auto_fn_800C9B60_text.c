#include "types.h"

M2C_UNK fn_800D65BC(u32 *);                         /* extern */

void fn_800C9B60(void *arg0) {
    u32 *var_r3;
    u8 var_r5;
    u8 var_r5_2;

    var_r5 = 0;
    var_r3 = M2C_FIELD(arg0, u32 **, 0);
    if ((var_r3 != NULL) && ((u32) *var_r3 == (u32) M2C_FIELD(arg0, u32 *, 4))) {
        var_r5 = 1;
    }
    if (var_r5 != 0) {
        var_r5_2 = 0;
        if ((var_r3 != NULL) && ((u32) *var_r3 == (u32) M2C_FIELD(arg0, u32 *, 4))) {
            var_r5_2 = 1;
        }
        var_r3 = (var_r5_2 != 0) ? var_r3 : NULL;
        fn_800D65BC(var_r3);
    }
    M2C_FIELD(arg0, u32 **, 0) = NULL;
}
