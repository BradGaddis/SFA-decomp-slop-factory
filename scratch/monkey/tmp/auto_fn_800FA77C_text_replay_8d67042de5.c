#include "types.h"

typedef struct S_auto_fn_800FA77C_text_0 {
    s32 f_000;
    s32 f_004;
    s32 f_008;
} S_auto_fn_800FA77C_text_0;
typedef struct S_auto_fn_800FA77C_text_1 {
    s32 f_000;
    s32 f_004;
    s32 f_008;
} S_auto_fn_800FA77C_text_1;
typedef struct S_auto_fn_800FA77C_text_2 {
    s32 f_000;
    s32 f_004;
    s32 f_008;
} S_auto_fn_800FA77C_text_2;
typedef struct S_auto_fn_800FA77C_text_3 {
    s32 f_000;
    s32 f_004;
    s32 f_008;
} S_auto_fn_800FA77C_text_3;
typedef struct S_auto_fn_800FA77C_text_4 {
    s32 f_000;
    s32 f_004;
    s32 f_008;
} S_auto_fn_800FA77C_text_4;
extern const f32 lbl_80389C00;
extern const f32 lbl_80389C04;
extern const f64 lbl_80389BE8;

void fn_800FA77C(S_auto_fn_800FA77C_text_0 *arg0, S_auto_fn_800FA77C_text_1 *arg1, S_auto_fn_800FA77C_text_2 *arg2, S_auto_fn_800FA77C_text_3 *arg3, S_auto_fn_800FA77C_text_4 *arg4, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7) {
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f3;
    f32 temp_f5;
    f32 temp_f6;
    f32 temp_f7;
    f32 temp_f8;

    temp_f6 = farg0 * farg0;
    temp_f3 = lbl_80389C00 - farg0;
    temp_f5 = temp_f3 * temp_f3;
    temp_f8 = temp_f5 * temp_f3;
    temp_f2 = lbl_80389C04 * temp_f3 * temp_f6;
    temp_f7 = lbl_80389C04 * temp_f5 * farg0;
    temp_f1 = temp_f6 * farg0;
    arg0->f_000 = (s32) ((temp_f1 * (f32) arg4->f_000) + (((f32) arg3->f_000 * temp_f2) + ((temp_f8 * (f32) arg1->f_000) + ((f32) arg2->f_000 * temp_f7))));
    arg0->f_004 = (s32) ((temp_f1 * (f32) arg4->f_004) + (((f32) arg3->f_004 * temp_f2) + ((temp_f8 * (f32) arg1->f_004) + ((f32) arg2->f_004 * temp_f7))));
    arg0->f_008 = (s32) ((temp_f1 * (f32) arg4->f_008) + (((f32) arg3->f_008 * temp_f2) + ((temp_f8 * (f32) arg1->f_008) + ((f32) arg2->f_008 * temp_f7))));
}