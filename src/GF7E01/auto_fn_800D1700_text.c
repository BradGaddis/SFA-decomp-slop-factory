#include "types.h"

void fn_800D1700(void *__restrict arg0, u32 arg1, u32 arg2) {
    u32 *temp_r8;
    u32 *var_r3;
    u8 var_r7;
    u8 var_r7_2;

    temp_r8 = M2C_FIELD(arg0, u32 **, 0);
    var_r7 = 0;
    if ((temp_r8 != NULL) && ((u32) *temp_r8 == (u32) M2C_FIELD(arg0, u32 *, 4))) {
        var_r7 = 1;
    }
    if (var_r7 != 0) {
        var_r7_2 = 0;
        if ((temp_r8 != NULL) && ((u32) *temp_r8 == (u32) M2C_FIELD(arg0, u32 *, 4))) {
            var_r7_2 = 1;
        }
        if (var_r7_2 != 0) {
            var_r3 = temp_r8;
        } else {
            var_r3 = NULL;
        }
        fn_800D58B8((u32) var_r3, arg1, arg2);
    }
}
