#include "types.h"

typedef struct S_auto_fn_80061EE4_text_0 {
    f32 f_000;
    f32 f_004;
    f32 f_008;
} S_auto_fn_80061EE4_text_0;
typedef struct S_auto_fn_80061EE4_text_1 {
    f32 f_000;
    f32 f_004;
    f32 f_008;
} S_auto_fn_80061EE4_text_1;
extern void fn_80061F84(s32, s32, f32, f32, f32, f32);
extern const f32 lbl_80387DA0;
extern const f32 lbl_80387DA4;
extern const f32 lbl_80387DB0;
extern const f32 lbl_80387DB4;

void fn_80061EE4(S_auto_fn_80061EE4_text_0 * __restrict arg0, S_auto_fn_80061EE4_text_1 * __restrict arg1, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5) {
    S_auto_fn_80061EE4_text_0 *self = arg0;
    f32 sp10;
    f32 spC;
    f32 sp8;
    f32 temp_f0;
    f32 temp_f2;
    f32 temp_f5;
    f32 temp_f6;
    f32 var_f2;
    f32 var_f3;
    f32 var_f4;

    temp_f6 = arg1->f_004 - self->f_004;
    var_f4 = arg1->f_000 - self->f_000;
    temp_f5 = arg1->f_008 - self->f_008;
    temp_f2 = (temp_f5 * temp_f5) + ((var_f4 * var_f4) + (temp_f6 * temp_f6));
    if (temp_f2 > lbl_80387DB0) {
        temp_f0 = (f32) __frsqrte(temp_f2);
        var_f2 = __fres(temp_f0);
        var_f4 *= temp_f0;
        var_f3 = temp_f6 * temp_f0;
        sp8 = var_f4;
        spC = var_f3;
        sp10 = temp_f5 * temp_f0;
    } else {
        var_f3 = lbl_80387DA4;
        sp8 = var_f3;
        var_f2 = lbl_80387DA0;
        spC = lbl_80387DB4;
        sp10 = var_f3;
    }
    fn_80061F84((s32) self, (s32) &sp8, farg0, var_f2, var_f3, var_f4);
}
