#include "types.h"

typedef struct S_fn_801E865C_0 {
    f32 f_000;
    f32 f_004;
    f32 f_008;
    f32 f_00C;
    f32 f_010;
    f32 f_014;
    f32 f_018;
    f32 f_01C;
    f32 f_020;
} S_fn_801E865C_0;
typedef struct S_fn_801E865C_1 {
    f32 f_000;
    f32 f_004;
    f32 f_008;
    f32 f_00C;
    f32 f_010;
    f32 f_014;
    f32 f_018;
    f32 f_01C;
    f32 f_020;
} S_fn_801E865C_1;
extern const f64 lbl_8021C020;

void fn_801E865C(S_fn_801E865C_0 * __restrict arg0, S_fn_801E865C_1 * __restrict arg1, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7, f32 farg8, f32 farg9, f32 farg10, f32 farg11, f32 farg12, f32 arg_sp0, f32 arg_sp4, f32 arg_sp8, f32 arg_spC, f32 arg_sp10, f32 arg_sp14, f32 arg_sp18, f32 arg_sp1C, f32 arg_sp20, f32 arg_sp24, f32 arg_sp28, f32 arg_sp2C, f32 arg_sp30, f32 arg_sp34, f32 arg_sp38, f32 arg_sp3C, f32 arg_sp40, f32 arg_sp44) {
    S_fn_801E865C_0 *self = arg0;
    f32 temp_f0;
    f32 temp_f10;
    f32 temp_f11;
    f32 temp_f13;
    f32 temp_f25;
    f32 temp_f26;
    f32 temp_f27;
    f32 temp_f2;
    f32 temp_f30;
    f32 temp_f3;
    f32 temp_f4;
    f32 temp_f5;
    f32 temp_f6;
    f32 temp_f7;
    f32 temp_f8;
    f32 temp_f9;

    temp_f6 = self->f_004;
    temp_f7 = self->f_00C;
    temp_f0 = self->f_014;
    temp_f9 = self->f_018;
    temp_f2 = temp_f6 * temp_f7;
    temp_f27 = temp_f6 * temp_f0;
    temp_f5 = self->f_000;
    temp_f8 = self->f_010;
    temp_f13 = self->f_008;
    temp_f11 = self->f_020;
    temp_f10 = self->f_01C;
    temp_f3 = temp_f5 * temp_f8;
    temp_f25 = temp_f5 * temp_f0;
    temp_f26 = temp_f13 * temp_f7;
    temp_f30 = temp_f13 * temp_f8;
    temp_f4 = ((temp_f10 * temp_f26) + ((temp_f11 * temp_f3) + (temp_f9 * temp_f27))) - ((temp_f9 * temp_f30) + ((temp_f10 * temp_f25) + (temp_f11 * temp_f2)));
    arg1->f_000 = lbl_8021C020 * (((temp_f8 * temp_f11) - (temp_f0 * temp_f10)) / temp_f4);
    arg1->f_004 = lbl_8021C020 * (-((temp_f6 * temp_f11) - (temp_f13 * temp_f10)) / temp_f4);
    arg1->f_008 = lbl_8021C020 * ((temp_f27 - temp_f30) / temp_f4);
    arg1->f_00C = lbl_8021C020 * (-((temp_f7 * temp_f11) - (temp_f0 * temp_f9)) / temp_f4);
    arg1->f_010 = lbl_8021C020 * (((temp_f5 * temp_f11) - (temp_f13 * temp_f9)) / temp_f4);
    arg1->f_014 = lbl_8021C020 * (-(temp_f25 - temp_f26) / temp_f4);
    arg1->f_018 = lbl_8021C020 * (((temp_f7 * temp_f10) - (temp_f8 * temp_f9)) / temp_f4);
    arg1->f_01C = lbl_8021C020 * (-((temp_f5 * temp_f10) - (temp_f6 * temp_f9)) / temp_f4);
    arg1->f_020 = lbl_8021C020 * ((temp_f3 - temp_f2) / temp_f4);
}
