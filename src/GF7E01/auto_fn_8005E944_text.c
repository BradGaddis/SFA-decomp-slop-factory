#include "types.h"

void *fn_8003D1D4(M2C_UNK *, s32, M2C_UNK, M2C_UNK); /* extern */
extern void fn_8005E9A0();
__declspec(section ".data") extern M2C_UNK lbl_802B2900;

void fn_8005E944(s32 arg0, s32 arg1) {
    void *temp_r3;

    temp_r3 = fn_8003D1D4(&lbl_802B2900, arg0, -1, 0x3C);
    if (temp_r3 != NULL) {
        M2C_FIELD(temp_r3, s32 *, 0x38) = arg1;
        M2C_FIELD(temp_r3, M2C_UNK **, 0x28) = (int *)(&fn_8005E9A0);
    }
}
