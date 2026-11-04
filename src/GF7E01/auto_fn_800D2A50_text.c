#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802D2700;

void fn_800D2A50(void *__restrict arg0, u32 arg1) {
    u32 *temp_r7;
    u32 *var_r3;
    u32 *var_r3_2;
    u8 var_r5;
    u8 var_r6;
    u8 var_r6_2;

    temp_r7 = M2C_FIELD(arg0, u32 **, 0);
    var_r6 = 0;

    if ((temp_r7 != NULL) && ((u32) *temp_r7 == (u32) M2C_FIELD(arg0, u32 *, 4))) {
        var_r6 = 1;
    }
    if (var_r6 != 0) {
        if (arg1 != 0) {
            var_r6_2 = 0;
            if ((temp_r7 != NULL) && ((u32) *temp_r7 == (u32) M2C_FIELD(arg0, u32 *, 4))) {
                var_r6_2 = 1;
            }
            if (var_r6_2 != 0) {
                var_r3 = temp_r7;
            } else {
                var_r3 = NULL;
            }
            fn_800D637C(var_r3, (void *) arg1);
            return;
        }
        var_r5 = 0;
        if ((temp_r7 != NULL) && ((u32) *temp_r7 == (u32) M2C_FIELD(arg0, u32 *, 4))) {
            var_r5 = 1;
        }
        if (var_r5 != 0) {
            var_r3_2 = temp_r7;
        } else {
            var_r3_2 = NULL;
        }
        fn_800D637C(var_r3_2, &lbl_802D2700);
    }
}
