#include "types.h"

void fn_800D32DC(void *__restrict arg0, u32 arg1, f32 farg0, f32 farg1) {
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
        fn_800D59A0((u32) var_r3, arg1, farg0, farg1);
    }
}
