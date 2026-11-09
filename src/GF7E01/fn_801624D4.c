#include "types.h"

typedef struct S_fn_801624D4_0 {
    u8 pad_000[0x1B];
    u8 f_01B;
    u8 pad_01C[0x4];
    u8 * f_020;
} S_fn_801624D4_0;
extern s32 fn_8017F968(s32);

void *fn_801624D4(S_fn_801624D4_0 *arg0) {
    s32 temp_r3;
    s32 var_r31;
    u32 var_r30;

    var_r31 = 0;
    var_r30 = 0U;
    while (var_r30 < (u8) arg0->f_01B) {
        temp_r3 = fn_8017F968(M2C_FIELD(&arg0->f_020[var_r31], s32 *, 4));
        if (temp_r3 < 0xE) {
            if (temp_r3 >= 0xC) {
                return NULL;
            }
        }
        var_r31 += 0x20;
        var_r30 += 1;
    }
    return (void *) 1;
}
