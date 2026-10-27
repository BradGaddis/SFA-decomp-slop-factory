#include "types.h"

M2C_UNK fn_801A8CE4();                              /* extern */
M2C_UNK fn_801A8D30();                              /* extern */
M2C_UNK memset(M2C_UNK *, M2C_UNK, M2C_UNK);        /* extern */
__declspec(section ".data") extern s32 lbl_803626B8;
__declspec(section ".data") extern M2C_UNK lbl_803626BC;

void fn_801AA57C(void) {
    s32 temp_r0;

    fn_801A8D30();
    temp_r0 = lbl_803626B8 - 1;
    lbl_803626B8 = temp_r0;
    if (temp_r0 == 0) {
        memset(&lbl_803626BC, 0, 0xC00);
    }
    fn_801A8CE4();
}
