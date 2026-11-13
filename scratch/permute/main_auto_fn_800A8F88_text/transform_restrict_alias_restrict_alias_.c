#include "types.h"

typedef struct S_auto_fn_800A8F88_text_0 {
    u8 pad_000[0x4];
    s32 f_004;
    s32 f_008;
} S_auto_fn_800A8F88_text_0;
extern s32 fn_801FA700(s32, s32);

s32 fn_800A8F88(S_auto_fn_800A8F88_text_0 * __restrict arg0, s32 arg1) {
    S_auto_fn_800A8F88_text_0 *self = arg0;
    s32 temp_r29;
    s32 temp_r31;
    u32 var_r30;
    u8 *var_r4;

    temp_r29 = self->f_004;
    var_r30 = 0;
    temp_r31 = (self->f_008 * 4) + 0x10;
loop_7:
    if (var_r30 >= (u32) temp_r29) {
        return -1;
    }
    if (var_r30 >= (u32) temp_r29) {
        var_r4 = NULL;
    } else {
        var_r4 = &self->pad_000[var_r30 * temp_r31] + 0x10;
    }
    if (fn_801FA700(arg1, (s32) var_r4) == 0) {
        return (s32) var_r30;
    }
    var_r30 += 1;
    goto loop_7;
}
