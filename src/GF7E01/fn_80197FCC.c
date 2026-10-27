#include "types.h"

u32 fn_8019C3BC(s32);                               /* extern */
s32 fn_8019C3C4(s32);                               /* extern */

u32 fn_80197FCC(u32 arg0) {
    u8 temp_r0;

    if ((fn_8019C3C4(M2C_FIELD(arg0, s32 *, 4)) > 0) && ((temp_r0 = M2C_FIELD(arg0, u8 *, 1), (((s8) temp_r0 == 2) != 0)) || ((s8) temp_r0 == 3))) {
        return fn_8019C3BC(M2C_FIELD(arg0, s32 *, 4));
    }
    return 0U;
}
