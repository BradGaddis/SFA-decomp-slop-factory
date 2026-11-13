#include "types.h"

extern const f32 lbl_80387088;

u32 fn_80025624(u32 arg0, u32 arg1, f32 farg0, f32 farg1) {
    s8 sp1A;
    u32 sp40;
    u32 sp24;
    u32 sp20;
    u32 sp1C;
    u32 sp30;
    u32 sp2C;
    u32 sp28;
    u32 sp44;
    M2C_UNK sp14;
    M2C_UNK sp8;
    f32 var_f31;
    u32 var_r31;
    u32 var_r3;

    fn_8015E8A8(&sp8, arg0 + 0x10, arg0 + 4);
    var_f31 = M2C_BITWISE(f32, fn_8015ECE4(0, 0, 0, 0));
    var_r31 = fn_800259EC(arg0, arg1, M2C_BITWISE(f32, fn_8015E904(&sp8, &sp8)));
    if (var_r31 != 0) {
        var_f31 *= M2C_FIELD(arg1, f32 *, 4);
    }
    0;
    if (M2C_BITWISE(f32, fn_80061F84(arg0 + 4, (u32) &sp8, (u32) &sp14, M2C_FIELD(arg0, u32 *, 0), 0x2810U, M2C_FIELD(arg0, f32 *, 0x1C), var_f31, 0, 0, 0)) == lbl_80387088) {
        var_r31 = (u32) sp44;
        M2C_FIELD(arg1, u32 *, 0) = var_r31;
        M2C_FIELD(arg1, f32 *, 8) = sp28;
        M2C_FIELD(arg1, f32 *, 0xC) = sp2C;
        M2C_FIELD(arg1, f32 *, 0x10) = sp30;
        M2C_FIELD(arg1, f32 *, 0x14) = sp1C;
        M2C_FIELD(arg1, f32 *, 0x18) = sp20;
        M2C_FIELD(arg1, f32 *, 0x1C) = sp24;
        M2C_FIELD(arg1, f32 *, 4) = (f32) ((var_f31 - sp40) / var_f31);
        M2C_FIELD(arg1, s8 *, 0x20) = (s8) sp1A;
        if ((var_r31 == 0) || !(M2C_FIELD(var_r31, u8 *, 5) & 2)) {
            var_r31 = -1U;
        }
    } else if (var_r31 != 0) {

    } else {
        var_r31 = 0;
    }
    var_r3 = var_r31;
    if ((s32) var_r31 == -1) {
        var_r3 = 0;
    }
}
