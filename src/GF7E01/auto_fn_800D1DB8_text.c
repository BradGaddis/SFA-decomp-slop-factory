#include "types.h"

typedef struct S_auto_fn_800D1DB8_text_0 {
    u8 * f_000;
    s32 f_004;
} S_auto_fn_800D1DB8_text_0;
extern void fn_800D5B0C(void *, u32);
extern void fn_800D5B34(void *, u32);

void fn_800D1DB8(S_auto_fn_800D1DB8_text_0 *arg0, s32 arg1) {
    u8 *var_r3;
    u8 *var_r3_2;
    u8 var_r5;
    u8 var_r5_2;
    u8 var_r5_3;

    var_r5 = 0;
    var_r3 = arg0->f_000;
    if ((var_r3 != NULL) && (M2C_FIELD(var_r3, u32 *, 0) == (u32) arg0->f_004)) {
        var_r5 = 1;
    }
    if (var_r5 != 0) {
        var_r5_2 = 0;
        if ((var_r3 != NULL) && (M2C_FIELD(var_r3, u32 *, 0) == (u32) arg0->f_004)) {
            var_r5_2 = 1;
        }
        var_r3 = (var_r5_2 != 0) ? var_r3 : NULL;
        fn_800D5B0C(var_r3, (u32) arg1);
        if ((u32) arg1 != 0U) {
            var_r3_2 = arg0->f_000;
            var_r5_3 = 0;
            if ((var_r3_2 != NULL) && (M2C_FIELD(var_r3_2, u32 *, 0) == (u32) arg0->f_004)) {
                var_r5_3 = 1;
            }
            var_r3_2 = (var_r5_3 != 0) ? var_r3_2 : NULL;
            fn_800D5B34(var_r3_2, 0U);
        }
    }
}

