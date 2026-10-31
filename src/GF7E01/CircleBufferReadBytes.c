#include "types.h"

M2C_UNK fn_801EEF48(s32);                           /* extern */
M2C_UNK memcpy();                      /* extern */

u32 CircleBufferReadBytes(u32 arg0, u32 arg1, u32 arg2) {
    u32 temp_r29;
    u32 temp_r4;

    if (arg2 > (u32) M2C_FIELD(arg0, u32 *, 0x10)) {
        return -1U;
    }
    MWEnterCriticalSection(arg0 + 0x18);
    temp_r29 = M2C_FIELD(arg0, u32 *, 0xC) - (M2C_FIELD(arg0, u32 *, 0) - M2C_FIELD(arg0, u32 *, 8));
    if (arg2 < temp_r29) {
        memcpy(arg1, (void *) M2C_FIELD(arg0, u32 *, 0), arg2);
        M2C_FIELD(arg0, u32 *, 0) = (u32) (M2C_FIELD(arg0, u32 *, 0) + arg2);
    } else {
        memcpy(arg1, (void *) M2C_FIELD(arg0, u32 *, 0), temp_r29);
        memcpy(arg1 + temp_r29, M2C_FIELD(arg0, u32 *, 8), arg2 - temp_r29);
        M2C_FIELD(arg0, u32 *, 0) = (u32) ((M2C_FIELD(arg0, u32 *, 8) + arg2) - temp_r29);
    }
    temp_r4 = M2C_FIELD(arg0, u32 *, 8);
    if ((u32) M2C_FIELD(arg0, u32 *, 0xC) == (u32) (M2C_FIELD(arg0, u32 *, 0) - temp_r4)) {
        M2C_FIELD(arg0, u32 *, 0) = temp_r4;
    }
    M2C_FIELD(arg0, s32 *, 0x14) = (s32) (M2C_FIELD(arg0, s32 *, 0x14) + arg2);
    M2C_FIELD(arg0, u32 *, 0x10) = (u32) (M2C_FIELD(arg0, u32 *, 0x10) - arg2);
    fn_801EEF48(arg0 + 0x18);
    return 0U;
}
