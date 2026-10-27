#include "types.h"

M2C_UNK fn_80024BB0(void *, M2C_UNK);               /* extern */
s16 fn_80067D2C(s32, s32, M2C_UNK, void *, s32);    /* extern */

void fn_80025FD0(u8 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    if (arg1 >= 0) {
        if (!(M2C_FIELD(arg0, u16 *, 6) & 2)) {
            fn_80024BB0(arg0 + 0xC0, 0);
        }
        M2C_FIELD(arg0, s16 *, 0xDC) = fn_80067D2C(arg1, arg2, 0, arg0 + 0x40, arg3 | 0x1800);
        M2C_FIELD(arg0, u16 *, 0xC8) = (u16) (M2C_FIELD(arg0, u16 *, 0xC8) | 0x2000);
    }
}
