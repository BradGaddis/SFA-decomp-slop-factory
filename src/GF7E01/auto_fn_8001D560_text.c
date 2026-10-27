#include "types.h"

M2C_UNK fn_8001E078();                              /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802A2D20;

void fn_8001D560(void) {
    if ((u8) M2C_FIELD(&lbl_802A2D20, u8 *, 0xA8) == 0) {
        fn_8001E078();
    }
}
