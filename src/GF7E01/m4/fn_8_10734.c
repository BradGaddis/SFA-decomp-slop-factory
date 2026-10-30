#include "types.h"

M2C_UNK fn_8_3F7E0(void *, s32, M2C_UNK, s32);      /* extern */

void fn_8_10734(u8 *arg0, s32 arg1) {
    fn_8_3F7E0(arg0 + 0x18, M2C_FIELD(arg0, s32 *, 0x20) + (M2C_FIELD(arg0, s32 *, 0x1C) * 8), 1, arg1);
}
