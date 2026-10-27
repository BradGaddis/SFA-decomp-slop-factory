#include "types.h"

M2C_UNK fn_8001DD64();                              /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802A2D20;

void fn_8001D4C4(void) {
    if ((u8) M2C_FIELD(&lbl_802A2D20, u8 *, 0xA8) == 0) {
        fn_8001DD64();
    }
}
