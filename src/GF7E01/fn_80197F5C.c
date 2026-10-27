#include "types.h"

s32 fn_8019C3C4(u32);                               /* extern */

u32 fn_80197F5C(u32 arg0, u32 arg1) {
    u8 temp_r0;

    if ((fn_8019C3C4(M2C_FIELD(arg0, u32 *, 4)) > 0) && ((temp_r0 = M2C_FIELD(arg0, u8 *, 1), (((s8) temp_r0 == 2) != 0)) || ((s8) temp_r0 == 3))) {
        return fn_8019C3AC(M2C_FIELD(arg0, u32 *, 4), arg1);
    }
    return -0x80U;
}
