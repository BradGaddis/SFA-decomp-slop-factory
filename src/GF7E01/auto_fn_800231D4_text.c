#include "types.h"

M2C_UNK fn_80026060();                              /* extern */
M2C_UNK fn_8005DF68(M2C_UNK, s32, s32, s32, M2C_UNK); /* extern */

void fn_800231D4(s32 arg0) {
    fn_80026060();
    fn_8005DF68(6, arg0 + 0x80, arg0 + 0x17C, arg0, 0xA);
}
