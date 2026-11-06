#include "types.h"

extern s32 fn_80177514(s32, s32, s32, s32);
extern s32 fn_801EFB1C(f32);
extern s32 lbl_80386A50;
extern s32 lbl_80386A54;
extern s32 lbl_80386A58;
extern s32 lbl_80386A5C;

s32 fn_801773A8(s32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7, f32 farg8, f32 farg9, f32 farg10, f32 farg11, f32 farg12, f32 arg_sp0, f32 arg_sp4, f32 arg_sp8, f32 arg_spC, f32 arg_sp10, f32 arg_sp14, f32 arg_sp18, f32 arg_sp1C, f32 arg_sp20, f32 arg_sp24, f32 arg_sp28, f32 arg_sp2C, f32 arg_sp30, f32 arg_sp34, f32 arg_sp38, f32 arg_sp3C, f32 arg_sp40, f32 arg_sp44) {
    s32 temp_r3_4;
    s32 temp_r3_3;
    s32 temp_r3_2;
    s32 temp_r3;

    temp_r3 = fn_801EFB1C(farg0);
    lbl_80386A5C = temp_r3;
    temp_r3_2 = fn_801EFB1C(farg1);
    lbl_80386A58 = temp_r3_2;
    temp_r3_3 = fn_801EFB1C(farg2);
    lbl_80386A54 = lbl_80386A5C + temp_r3_3;
    temp_r3_4 = fn_801EFB1C(farg3);
    lbl_80386A50 = lbl_80386A58 + temp_r3_4;
    return fn_80177514(temp_r3, temp_r3_2, temp_r3_3, temp_r3_4);
}
