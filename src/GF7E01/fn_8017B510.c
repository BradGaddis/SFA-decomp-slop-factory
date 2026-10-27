#include "types.h"

extern s32 lbl_80386AA0;
extern u32 lbl_80386AA4;

u32 fn_8017B510(u32 arg0, u32 arg1) {
    u32 var_r5;
    u32 var_r6;

    var_r6 = arg0;
    if (arg0 < 0x10000000U) {
        var_r6 += lbl_80386AA0;
    }
    var_r5 = arg1;
    if (arg1 < 0x10000000U) {
        var_r5 = arg1 + lbl_80386AA0;
    }
    return fn_8017E0C0(lbl_80386AA4, var_r6, var_r5);
}
