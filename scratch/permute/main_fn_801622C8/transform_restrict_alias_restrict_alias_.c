#include "types.h"

typedef struct S_fn_801622C8_2 {
    s32 f_000;
} S_fn_801622C8_2;
extern s32 fn_80164184(s32, s32, s32, s32, s32, s32, s32, f32);
extern s32 fn_80169320(u32);

s32 fn_801622C8(s32 arg0, s32 arg1, S_fn_801622C8_2 * __restrict arg2, s32 arg3, s32 arg4, s32 arg5, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7, f32 farg8, f32 farg9, f32 farg10, f32 farg11, f32 farg12, f32 arg_sp0, f32 arg_sp4, f32 arg_sp8, f32 arg_spC, f32 arg_sp10, f32 arg_sp14, f32 arg_sp18, f32 arg_sp1C, f32 arg_sp20, f32 arg_sp24, f32 arg_sp28, f32 arg_sp2C, f32 arg_sp30, f32 arg_sp34, f32 arg_sp38, f32 arg_sp3C, f32 arg_sp40, f32 arg_sp44) {
    S_fn_801622C8_2 *self = arg2;
    u32 var_r30;
    u32 *var_r31;
    s32 var_r3;
    s32 temp_r3;
    s32 temp_r29;
    S_fn_801622C8_2 *var_r25;
    u32 sp8;

    var_r25 = self;
    temp_r29 = fn_80169320((u32) arg0);
    var_r31 = &sp8;
    var_r30 = 0U;
loop_3:
    if (var_r30 >= (u32) arg1) {
        var_r3 = fn_80164184(temp_r29, arg1, (s32) &sp8, arg3, 0, arg4, arg5, farg0);
    } else {
        temp_r3 = var_r25->f_000;
        var_r25 += 4;
        var_r3 = fn_80169320((u32) temp_r3);
        *var_r31 = (u32) var_r3;
        if ((u32) var_r3 != 0U) {
            var_r30 += 1;
            *var_r31 += 0x20;
            var_r31 += 4;
            goto loop_3;
        }
    }
    return var_r3;
}
