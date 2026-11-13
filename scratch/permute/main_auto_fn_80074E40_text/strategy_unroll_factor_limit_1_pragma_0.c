#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern void *__restrict lbl_80385190;
extern const f32 lbl_80388108;
extern const f32 lbl_8038810C;
extern f32 lbl_80388110;
extern f32 lbl_8038812C;
extern const f32 lbl_80388130;
extern f32 lbl_80388134;
extern const f32 lbl_80388138;

u32 fn_80074E40(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7) {
    f32 temp_f0;
    f32 temp_f13;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f29;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f30;
    f32 temp_f31;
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
    u32 temp_ret;

    temp_ret = fn_8015F068(arg2, arg1, farg0);
    temp_f1 = M2C_BITWISE(f32, temp_ret);
    temp_f1_2 = M2C_BITWISE(f32, fn_8015EFD0(arg2, (u32) (u64) temp_ret, temp_f1));
    temp_f3 = M2C_FIELD(arg1, f32 *, 0);
    temp_f9 = M2C_FIELD(arg1, f32 *, 8);
    temp_f2 = M2C_FIELD(arg0, f32 *, 4) - M2C_FIELD(lbl_80385190, f32 *, 4);
    temp_f0 = (temp_f9 * temp_f1) + (temp_f3 * temp_f1_2);
    temp_f8 = M2C_FIELD(arg0, f32 *, 0) - M2C_FIELD(lbl_80385190, f32 *, 0);
    temp_f13 = M2C_FIELD(arg1, f32 *, 4);
    temp_f30 = M2C_FIELD(arg0, f32 *, 8) - M2C_FIELD(lbl_80385190, f32 *, 8);
    temp_f31 = (temp_f9 * temp_f1_2) - (temp_f3 * temp_f1);
    temp_f1_3 = (temp_f30 * temp_f30) + ((temp_f8 * temp_f8) + (temp_f2 * temp_f2));
    if (temp_f1_3 > lbl_80388108) {
        temp_f1_4 = (f32) __frsqrte(temp_f1_3);
        var_f8 = temp_f8 * temp_f1_4;
        var_f2 = temp_f2 * temp_f1_4;
        var_f30 = temp_f30 * temp_f1_4;
    } else {
        var_f8 = M2C_FIELD(lbl_80385190, f32 *, 0x44);
        var_f2 = M2C_FIELD(lbl_80385190, f32 *, 0x48);
        var_f30 = M2C_FIELD(lbl_80385190, f32 *, 0x4C);
    }
    temp_f4 = M2C_FIELD(arg0, f32 *, 0);
    temp_f3_2 = M2C_FIELD(arg0, f32 *, 8);
    temp_f29 = lbl_8038812C * ((temp_f31 * var_f30) + ((temp_f0 * var_f8) + (temp_f13 * var_f2)));
    var_f30_2 = (((temp_f4 * temp_f4) + (temp_f3_2 * temp_f3_2)) / lbl_80388130) - lbl_80388134;
    temp_f2_2 = (M2C_FIELD(arg1, f32 *, 8) * M2C_FIELD(lbl_80385190, f32 *, 0x4C)) + ((M2C_FIELD(arg1, f32 *, 0) * M2C_FIELD(lbl_80385190, f32 *, 0x44)) + (M2C_FIELD(arg1, f32 *, 4) * M2C_FIELD(lbl_80385190, f32 *, 0x48)));
    if (var_f30_2 > lbl_80388110) {
        var_f30_2 = lbl_80388110;
    }
    if (var_f30_2 < lbl_80388108) {
        var_f30_2 = lbl_80388108;
    }
    temp_f5 = (lbl_80388134 * ((temp_f29 * temp_f13) + -var_f2)) + lbl_80388138;
    M2C_FIELD(arg0, f32 *, 0x20) = (f32) (((lbl_80388134 * ((temp_f29 * temp_f0) + -var_f8)) + lbl_8038810C) * (f32) arg3);
    M2C_FIELD(arg0, f32 *, 0x24) = (f32) (((lbl_80388134 * ((temp_f29 * temp_f31) + -var_f30)) + lbl_8038810C) * (f32) arg4);
    M2C_FIELD(arg0, f32 *, 0x10) = temp_f5;
    M2C_FIELD(arg0, f32 *, 0x14) = temp_f5;
    M2C_FIELD(arg0, f32 *, 0x18) = temp_f5;
    M2C_FIELD(arg0, f32 *, 0x1C) = (f32) -((var_f30_2 * (temp_f2_2 * temp_f2_2)) - lbl_80388110);
    return 0x43300000U;
}
