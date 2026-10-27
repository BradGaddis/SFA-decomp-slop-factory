#include "types.h"

M2C_UNK fn_80016388(M2C_UNK, M2C_UNK);              /* extern */
M2C_UNK fn_80016560(M2C_UNK, M2C_UNK, M2C_UNK);     /* extern */
extern s32 lbl_80386368;
extern u8 lbl_8038636C;

void fn_80105CF8(void) {
    if ((s8) lbl_8038636C == 0) {
        lbl_80386368 = 0;
        lbl_8038636C = 1;
    }
    fn_80016560(6, 1, -1);
    fn_80016388(6, 1);
}
