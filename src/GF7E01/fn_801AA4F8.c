#include "types.h"

M2C_UNK fn_801A8CE4(s32, s32 *);                    /* extern */
M2C_UNK fn_801A8D30();                              /* extern */
M2C_UNK memset(M2C_UNK *, M2C_UNK, M2C_UNK);        /* extern */
__declspec(section ".data") extern s32 lbl_8035E6B0;
__declspec(section ".data") extern M2C_UNK lbl_8035E6B4;

void fn_801AA4F8(void) {
    s32 temp_r3;

    fn_801A8D30();
    if ((s32) lbl_8035E6B0 == 0) {
        memset(&lbl_8035E6B4, 0, 0x4000);
    }
    temp_r3 = lbl_8035E6B0;
    lbl_8035E6B0 = temp_r3 + 1;
    fn_801A8CE4(temp_r3, &lbl_8035E6B0);
}
