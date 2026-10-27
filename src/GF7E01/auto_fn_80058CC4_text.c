#include "types.h"

M2C_UNK fn_8003CE84(M2C_UNK *, void *);             /* extern */
M2C_UNK fn_8003CFD0(M2C_UNK *, void *);             /* extern */
M2C_UNK fn_80177900(M2C_UNK, M2C_UNK);              /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;

void fn_80058CC4(void *arg0) {
    if (((u32) M2C_FIELD(arg0, u32 *, 0x3C) != 0U) && !(M2C_FIELD(&lbl_802A2B60, u16 *, 0x148) & 0x100)) {
        M2C_FIELD(&lbl_802A2B60, u16 *, 0x148) = (u16) (M2C_FIELD(&lbl_802A2B60, u16 *, 0x148) & 0xFFFE);
        fn_80177900(3, 1);
        fn_8003CE84(&lbl_802B2900, arg0);
        fn_8003CFD0(&lbl_802B2900, arg0);
    }
}
