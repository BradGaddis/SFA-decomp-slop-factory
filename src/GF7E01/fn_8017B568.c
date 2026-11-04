#include "types.h"

extern void *lbl_80386AA4;
extern u32 fn_8017C434(s32, u32);

u32 fn_8017B568(u32 arg0) {
    u32 var_r3;
    u8 *temp_r31;

    temp_r31 = lbl_80386AA4;
    if (arg0 >= -0x10U) {
        var_r3 = fn_8017C434(M2C_FIELD(temp_r31, s32 *, 0x10) + 0x90, arg0);
    } else {
        var_r3 = fn_8017C434(M2C_FIELD(temp_r31, s32 *, 8) + 0x90, arg0);
    }
    if (var_r3 == 0) {
        var_r3 = (u32) (temp_r31 + 0x14);
    }
    return var_r3;
}
