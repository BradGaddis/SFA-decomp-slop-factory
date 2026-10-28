#include "types.h"

u32 fn_8017C2FC(u32 arg0) {
    u32 var_r3;

    var_r3 = M2C_FIELD(arg0, u32 *, 0);
    if (var_r3 != 0) {
        var_r3 = fn_801778D0(var_r3);
    }
    M2C_FIELD(arg0, u32 *, 0) = 0U;
    M2C_FIELD(arg0, s32 *, 8) = 0;
    return var_r3;
}
