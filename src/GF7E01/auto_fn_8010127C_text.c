#include "types.h"

M2C_UNK fn_800FEFBC(void *, M2C_UNK);                       /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;

void fn_8010127C(void *arg0) {
    if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) != 0) || ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13F) == 1) || (M2C_FIELD(&lbl_802A2B60, u16 *, 0x148) & 0x100) || !(M2C_FIELD(&lbl_802A2B60, u16 *, 0x148) & 1)) {
        fn_800FEFBC(arg0, 0);
    }
}
