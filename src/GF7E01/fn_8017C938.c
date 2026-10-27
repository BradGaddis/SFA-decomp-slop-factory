#include "types.h"

u32 fn_8017D24C(u32);                               /* extern */

u32 fn_8017C938(u32 arg0, u32 arg1) {
    u32 temp_r3;

    temp_r3 = fn_80181684(arg0, fn_8017D24C(arg1));
    if (temp_r3 == 0) {
        return 0U;
    }
    M2C_FIELD(temp_r3, u32 *, -0x14) = arg1;
    M2C_FIELD(arg1, u32 *, 0x1C) = temp_r3;
    return 1U;
}
