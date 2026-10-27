#include "types.h"

M2C_UNK memset(M2C_UNK *, M2C_UNK, M2C_UNK, s32, s32 *); /* extern */
__declspec(section ".data") extern s32 lbl_8034DA78;
__declspec(section ".data") extern M2C_UNK lbl_8034E448;

void fn_8019F80C(void) {
    s32 temp_r6;

    temp_r6 = lbl_8034DA78;
    lbl_8034DA78 = temp_r6 + 1;
    memset(&lbl_8034E448, 0, 0x17C0, temp_r6, &lbl_8034DA78);
}
