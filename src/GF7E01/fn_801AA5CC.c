#include "types.h"

M2C_UNK fn_801A8CE4(s32, s32 *);                    /* extern */
M2C_UNK fn_801A8D30();                              /* extern */
M2C_UNK memset(M2C_UNK *, M2C_UNK, M2C_UNK);        /* extern */
__declspec(section ".data") extern s32 lbl_803626B8;
__declspec(section ".data") extern M2C_UNK lbl_803626BC;

void fn_801AA5CC(void) {
    s32 temp_r3;

    fn_801A8D30();
    if ((s32) lbl_803626B8 == 0) {
        memset(&lbl_803626BC, 0, 0xC00);
    }
    temp_r3 = lbl_803626B8;
    lbl_803626B8 = temp_r3 + 1;
    fn_801A8CE4(temp_r3, &lbl_803626B8);
}
