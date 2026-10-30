#include "types.h"

s32 fn_8_3A2C0(s32, s32 *);                         /* extern */
M2C_UNK fn_8_4131C(M2C_UNK *, s32, s32 *, s32);     /* extern */

void fn_8_26AF4(s32 arg0, s32 arg1) {
    s32 sp10;
    M2C_UNK spC;
    s32 sp8;
    s32 temp_r6;

    sp8 = arg1;
    temp_r6 = fn_8_3A2C0(arg0 + 0x150, &sp8);
    sp10 = arg0 + 0x148;
    fn_8_4131C(&spC, arg0 + 0x144, &sp10, temp_r6 + 0x14);
}
