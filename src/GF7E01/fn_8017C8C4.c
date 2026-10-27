#include "types.h"

u32 fn_8017C8C4(u32 arg0, u32 arg1) {
    if (arg1 < 0x20U) {
        return 0U;
    }
    M2C_FIELD(arg0, u32 *, 0x40) = fn_8015FFD4(arg1);
    if ((u32) M2C_FIELD(arg0, u32 *, 0x40) == 0) {
        return 0U;
    }
    M2C_FIELD(arg0, u32 *, 0x44) = arg1;
    fn_80181658(arg0);
    return 1U;
}
