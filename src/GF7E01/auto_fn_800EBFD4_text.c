#include "types.h"

void *fn_8003D1D4(M2C_UNK *, u32, M2C_UNK, M2C_UNK); /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802B2900;

void *fn_800EBFD4(u32 arg0) {
    void *temp_r3;

    if (arg0 == 0U) {
        return NULL;
    }
    temp_r3 = fn_8003D1D4(&lbl_802B2900, arg0, -1, 0x400);
    if (temp_r3 != NULL) {
        M2C_FIELD(temp_r3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3, u16 *, 6) & 0xFFFE);
        M2C_FIELD(temp_r3, s16 *, 0x38) = 0;
        M2C_FIELD(temp_r3, s8 *, 0x3B) = 0;
        M2C_FIELD(temp_r3, s8 *, 0x3C) = 0;
        return temp_r3;
    }
    return NULL;
}
