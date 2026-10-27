#include "types.h"

s8 fn_8019C480(void *arg0) {
    u8 temp_r4;

    temp_r4 = M2C_FIELD(arg0, u8 *, 0xE);
    if (((s32) temp_r4 == 1) && ((u32) M2C_FIELD(arg0, u32 *, 0xDC) != 0U)) {
        return 2;
    }
    return (s8) temp_r4;
}
