#include "types.h"

u32 fn_800D14F0(void *__restrict arg0, u32 arg1, f32 farg0, f32 farg1) {
    u32 *temp_r7;
    u32 *var_r3;
    u8 var_r6;
    u8 var_r6_2;

    temp_r7 = M2C_FIELD(arg0, u32 **, 0);
    var_r6 = 0;
    if ((temp_r7 != NULL) && ((u32) *temp_r7 == (u32) M2C_FIELD(arg0, u32 *, 4))) {
        var_r6 = 1;
    }
    if (var_r6 == 0) {
        return 0U;
    }
    var_r6_2 = 0;
    if ((temp_r7 != NULL) && ((u32) *temp_r7 == (u32) M2C_FIELD(arg0, u32 *, 4))) {
        var_r6_2 = 1;
    }
    if (var_r6_2 != 0) {
        var_r3 = temp_r7;
    } else {
        var_r3 = NULL;
    }
    return fn_800D3B44((u32) var_r3, arg1, farg0, farg1);
}
