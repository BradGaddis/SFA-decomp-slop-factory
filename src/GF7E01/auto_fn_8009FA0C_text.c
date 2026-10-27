#include "types.h"

M2C_UNK fn_8018A4E4(M2C_UNK);                       /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;

void fn_8009FA0C(void *arg0) {
    if (M2C_FIELD(&lbl_802A2B60, u16 *, 0x148) & 1) {
        M2C_FIELD(arg0, u16 *, 6) = (u16) (M2C_FIELD(arg0, u16 *, 6) | 0x8000);
        fn_8018A4E4(1);
        return;
    }
    M2C_FIELD(arg0, u16 *, 6) = (u16) (M2C_FIELD(arg0, u16 *, 6) & 0x7FFF);
    fn_8018A4E4(0);
}
