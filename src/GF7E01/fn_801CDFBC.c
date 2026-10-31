#include "types.h"

s32 fn_801CDFBC(u8 *arg0) {
    void *__restrict temp_r3;

    temp_r3 = arg0 + 0xD4;
    if ((s32) M2C_FIELD(arg0, s32 *, 0x78) == 0) {
        return -1;
    }
    if ((s32) M2C_FIELD(temp_r3, s32 *, 0x14) != 0) {
        return M2C_FIELD(temp_r3, s32 *, 0x18);
    }
    return -1;
}
