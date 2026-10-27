#include "types.h"

void fn_800D2618(void *__restrict arg0, u32 arg1, u32 arg2, u32 arg3, f32 farg0, f32 farg1, f32 farg2, f32 farg3) {
    u32 *temp_r9;
    u32 *var_r3;
    u8 var_r8;
    u8 var_r8_2;

    temp_r9 = M2C_FIELD(arg0, u32 **, 0);
    var_r8 = 0;
    if ((temp_r9 != NULL) && ((u32) *temp_r9 == (u32) M2C_FIELD(arg0, u32 *, 4))) {
        var_r8 = 1;
    }
    if (var_r8 != 0) {
        var_r8_2 = 0;
        if ((temp_r9 != NULL) && ((u32) *temp_r9 == (u32) M2C_FIELD(arg0, u32 *, 4))) {
            var_r8_2 = 1;
        }
        if (var_r8_2 != 0) {
            var_r3 = temp_r9;
        } else {
            var_r3 = NULL;
        }
        fn_800D5BC8((u32) var_r3, arg1, arg2, arg3, farg0, farg1, farg2, farg3);
    }
}
