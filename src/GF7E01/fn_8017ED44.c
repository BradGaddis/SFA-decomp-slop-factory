#include "types.h"

u32 fn_8017ED44(u32 arg0, u32 arg1) {
    if (arg1 != 0) {
        M2C_FIELD(arg0, u32 *, 0) = fn_801777F8(arg1 * 0x10);
    }
    M2C_FIELD(arg0, u32 *, 8) = arg1;
    fn_8017ED98(arg0);
    return 1U;
}
