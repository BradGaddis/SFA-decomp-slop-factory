#include "types.h"

typedef struct S_fn_8_4E788_0 {
    u8 pad_000[0x40];
    f32 f_040;
    f32 f_044;
    f32 f_048;
    f32 f_04C;
    u8 pad_050[0x8];
    f32 f_058;
    f32 f_05C;
    f32 f_060;
    f32 f_064;
    u8 pad_068[0x54];
    f32 f_0BC;
    f32 f_0C0;
    f32 f_0C4;
    f32 f_0C8;
} S_fn_8_4E788_0;
typedef struct S_fn_8_4E788_1 {
    f32 f_000;
} S_fn_8_4E788_1;
typedef struct S_fn_8_4E788_2 {
    f32 f_000;
} S_fn_8_4E788_2;
extern u8 lbl_8_data_2638[];

s32 fn_8_4E788(S_fn_8_4E788_0 * __restrict arg0, S_fn_8_4E788_1 * __restrict arg1, S_fn_8_4E788_2 * __restrict arg2, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7, f32 farg8, f32 farg9) {
    S_fn_8_4E788_0 *self = arg0;
    s32 sp1C;
    s32 sp18;
    s32 sp14;
    s32 sp10;
    f32 spC;
    f32 sp8;
    f32 temp_f0;
    f32 temp_f10;
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f3;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f4_3;
    f32 temp_f5;
    f32 temp_f5_2;
    f32 temp_f5_3;
    f32 temp_f6;
    f32 temp_f6_2;
    f32 temp_f7;
    f32 temp_f7_2;
    f32 temp_f8;
    f32 temp_f8_2;
    f32 temp_f9;

    temp_f1 = self->f_04C;
    temp_f4 = self->f_0C8;
    temp_f3 = self->f_0C0;
    temp_f5 = self->f_048;
    temp_f7 = self->f_044;
    temp_f8 = self->f_0C4;
    temp_f4_2 = self->f_0BC;
    temp_f0 = (temp_f8 * temp_f7) + (temp_f4 * temp_f1);
    temp_f6 = self->f_040;
    temp_f2 = (temp_f4_2 * temp_f7) + (temp_f3 * temp_f1);
    temp_f9 = self->f_060;
    temp_f7_2 = (temp_f8 * temp_f6) + (temp_f4 * temp_f5);
    temp_f5_2 = self->f_064;
    temp_f6_2 = (temp_f4_2 * temp_f6) + (temp_f3 * temp_f5);
    temp_f8_2 = self->f_058;
    temp_f10 = self->f_05C;
    temp_f4_3 = arg2->f_000;
    temp_f5_3 = arg1->f_000;
    sp8 = M2C_FIELD(lbl_8_data_2638, f32 *, 0);
    spC = M2C_FIELD(lbl_8_data_2638, f32 *, 4);
    arg1->f_000 = (temp_f5_3 * ((temp_f6_2 * temp_f8_2) + (temp_f2 * temp_f9))) + (temp_f4_3 * ((temp_f7_2 * temp_f8_2) + (temp_f0 * temp_f9)));
    sp10 = M2C_FIELD(lbl_8_data_2638, s32 *, 8);
    sp14 = M2C_FIELD(lbl_8_data_2638, s32 *, 0xC);
    sp18 = M2C_FIELD(lbl_8_data_2638, s32 *, 0x10);
    sp1C = M2C_FIELD(lbl_8_data_2638, s32 *, 0x14);
    sp8 = temp_f5_3;
    spC = temp_f4_3;
    arg2->f_000 = (temp_f5_3 * ((temp_f6_2 * temp_f10) + (temp_f2 * temp_f5_2))) + (temp_f4_3 * ((temp_f7_2 * temp_f10) + (temp_f0 * temp_f5_2)));
    return M2C_FIELD(lbl_8_data_2638, s32 *, 0x10);
}
