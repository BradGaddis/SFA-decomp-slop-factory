#include "types.h"

M2C_UNK fn_800FD76C(M2C_UNK, M2C_UNK);              /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;

void fn_800FE30C(M2C_UNK arg0) {
    if ((M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) != 0) || (M2C_FIELD(&lbl_802A2B60, u8 *, 0x13F) == 1) || (M2C_FIELD(&lbl_802A2B60, u16 *, 0x148) & 0x100) || !(M2C_FIELD(&lbl_802A2B60, u16 *, 0x148) & 1)) {
        fn_800FD76C(arg0, 0);
    }
}
