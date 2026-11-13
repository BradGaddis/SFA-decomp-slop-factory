#include "types.h"
f32 fn_8015EFD0();
f32 fn_8015F068();
extern u8 *lbl_80385190;
extern f32 lbl_80388108;
extern const f32 lbl_8038810C;
extern const f32 lbl_80388110;
extern const f32 lbl_8038812C;
extern volatile f32 lbl_80388130;
extern f32 lbl_80388134;
extern f32 lbl_80388138;

void fn_80074E40(u8 *arg0, u8 *arg1, s32 arg2, s32 arg3, s32 arg4)
{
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

  temp_f1 = fn_8015EFD0(arg2);
     /* add `extern f32 fn_8015F068(s32);` at file scope if retail shows a bare `bl` with no conversion */
     temp_f31 = fn_8015F068(arg2);
    temp_f3 = (*(f32 *)((u8 *)(arg1) + 0x0));
    temp_f9 = (*(f64 *)((u8 *)(arg1) + 0x8));
    temp_f2 = (*(f32 *)((u8 *)(arg0) + 0x4)) - (*(f32 *)((u8 *)(lbl_80385190) + 0x4));
    temp_f0 = (temp_f9 * temp_f31) + (temp_f3 * temp_f1);
    temp_f8 = (*(f32 *)((u8 *)(arg0) + 0x0)) - (*(f32 *)((u8 *)(lbl_80385190) + 0x0));
    temp_f13 = (*(f32 *)((u8 *)(arg1) + 0x4));
    temp_f30 = (*(f64 *)((u8 *)(arg0) + 0x8)) - (*(f64 *)((u8 *)(lbl_80385190) + 0x8));
    temp_f31_2 = (temp_f9 * temp_f1) - (temp_f3 * temp_f31);
    temp_f1_2 = (temp_f30 * temp_f30) + ((temp_f8 * temp_f8) + (temp_f2 * temp_f2));
    if (temp_f1_2 > lbl_80388108) {
        temp_f1_3 = (f32) __frsqrte(temp_f1_2);
        var_f8 = temp_f8 * temp_f1_3;
        var_f2 = temp_f2 * temp_f1_3;
        var_f30 = temp_f30 * temp_f1_3;
    } else {
        var_f8 = (*(f32 *)((u8 *)(lbl_80385190) + 0x44));
        var_f2 = (*(f32 *)((u8 *)(lbl_80385190) + 0x48));
        var_f30 = (*(f32 *)((u8 *)(lbl_80385190) + 0x4C));
    }
    temp_f4 = (*(f32 *)((u8 *)(arg0) + 0x0));
    temp_f3_2 = (*(f64 *)((u8 *)(arg0) + 0x8));
  temp_f29 = lbl_8038812C * ((temp_f31_2 * var_f30) + ((temp_f0 * var_f8) + (temp_f13 * var_f2)));
   var_f30_2 = (((temp_f4 * temp_f4) + (temp_f3_2 * temp_f3_2)) / lbl_80388130) - lbl_80388134;
    temp_f2_2 = ((*(f64 *)((u8 *)(arg1) + 0x8)) * (*(f32 *)((u8 *)(lbl_80385190) + 0x4C))) + (((*(f32 *)((u8 *)(arg1) + 0x0)) * (*(f32 *)((u8 *)(lbl_80385190) + 0x44))) + ((*(f32 *)((u8 *)(arg1) + 0x4)) * (*(f32 *)((u8 *)(lbl_80385190) + 0x48))));
    if (var_f30_2 > lbl_80388110) {
        var_f30_2 = lbl_80388110;
    }
    if (var_f30_2 < lbl_80388108) {
        var_f30_2 = lbl_80388108;
    }
    temp_f5 = (lbl_80388134 * ((temp_f29 * temp_f13) + -var_f2)) + lbl_80388138;
    (*(f32 *)((u8 *)(arg0) + 0x20)) = (f32) (((lbl_80388134 * ((temp_f29 * temp_f0) + -var_f8)) + lbl_8038810C) * (f32) arg3);
    (*(f32 *)((u8 *)(arg0) + 0x24)) = (f32) (((lbl_80388134 * ((temp_f29 * temp_f31_2) + -var_f30)) + lbl_8038810C) * (f32) arg4);
    (*(f64 *)((u8 *)(arg0) + 0x10)) = temp_f5;
    (*(u32 *)((u8 *)(arg0) + 0x14)) = temp_f5;
    (*(f32 *)((u8 *)(arg0) + 0x18)) = temp_f5;
    (*(u32 *)((u8 *)(arg0) + 0x1C)) = (f32) -((var_f30_2 * (temp_f2_2 * temp_f2_2)) - lbl_80388110);
}
