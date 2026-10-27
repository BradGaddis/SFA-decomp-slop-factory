#include "types.h"

M2C_UNK fn_801A8CE4();                              /* extern */
M2C_UNK fn_801A8D30();                              /* extern */
M2C_UNK memset(M2C_UNK *, M2C_UNK, M2C_UNK);        /* extern */
__declspec(section ".data") extern s32 lbl_8035E228;
__declspec(section ".data") extern M2C_UNK lbl_8035E22C;

void fn_801A9670(void) {
    s32 temp_r0;

    fn_801A8D30();
    temp_r0 = lbl_8035E228 - 1;
    lbl_8035E228 = temp_r0;
    if (temp_r0 == 0) {
        memset(&lbl_8035E22C, 0, 0x480);
    }
    fn_801A8CE4();
}
