#include "types.h"

u32 fn_80003458(s32, M2C_UNK, M2C_UNK);             /* extern */

u32 TRKResetBuffer(u32 arg0, u32 arg1) {
    u32 var_r3;

    var_r3 = arg0;
    M2C_FIELD(var_r3, s32 *, 8) = 0;
    M2C_FIELD(var_r3, s32 *, 0xC) = 0;
    if ((s32) arg1 == 0) {
        var_r3 = fn_80003458(var_r3 + 0x10, 0, 0x880);
    }
    return var_r3;
}
