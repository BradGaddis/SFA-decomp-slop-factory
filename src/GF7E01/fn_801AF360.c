#include "types.h"

M2C_UNK memset(M2C_UNK *, M2C_UNK, M2C_UNK);        /* extern */
__declspec(section ".data") extern M2C_UNK lbl_80365C58;

void fn_801AF360(void) {
    memset(&lbl_80365C58, 0, 0x26C);
    M2C_FIELD(&lbl_80365C58, s32 *, 8) = 8;
    M2C_FIELD(&lbl_80365C58, s32 *, 4) = 0;
}
