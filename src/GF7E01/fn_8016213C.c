#include "types.h"

extern const f32 lbl_8038AC50;

void fn_8016213C(u32 arg0, u32 arg1, f32 farg0) {
    u32 temp_r31;
    u32 var_r3;

    temp_r31 = fn_80169320(arg0);
    if (temp_r31 != 0) {
        var_r3 = fn_80169320(arg1);
        if (var_r3 != 0) {
            fn_80163878(temp_r31, var_r3, 0U, farg0, lbl_8038AC50);
        }
    }
}
