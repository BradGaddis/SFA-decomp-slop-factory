#include "types.h"

u32 fn_80196AC8(u32 arg0, u32 arg1, f32 farg0) {
    u32 var_r3;

    var_r3 = fn_80169320((s32) arg0);
    if (var_r3 != 0) {
        var_r3 = fn_801626CC(var_r3, ((s32) (-(s32) arg1 | arg1) >> 0x1F) + 2, farg0);
    }
    return var_r3;
}
