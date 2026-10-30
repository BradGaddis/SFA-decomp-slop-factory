#include "types.h"

M2C_UNK fn_8_39790(M2C_UNK *, void *, s32 *);       /* extern */

void fn_8_249B4(u8 *arg0) {
    s32 spC;
    M2C_UNK sp8;

    spC = M2C_FIELD(arg0, s32 *, 0x138);
    fn_8_39790(&sp8, arg0 + 0x134, &spC);
}
