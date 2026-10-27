#include "types.h"

s32 *fn_8003D1D4(M2C_UNK *, s32, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK fn_800E7584(s32 *, s32);                    /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern M2C_UNK lbl_80386184;

s32 *fn_800D134C(s32 arg0, s32 arg1) {
    s32 *temp_r3;
    s32 var_r0;

    temp_r3 = fn_8003D1D4(&lbl_802B2900, arg0, -1, 0x400);
    if (temp_r3 != NULL) {
        fn_800E7584(temp_r3, arg1);
    }
    M2C_FIELD(&lbl_80386184, s32 **, 0) = temp_r3;
    if (temp_r3 != NULL) {
        var_r0 = *temp_r3;
    } else {
        var_r0 = -1;
    }
    M2C_FIELD(&lbl_80386184, s32 *, 4) = var_r0;
    return temp_r3;
}
