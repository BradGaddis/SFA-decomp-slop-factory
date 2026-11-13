#include "types.h"

typedef struct S_fn_8_51470_0 {
    u8 pad_000[0x4];
    u8 * f_004;
    u8 pad_008[0xEC];
    u8 * f_0F4;
} S_fn_8_51470_0;
typedef struct S_fn_8_51470_1 {
    u8 pad_000[0x8];
    f32 f_008;
    f32 f_00C;
    f32 f_010;
    f32 f_014;
    f32 f_018;
    f32 f_01C;
} S_fn_8_51470_1;
typedef struct S_fn_8_51470_2 {
    f32 f_000;
    f32 f_004;
    f32 f_008;
    f32 f_00C;
    f32 f_010;
    f32 f_014;
} S_fn_8_51470_2;

s32 fn_8_51470(S_fn_8_51470_0 * __restrict arg0, S_fn_8_51470_1 *__restrict arg1, S_fn_8_51470_2 *__restrict arg2, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7, f32 farg8, f32 farg9, f32 farg10, f32 farg11) {
    S_fn_8_51470_0 *self = arg0;
    f32 sp1C;
    f32 sp18;
    f32 sp14;
    f32 sp10;
    f32 spC;
    f32 sp8;
    f32 temp_f0;
    f32 temp_f10;
    f32 temp_f11;
    f32 temp_f12;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f4;
    f32 temp_f5;
    f32 temp_f6;
    f32 temp_f7;
    f32 temp_f7_2;
    f32 temp_f8;
    f32 temp_f9;
    u8 *temp_r3;

    temp_f7_2 = arg2->f_004;
    temp_f0 = arg1->f_01C;
    temp_f3_2 = arg1->f_010;
    temp_f1_2 = arg2->f_00C;
    temp_f2_2 = arg1->f_014;
    temp_f12 = arg2->f_000;
    temp_f6 = arg1->f_018;
    temp_f4 = arg2->f_008;
    temp_f11 = arg1->f_008;
    temp_f9 = arg1->f_00C;
    temp_f1 = arg2->f_014;
    temp_f10 = (temp_f12 * temp_f11) + (temp_f7_2 * temp_f3_2);
    temp_f8 = (temp_f12 * temp_f9) + (temp_f7_2 * temp_f2_2);
    temp_f7 = arg2->f_010;
    temp_f3 = (temp_f4 * temp_f11) + (temp_f1_2 * temp_f3_2);
    sp8 = temp_f10;
    temp_f2 = (temp_f4 * temp_f9) + (temp_f1_2 * temp_f2_2);
    temp_f5 = temp_f7 + ((temp_f12 * temp_f6) + (temp_f7_2 * temp_f0));
    spC = temp_f8;
    sp10 = temp_f3;
    sp18 = temp_f5;
    sp14 = temp_f2;
    sp1C = temp_f1 + ((temp_f4 * temp_f6) + (temp_f1_2 * temp_f0));
    temp_r3 = self->f_0F4;
    return M2C_FIELD(M2C_FIELD(temp_r3, void **, 4), s32 (**)(u8 *, f32 *, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32), 0x14)(temp_r3, &sp8, temp_f1, temp_f2, temp_f3, temp_f4, temp_f5, temp_f6, temp_f7, temp_f8, temp_f9, temp_f10, temp_f11, temp_f12);
}
