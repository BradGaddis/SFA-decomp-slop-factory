#include "types.h"

extern "C" {
extern const volatile f32 lbl_80387308;
extern "C" u32 fn_8015F100(f32, f32);
}

extern "C" u32 fn_80031F94(f32 farg0, f32 farg1) {
    f32 temp_f0;
    f32 var_f1;
    f32 var_f2;
    s32 var_r31;
    u32 var_r3;

    var_f1 = farg0;
    var_f2 = farg1;
    var_r31 = 0;
    if (var_f2 < lbl_80387308) {
        var_f2 = -var_f2;
        var_r31 |= 1;
    }
    if (var_f1 < lbl_80387308) {
        var_f1 = -var_f1;
        var_r31 |= 2;
    }
    if (var_f1 > var_f2) {
        temp_f0 = var_f2;
        var_r31 |= 4;
        var_f2 = var_f1;
        var_f1 = temp_f0;
    }
    if (lbl_80387308 == var_f2) {
        return 0U;
    }
    var_r3 = fn_8015F100(var_f1 / var_f2, var_f2);
    if (var_r31 & 4) {
        var_r3 = 0x4000 - var_r3;
    }
    if (var_r31 & 1) {
        var_r3 = 0x8000 - var_r3;
    }
    if (var_r31 & 2) {
        var_r3 = (u32) -(s32) var_r3;
    }
    return var_r3;
}
