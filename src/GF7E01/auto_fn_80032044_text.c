#include "types.h"

typedef struct S_auto_fn_80032044_text_0 {
    f32 f_000;
    f32 f_004;
    f32 f_008;
} S_auto_fn_80032044_text_0;
typedef struct S_auto_fn_80032044_text_1 {
    f32 f_000;
    f32 f_004;
    f32 f_008;
} S_auto_fn_80032044_text_1;
typedef struct S_auto_fn_80032044_text_2 {
    f32 f_000;
    f32 f_004;
    f32 f_008;
} S_auto_fn_80032044_text_2;
extern void fn_8015E904(void *, void *);

void fn_80032044(S_auto_fn_80032044_text_0 *arg0, S_auto_fn_80032044_text_1 *arg1, S_auto_fn_80032044_text_2 *arg2, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6) {
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f5;
    f32 temp_f5_2;
    f32 temp_f6;
    f32 temp_f6_2;
    f32 temp_f7;
    f32 temp_f7_2;
    void *a;
    void *temp_r29;
    void *temp_r30;

    temp_r30 = (u8 *) arg0 + 0x10;
    temp_r29 = (u8 *) arg0 + 0x20;
    a = arg0;
    fn_8015E904(temp_r30, arg1);
    temp_f5 = M2C_FIELD(temp_r30, f32 *, 8);
    temp_f3 = arg2->f_004;
    temp_f7 = M2C_FIELD(temp_r30, f32 *, 0);
    temp_f2 = arg2->f_008;
    temp_f6 = M2C_FIELD(temp_r30, f32 *, 4);
    temp_f4 = arg2->f_000;
    M2C_FIELD(a, f32 *, 0) = (temp_f6 * temp_f2) - (temp_f5 * temp_f3);
    M2C_FIELD(a, f32 *, 4) = (temp_f5 * temp_f4) - (temp_f7 * temp_f2);
    M2C_FIELD(a, f32 *, 8) = (temp_f7 * temp_f3) - (temp_f6 * temp_f4);
    fn_8015E904(a, a);
    temp_f5_2 = M2C_FIELD(a, f32 *, 8);
    temp_f3_2 = M2C_FIELD(temp_r30, f32 *, 4);
    temp_f7_2 = M2C_FIELD(a, f32 *, 0);
    temp_f2_2 = M2C_FIELD(temp_r30, f32 *, 8);
    temp_f6_2 = M2C_FIELD(a, f32 *, 4);
    temp_f4_2 = M2C_FIELD(temp_r30, f32 *, 0);
    M2C_FIELD(temp_r29, f32 *, 0) = (f32) ((temp_f6_2 * temp_f2_2) - (temp_f5_2 * temp_f3_2));
    M2C_FIELD(temp_r29, f32 *, 4) = (f32) ((temp_f5_2 * temp_f4_2) - (temp_f7_2 * temp_f2_2));
    M2C_FIELD(temp_r29, f32 *, 8) = (f32) ((temp_f7_2 * temp_f3_2) - (temp_f6_2 * temp_f4_2));
    if (arg1 != temp_r30) {
        arg1->f_000 = M2C_FIELD(temp_r30, f32 *, 0);
        arg1->f_004 = M2C_FIELD(temp_r30, f32 *, 4);
        arg1->f_008 = M2C_FIELD(temp_r30, f32 *, 8);
    }
    if (arg2 != temp_r29) {
        arg2->f_000 = M2C_FIELD(temp_r29, f32 *, 0);
        arg2->f_004 = M2C_FIELD(temp_r29, f32 *, 4);
        arg2->f_008 = M2C_FIELD(temp_r29, f32 *, 8);
    }
}
