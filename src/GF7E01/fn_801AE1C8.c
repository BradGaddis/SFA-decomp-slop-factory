#include "types.h"

M2C_UNK memset(M2C_UNK *, M2C_UNK, M2C_UNK);        /* extern */
__declspec(section ".data") extern M2C_UNK lbl_80365B90;

void fn_801AE1C8(void) {
    memset(&lbl_80365B90, 0, 0xC8);
    M2C_FIELD(&lbl_80365B90, s32 *, 4) = 8;
}
