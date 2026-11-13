#include "types.h"

extern const f32 lbl_8038A8F8;

u32 fn_80126A4C(f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4) {
    f32 sp18;
    f32 sp14;
    f32 sp10;
    f32 temp_f1;
    f32 temp_f3;
    f32 temp_f4;
    f32 var_f2;
    u32 b0;

    u32 saved_reg_f31;
    u32 saved_reg_lr;
    var_f2 = farg1;
    M2C_FIELD(((u8 *)0), s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(((u8 *)0), f64 *, -0x10) = (f64) saved_reg_f31;
    temp_f4 = M2C_FIELD(((u8 *)0), f32 *, 4);
    sp10 = *((u8 *)0) - *((u8 *)0);
    temp_f3 = temp_f4 - M2C_FIELD(((u8 *)0), f32 *, 4);
    sp18 = M2C_FIELD(((u8 *)0), f32 *, 8) - M2C_FIELD(((u8 *)0), f32 *, 8);
    sp14 = temp_f3;
    if (var_f2 < lbl_8038A8F8) {
        var_f2 = -var_f2;
    }
    temp_f1 = sp14;
    if (temp_f1 < -var_f2) {
        return 0xAU;
    }
    if (temp_f1 > var_f2) {
        return 0xBU;
    }
    sp14 = lbl_8038A8F8;
    if (M2C_BITWISE(f32, fn_8015ECE4(temp_f1, var_f2, temp_f3, temp_f4)) > farg0) {
        return 1U;
    }
    return -1U;
}
