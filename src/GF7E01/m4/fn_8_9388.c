#include "types.h"

s32 fn_8_9388(void *arg0, s32 arg1) {
    if ((arg1 < 0) || (arg1 >= (s32) M2C_FIELD(arg0, s32 *, 0x10))) {
        return 0;
    }
    return M2C_FIELD(arg0, s32 *, 0x14) + (arg1 * 0x30);
}
