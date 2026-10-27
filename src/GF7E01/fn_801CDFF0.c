#include "types.h"

s32 fn_801CDFF0(void *arg0) {
    if ((s32) M2C_FIELD(arg0, s32 *, 0x78) != 0) {
        return M2C_FIELD(arg0, s32 *, 0x80) + (M2C_FIELD(arg0, s32 *, 0x7C) * 0x64);
    }
    return 0;
}
