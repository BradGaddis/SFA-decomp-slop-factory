#include "types.h"

void *fn_8003D1D4(M2C_UNK *, s32, M2C_UNK, M2C_UNK); /* extern */
extern void fn_8001AFC0();
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern void *lbl_80385C70;

void fn_8001AF74(s32 arg0) {
    void *temp_r3;

    temp_r3 = fn_8003D1D4(&lbl_802B2900, arg0, -1, 0x38);
    if (temp_r3 != NULL) {
        M2C_FIELD(temp_r3, M2C_UNK **, 0x28) = (int *)(&fn_8001AFC0);
        lbl_80385C70 = temp_r3;
    }
}
