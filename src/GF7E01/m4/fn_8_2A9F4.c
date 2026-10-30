#include "types.h"

M2C_UNK fn_8_8C24(M2C_UNK *, void *, s32 *, s32 *); /* extern */

void fn_8_2A9F4(u8 *arg0) {
    M2C_UNK sp10;
    s32 spC;
    s32 sp8;

    sp8 = (int)(arg0 + 4);
    spC = M2C_FIELD(arg0, s32 *, 8);
    fn_8_8C24(&sp10, arg0, &spC, &sp8);
}
