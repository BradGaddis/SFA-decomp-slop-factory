#include "types.h"

M2C_UNK fn_8003CE84(M2C_UNK *, u32);                /* extern */
M2C_UNK fn_8003CFD0(M2C_UNK *, u32);                /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
__declspec(section ".data") extern M2C_UNK lbl_802B2B00;

void fn_8003E504(s32 arg0) {
    u32 temp_r29;

    if (arg0 < 5) {
        temp_r29 = ((s32 *) &lbl_802B2B00)[arg0];
        if (temp_r29 != 0U) {
            fn_8003CE84(&lbl_802B2900, temp_r29);
            fn_8003CFD0(&lbl_802B2900, temp_r29);
            ((s32 *) &lbl_802B2B00)[arg0] = 0;
        }
    }
}
