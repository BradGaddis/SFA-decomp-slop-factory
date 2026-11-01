#include "types.h"
extern "C" {
void fn_800D5A64(u32, u32, u32, u32, u32, u32, u32, u32);
void fn_800D1B50(void *__restrict arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4) {
    u32 *temp_r10;
    u32 *var_r3_2;
    u8 var_r9;
    u8 var_r9_2;

    temp_r10 = M2C_FIELD(arg0, u32 **, 0);
    var_r9 = 0;
    if ((temp_r10 != NULL) && ((u32) *temp_r10 == (u32) M2C_FIELD(arg0, u32 *, 4))) {
        var_r9 = 1;
    }
    if (var_r9 != 0) {
        var_r9_2 = 0;
        if ((temp_r10 != NULL) && ((u32) *temp_r10 == (u32) M2C_FIELD(arg0, u32 *, 4))) {
            var_r9_2 = 1;
        }
        if (var_r9_2 != 0) {
            var_r3_2 = temp_r10;
        } else {
            var_r3_2 = (u32 *) NULL;
        }
        fn_800D5A64((u32) var_r3_2, arg1, arg2, arg3, 0U, 0U, 0U, arg4);
    }
}
}
