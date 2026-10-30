#include "types.h"

M2C_UNK fn_8_40EC8(M2C_UNK *, s32, s32 *, s32 *);   /* extern */

void fn_8_9338(s32 arg0, s32 arg1) {
    s32 sp10;
    M2C_UNK spC;
    s32 sp8;

    sp8 = arg1;
    sp10 = arg0 + 0x28;
    fn_8_40EC8(&spC, arg0 + 0x24, &sp10, &sp8);
}
