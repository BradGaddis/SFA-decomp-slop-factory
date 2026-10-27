#include "types.h"

M2C_UNK fn_800D5B80(u32 *, f32);                    /* extern */
extern f32 lbl_8038938C;

void fn_800D2718(void *__restrict arg0, f32 farg0) {
    f32 var_f1;
    u32 *temp_r6;
    u32 *var_r3;
    u8 var_r5;
    u8 var_r5_2;

    var_f1 = farg0;
    temp_r6 = M2C_FIELD(arg0, u32 **, 0);
    var_r5 = 0;
    if ((temp_r6 != NULL) && ((u32) *temp_r6 == (u32) M2C_FIELD(arg0, u32 *, 4))) {
        var_r5 = 1;
    }
    if (var_r5 != 0) {
        if (var_f1 < lbl_8038938C) {
            var_f1 = lbl_8038938C;
        }
        var_r5_2 = 0;
        if ((temp_r6 != NULL) && ((u32) *temp_r6 == (u32) M2C_FIELD(arg0, u32 *, 4))) {
            var_r5_2 = 1;
        }
        if (var_r5_2 != 0) {
            var_r3 = temp_r6;
        } else {
            var_r3 = NULL;
        }
        fn_800D5B80(var_r3, var_f1);
    }
}
