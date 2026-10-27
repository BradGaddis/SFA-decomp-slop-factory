#include "types.h"

M2C_UNK fn_800A16B4(s32);                           /* extern */
extern s32 lbl_80386150;

void fn_800C6954(void *arg0) {
    fn_800A16B4(M2C_FIELD(arg0, s32 *, 0x58));
    lbl_80386150 = 0;
}
