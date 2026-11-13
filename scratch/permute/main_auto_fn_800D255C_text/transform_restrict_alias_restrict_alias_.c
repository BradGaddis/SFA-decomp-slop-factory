#include "types.h"

typedef struct S_auto_fn_800D255C_text_0 {
    u8 * f_000;
    s32 f_004;
} S_auto_fn_800D255C_text_0;
extern void fn_800D5B94(void *, void *, void *);
extern const f32 lbl_8038938C;

void fn_800D255C(S_auto_fn_800D255C_text_0 * __restrict arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3) {
    S_auto_fn_800D255C_text_0 *self = arg0;
    f32 sp24;
    f32 sp20;
    f32 sp1C;
    f32 sp18;
    f32 sp14;
    f32 sp10;
    s32 spC;
    u8 *sp8;
    s32 temp_r3;
    u8 *temp_r5;
    u8 *var_r3;
    u8 var_r4;
    u8 var_r4_2;

    temp_r5 = self->f_000;
    var_r4 = 0;
    temp_r3 = self->f_004;
    sp8 = temp_r5;
    spC = temp_r3;
    if ((temp_r5 != NULL) && ((u32) *temp_r5 == (u32) temp_r3)) {
        var_r4 = 1;
    }
    if (var_r4 != 0) {
        sp10 = (f32) farg0;
        var_r4_2 = 0;
        sp14 = (f32) farg1;
        sp18 = (f32) farg2;
        sp1C = lbl_8038938C;
        sp20 = lbl_8038938C;
        sp24 = lbl_8038938C;
        if ((sp8 != NULL) && ((u32) *sp8 == (u32) spC)) {
            var_r4_2 = 1;
        }
        if (var_r4_2 != 0) {
            var_r3 = sp8;
        } else {
            var_r3 = NULL;
        }
        fn_800D5B94(var_r3, &sp10, &sp1C);
    }
}
