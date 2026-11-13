#include "types.h"

typedef struct S_auto_fn_800A8E98_text_0 {
    u8 pad_000[0x4];
    s32 f_004;
    u8 * f_008;
    u8 pad_00C[0x14];
    u8 * f_020;
} S_auto_fn_800A8E98_text_0;
extern s32 fn_801FA700(s32, s32);

s32 fn_800A8E98(S_auto_fn_800A8E98_text_0 * __restrict arg0, s32 arg1, s32 arg2) {
    S_auto_fn_800A8E98_text_0 *self = arg0;
    s32 temp_r29;
    s32 temp_r30;
    s32 var_r4_2;
    u32 temp_r0;
    u32 var_r28;
    u8 *temp_r0_2;
    u8 *var_r4;

    temp_r29 = self->f_004;
    var_r28 = 0;
    temp_r30 = ((s32) self->f_008 * 4) + 0x10;
loop_7:
    if (var_r28 >= (u32) temp_r29) {
        var_r28 = -1U;
    } else {
        if (var_r28 >= (u32) temp_r29) {
            var_r4 = NULL;
        } else {
            var_r4 = &self->pad_000[var_r28 * temp_r30] + 0x10;
        }
        if (fn_801FA700(arg1, (s32) var_r4) == 0) {

        } else {
            var_r28 += 1;
            goto loop_7;
        }
    }
    if ((s32) var_r28 < 0) {
        return 0;
    }
    var_r4_2 = arg2;
    if (var_r28 >= (u32) self->f_004) {
        return 0;
    }
    temp_r0_2 = self->f_008;
    if ((unsigned char *) arg2 >= (unsigned char *) (u32) (unsigned char *) (u32) (unsigned char *) (u32) temp_r0_2) {
        var_r4_2 = 0;
    }
    temp_r0 = M2C_FIELD((&self->pad_000[var_r28 * (((s32) temp_r0_2 * 4) + 0x10)] + (var_r4_2 * 4)), u32 *, 0x20);
    if (temp_r0 != 0U) {
        return (s32) &self->pad_000[temp_r0];
    }
    return 0;
}
