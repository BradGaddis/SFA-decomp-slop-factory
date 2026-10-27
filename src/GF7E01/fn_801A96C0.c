#include "types.h"

M2C_UNK fn_801A8CE4(s32, s32 *);                    /* extern */
M2C_UNK fn_801A8D30();                              /* extern */
M2C_UNK memset(M2C_UNK *, M2C_UNK, M2C_UNK);        /* extern */
__declspec(section ".data") extern s32 lbl_8035E228;
__declspec(section ".data") extern M2C_UNK lbl_8035E22C;

void fn_801A96C0(void) {
    s32 temp_r3;

    fn_801A8D30();
    if ((s32) lbl_8035E228 == 0) {
        memset(&lbl_8035E22C, 0, 0x480);
    }
    temp_r3 = lbl_8035E228;
    lbl_8035E228 = temp_r3 + 1;
    fn_801A8CE4(temp_r3, &lbl_8035E228);
}
