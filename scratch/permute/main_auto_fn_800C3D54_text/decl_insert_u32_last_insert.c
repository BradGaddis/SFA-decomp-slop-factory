#include "types.h"

extern M2C_UNK fn_801F6028();
extern const f32 lbl_80389174;
extern const f32 lbl_80389178;
extern const f32 lbl_8038917C;
extern const f64 lbl_80389180;
extern u8 lbl_802D2590[];

s32 fn_800C3D54(s32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7, f32 farg8, f32 farg9, f32 farg10, f32 farg11, f32 farg12, f32 arg_sp0, f32 arg_sp4, f32 arg_sp8, f32 arg_spC, f32 arg_sp10, f32 arg_sp14, f32 arg_sp18, f32 arg_sp1C, f32 arg_sp20, f32 arg_sp24, f32 arg_sp28, f32 arg_sp2C, f32 arg_sp30, f32 arg_sp34, f32 arg_sp38, f32 arg_sp3C, f32 arg_sp40, f32 arg_sp44) {
    f32 temp_f31;
    f32 var_f29;
    s32 temp_r3;
    s32 var_r30;
    u8 *var_r29;
    u32 b0;

    if (arg0 == 0) {
        return M2C_BITWISE(s32, lbl_80389174);
    }
    var_f29 = lbl_80389174;
    var_r29 = lbl_802D2590;
    temp_f31 = lbl_80389178;
    var_r30 = 0;
    do {
        temp_r3 = fn_801F6028(*var_r29);
        var_r30 += 1;
        var_r29 += 4;
        var_f29 += (f32) temp_r3 / temp_f31;
    } while (var_r30 < 0x50);
    return M2C_BITWISE(s32, ((var_f29 / lbl_8038917C) / M2C_FIELD(arg0, f32 *, 0x38)));
}
