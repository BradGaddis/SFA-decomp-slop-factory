#include "types.h"

typedef struct S_auto_fn_8004EB70_text_0 {
    f32 f_000;
    f32 f_004;
    f32 f_008;
    f32 f_00C;
    f32 f_010;
} S_auto_fn_8004EB70_text_0;
extern s32 fn_8006F280(s32, s32, f32, f32);
extern void * fn_8005751C(void);

s32 fn_8004EB70(S_auto_fn_8004EB70_text_0 * __restrict arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7, f32 farg8, f32 farg9, f32 farg10, f32 farg11, f32 farg12, f32 arg_sp0, f32 arg_sp4, f32 arg_sp8, f32 arg_spC, f32 arg_sp10, f32 arg_sp14, f32 arg_sp18, f32 arg_sp1C, f32 arg_sp20, f32 arg_sp24, f32 arg_sp28, f32 arg_sp2C, f32 arg_sp30, f32 arg_sp34, f32 arg_sp38, f32 arg_sp3C, f32 arg_sp40, f32 arg_sp44) {
    S_auto_fn_8004EB70_text_0 *self = arg0;
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f2;
    f32 temp_f31;
    u32 var_r0;

    temp_f31 = M2C_FIELD(fn_8005751C(), f32 *, 8);
    temp_f1 = self->f_000;
    temp_f0 = self->f_008;
    temp_f1_2 = temp_f1 * temp_f1;
    temp_f2 = M2C_FIELD(fn_8005751C(), f32 *, 8) * temp_f31;
    if (((temp_f1_2 + (temp_f0 * temp_f0)) > temp_f2) || (fn_8006F280((s32) self, 0, temp_f1_2, temp_f2) < 0)) {
        var_r0 = 1U;
    } else {
        var_r0 = 0U;
    }
    if ((var_r0 != 0U) || (self->f_004 > M2C_FIELD(fn_8005751C(), f32 *, 0xC)) || (self->f_004 < M2C_FIELD(fn_8005751C(), f32 *, 0x10))) {
        return 1;
    }
    return 0;
}
