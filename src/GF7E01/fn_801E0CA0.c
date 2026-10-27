#include "types.h"

s32 fn_801E0CA0(void *arg0) {
    s32 temp_r3;
    u32 temp_r5;

    if ((s32) (M2C_FIELD(arg0, s32 *, 0xC) == 2) == 1) {
        return 0;
    }
    temp_r5 = M2C_FIELD(arg0, u32 *, 0x190);
    if (temp_r5 == 0) {
        return 0;
    }
    temp_r3 = fn_801DBA18(M2C_FIELD(arg0, u32 *, 0x40), 2U, temp_r5, 0U);
    return (s32) (-temp_r3 | temp_r3) >> 0x1F;
}
