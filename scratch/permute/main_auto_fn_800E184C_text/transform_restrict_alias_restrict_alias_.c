#include "types.h"

typedef struct S_auto_fn_800E184C_text_0 {
    f32 f_000;
    f32 f_004;
    f32 f_008;
} S_auto_fn_800E184C_text_0;
typedef struct S_auto_fn_800E184C_text_1 {
    f32 f_000;
    f32 f_004;
    f32 f_008;
    u8 pad_00C[0x44];
    u8 f_050;
} S_auto_fn_800E184C_text_1;
extern const f32 lbl_803894F0;
extern const f64 lbl_80389518;
extern s32 lbl_803861DC;

s32 fn_800E184C(S_auto_fn_800E184C_text_0 * __restrict arg0, S_auto_fn_800E184C_text_1 * __restrict arg1, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5) {
    S_auto_fn_800E184C_text_0 *self = arg0;
    f32 sp10;
    f32 spC;
    f32 sp8;
    S_auto_fn_800E184C_text_0 *var_r3;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f3;
    f32 temp_f4;
    f32 temp_f5;
    f32 temp_f6;
    f32 var_f1;
    f32 var_f3;
    f32 var_f6;
    f64 var_f0;
    u8 temp_r0;
    void *temp_r5;

    var_r3 = self;
    var_f1 = farg0;
    temp_r0 = M2C_FIELD(lbl_803861DC, u8 *, 0x50);
    if (temp_r0 != 0) {
        var_f3 = lbl_803894F0;
        if (var_f1 < var_f3) {
            temp_r5 = var_r3 + temp_r0;
            temp_f1 = M2C_FIELD(temp_r5, f32 *, 0);
            temp_f0 = M2C_FIELD(temp_r5, f32 *, 4);
            temp_f2 = M2C_FIELD(temp_r5, f32 *, 8);
            temp_f1_2 = (temp_f2 * temp_f2) + ((temp_f1 * temp_f1) + (temp_f0 * temp_f0));
            if (temp_f1_2 != var_f3) {
                if (var_f3 == temp_f1_2) {
                    var_f0 = lbl_80389518;
                } else {
                    var_f0 = (f64) temp_f1_2 * __frsqrte(temp_f1_2);
                }
                var_f3 = (f32) var_f0;
            }
            var_f1 = var_f3;
        }
        temp_f2_2 = arg1->f_000;
        temp_f0_2 = arg1->f_004;
        temp_f3 = arg1->f_008;
        var_f6 = lbl_803894F0;
        temp_f0_3 = (temp_f3 * temp_f3) + ((temp_f2_2 * temp_f2_2) + (temp_f0_2 * temp_f0_2));
        if (temp_f0_3 != var_f6) {
            var_f6 = (f32) __frsqrte(temp_f0_3);
        }
        temp_f4 = arg1->f_000 * var_f6;
        temp_f5 = arg1->f_004 * var_f6;
        temp_f6 = arg1->f_008 * var_f6;
        sp8 = temp_f4;
        var_r3 += M2C_FIELD(lbl_803861DC, u8 *, 0x50);
        spC = temp_f5;
        var_r3->f_000 = (f32) temp_f4 * var_f1;
        var_r3->f_004 = (f32) temp_f5 * var_f1;
        sp10 = temp_f6;
        var_r3->f_008 = (f32) temp_f6 * var_f1;
    }
    return (s32) var_r3;
}
