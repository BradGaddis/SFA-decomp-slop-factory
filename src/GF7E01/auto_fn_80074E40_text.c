#include "types.h"

typedef struct S_auto_fn_80074E40_text_0 {
    f32 f_000;
    f32 f_004;
    f32 f_008;
    u8 pad_00C[0x4];
    f32 f_010;
    f32 f_014;
    f32 f_018;
    f32 f_01C;
    f32 f_020;
    f32 f_024;
    u8 pad_028[0x1C];
    f32 f_044;
    f32 f_048;
    f32 f_04C;
} S_auto_fn_80074E40_text_0;
typedef struct S_auto_fn_80074E40_text_1 {
    f32 f_000;
    f32 f_004;
    f32 f_008;
} S_auto_fn_80074E40_text_1;
extern f32 fn_8015EFD0();
extern f32 fn_8015F068();
extern const f32 lbl_80388108;
extern const f32 lbl_8038810C;
extern const f32 lbl_80388110;
extern const f32 lbl_8038812C;
extern const f32 lbl_80388130;
extern const f32 lbl_80388134;
extern const f32 lbl_80388138;
extern const f64 lbl_80388118;
extern s32 lbl_80385190;

s32 fn_80074E40(S_auto_fn_80074E40_text_0 *arg0, S_auto_fn_80074E40_text_1 *arg1, s32 arg2, s32 arg3, s32 arg4, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7, f32 farg8, f32 farg9, f32 farg10, f32 farg11, f32 farg12, f32 arg_sp0, f32 arg_sp4, f32 arg_sp8, f32 arg_spC, f32 arg_sp10, f32 arg_sp14, f32 arg_sp18, f32 arg_sp1C, f32 arg_sp20, f32 arg_sp24, f32 arg_sp28, f32 arg_sp2C, f32 arg_sp30, f32 arg_sp34, f32 arg_sp38, f32 arg_sp3C, f32 arg_sp40, f32 arg_sp44) {
    f32 temp_f0;
    f32 temp_f13;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f29;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f30;
    f32 temp_f31;
    f32 temp_f31_2;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f4;
    f32 temp_f5;
    f32 temp_f8;
    f32 temp_f9;
    f32 var_f2;
    f32 var_f30;
    f32 var_f30_2;
    f32 var_f8;

    temp_f31 = fn_8015F068((u32) arg2);
    temp_f1 = fn_8015EFD0(arg2);
    temp_f3 = arg1->f_000;
    temp_f9 = arg1->f_008;
    temp_f2 = arg0->f_004 - M2C_FIELD(lbl_80385190, f32 *, 4);
    temp_f0 = (temp_f9 * temp_f31) + (temp_f3 * temp_f1);
    temp_f8 = arg0->f_000 - M2C_FIELD(lbl_80385190, f32 *, 0);
    temp_f13 = arg1->f_004;
    temp_f30 = arg0->f_008 - M2C_FIELD(lbl_80385190, f32 *, 8);
    temp_f31_2 = (temp_f9 * temp_f1) - (temp_f3 * temp_f31);
    temp_f1_2 = (temp_f30 * temp_f30) + ((temp_f8 * temp_f8) + (temp_f2 * temp_f2));
    if (temp_f1_2 > lbl_80388108) {
        temp_f1_3 = (f32) __frsqrte(temp_f1_2);
        var_f8 = temp_f8 * temp_f1_3;
        var_f2 = temp_f2 * temp_f1_3;
        var_f30 = temp_f30 * temp_f1_3;
    } else {
        var_f8 = M2C_FIELD(lbl_80385190, f32 *, 0x44);
        var_f2 = M2C_FIELD(lbl_80385190, f32 *, 0x48);
        var_f30 = M2C_FIELD(lbl_80385190, f32 *, 0x4C);
    }
    temp_f4 = arg0->f_000;
    temp_f3_2 = arg0->f_008;
    temp_f29 = lbl_8038812C * ((temp_f31_2 * var_f30) + ((temp_f0 * var_f8) + (temp_f13 * var_f2)));
    var_f30_2 = (((temp_f4 * temp_f4) + (temp_f3_2 * temp_f3_2)) / lbl_80388130) - lbl_80388134;
    temp_f2_2 = (arg1->f_008 * M2C_FIELD(lbl_80385190, f32 *, 0x4C)) + ((arg1->f_000 * M2C_FIELD(lbl_80385190, f32 *, 0x44)) + (arg1->f_004 * M2C_FIELD(lbl_80385190, f32 *, 0x48)));
    if (var_f30_2 > lbl_80388110) {
        var_f30_2 = lbl_80388110;
    }
    if (var_f30_2 < lbl_80388108) {
        var_f30_2 = lbl_80388108;
    }
    temp_f5 = (lbl_80388134 * ((temp_f29 * temp_f13) + -var_f2)) + lbl_80388138;
    arg0->f_020 = ((lbl_80388134 * ((temp_f29 * temp_f0) + -var_f8)) + lbl_8038810C) * (f32) arg3;
    arg0->f_024 = ((lbl_80388134 * ((temp_f29 * temp_f31_2) + -var_f30)) + lbl_8038810C) * (f32) arg4;
    arg0->f_010 = temp_f5;
    arg0->f_014 = temp_f5;
    arg0->f_018 = temp_f5;
    arg0->f_01C = -((var_f30_2 * (temp_f2_2 * temp_f2_2)) - lbl_80388110);
    return 0x43300000;
}