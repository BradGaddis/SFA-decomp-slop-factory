#include "types.h"

void *fn_8003D1D4(M2C_UNK *, s32, M2C_UNK, M2C_UNK); /* extern */
extern void fn_800924A4();
extern void fn_800924DC();
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern const M2C_UNK lbl_8038863C;

void fn_800925BC(s32 arg0) {
    void *temp_r3;

    temp_r3 = fn_8003D1D4(&lbl_802B2900, arg0, -1, 0x3C);
    if (temp_r3 != NULL) {
        M2C_FIELD(temp_r3, s16 *, 0xE) = 0x3C;
        M2C_FIELD(temp_r3, M2C_UNK **, 0x1C) = (int *)(&lbl_8038863C);
        M2C_FIELD(temp_r3, M2C_UNK **, 0x20) = (int *)(&fn_800924DC);
        M2C_FIELD(temp_r3, M2C_UNK **, 0x28) = (int *)(&fn_800924A4);
        M2C_FIELD(temp_r3, s16 *, 0x38) = -1;
        M2C_FIELD(temp_r3, s16 *, 0x3A) = 5;
    }
}
