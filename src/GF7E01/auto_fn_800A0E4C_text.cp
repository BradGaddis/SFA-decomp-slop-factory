#include "types.h"

extern "C" {
extern u32 lbl_80385FC8;
extern u32 lbl_80385FCC;
extern u32 lbl_80385FD0;
extern u32 lbl_80385FD4;
extern "C" void fn_80090060(u32, u32);
extern "C" u32 fn_80090154(u32, u32, u32);
}

extern "C" u32 fn_800A0E4C(u32 arg0, u32 arg1) {
    u32 var_r30;
    u32 var_r31;
    u32 temp_r3;

    var_r31 = arg1;
    var_r30 = arg0;

    if (lbl_80385FC8 == 0) {
        return 0U;
    }
    if (lbl_80385FCC != 0) {
        if (lbl_80385FCC != 0) {
            fn_80090060(lbl_80385FCC, 0x1EU);
            lbl_80385FCC = 0;
        }
    }
    lbl_80385FD0 = var_r30;
    if ((s32) var_r31 == -1) {
        var_r31 = lbl_80385FD4 ? 0 : 1;
    }
    lbl_80385FD4 = var_r31;
    temp_r3 = fn_80090154(lbl_80385FC8, var_r30, var_r31);
    lbl_80385FCC = temp_r3;
    return temp_r3;
}
