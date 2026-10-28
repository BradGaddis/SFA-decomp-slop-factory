#include "types.h"

s32 fn_801A18D8(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 0x58) = arg1;
    if (M2C_FIELD(arg0, s32 *, 0x58) > M2C_FIELD(arg0, s32 *, 0x14)) {
        M2C_FIELD(arg0, s32 *, 0x58) = M2C_FIELD(arg0, s32 *, 0x14);
    }
    return M2C_FIELD(arg0, s32 *, 0x58);
}
