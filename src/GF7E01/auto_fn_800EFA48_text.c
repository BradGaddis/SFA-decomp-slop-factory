#include "types.h"

M2C_UNK memcpy(void *, s32, s32);                   /* extern */

void fn_800EFA48(u8 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    if (arg1 < 0x14) {
        M2C_FIELD(arg0, s32 *, 0x178) = arg1;
        memcpy(arg0 + 0x34, arg2, arg1 * 4);
        M2C_FIELD(arg0, s32 *, 0x174) = arg3;
    }
}
