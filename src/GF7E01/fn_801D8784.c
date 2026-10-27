#include "types.h"

s32 fn_801D8784(void *arg0) {
    if ((u32) (M2C_FIELD(arg0, s32 *, 0x48) - 1) > 3U) {
        return 1;
    }
    return M2C_FIELD(arg0, s32 *, 0x44) == 0;
}
