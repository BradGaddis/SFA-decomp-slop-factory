#include "types.h"

M2C_UNK fn_8003CE84(M2C_UNK *, s32);                /* extern */
M2C_UNK fn_8003CFD0(M2C_UNK *, s32);                /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern u32 lbl_803853A0;

void fn_8007211C(s32 arg0) {
    if ((u32) lbl_803853A0 == 0U) {
        fn_8003CE84(&lbl_802B2900, arg0);
        fn_8003CFD0(&lbl_802B2900, arg0);
    }
}
