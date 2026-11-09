#include "types.h"

typedef struct S_auto_fn_800D2988_text_0 {
    u32 * f_000;
    s32 f_004;
} S_auto_fn_800D2988_text_0;
extern M2C_UNK fn_800D631C();
extern f64 lbl_80386168;

void fn_800D2988(S_auto_fn_800D2988_text_0 *arg0, s32 arg1) {
    u32 *temp_r8;
    u32 *var_r3;
    u32 *var_r3_2;
    u8 var_r6;
    u8 var_r7;
    u8 var_r7_2;

    temp_r8 = arg0->f_000;
    var_r7 = 0;
    if ((temp_r8 != NULL) && ((u32) *temp_r8 == (u32) arg0->f_004)) {
        var_r7 = 1;
    }
    if (var_r7 != 0) {
        if ((u32) arg1 != 0U) {
            var_r7_2 = 0;
            if ((temp_r8 != NULL) && ((u32) *temp_r8 == (u32) arg0->f_004)) {
                var_r7_2 = 1;
            }
            if (var_r7_2 != 0) {
                var_r3 = temp_r8;
            } else {
                var_r3 = NULL;
            }
            fn_800D631C(var_r3, (u32) arg1);
            return;
        }
        var_r6 = 0;
        if ((temp_r8 != NULL) && ((u32) *temp_r8 == (u32) arg0->f_004)) {
            var_r6 = 1;
        }
        if (var_r6 != 0) {
            var_r3_2 = temp_r8;
        } else {
            var_r3_2 = NULL;
        }
        fn_800D631C(var_r3_2, (u32) &lbl_80386168);
    }
}
