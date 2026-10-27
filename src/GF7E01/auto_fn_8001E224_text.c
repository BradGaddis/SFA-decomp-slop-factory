#include "types.h"

M2C_UNK fn_80078B64();                              /* extern */
M2C_UNK memset(M2C_UNK *, M2C_UNK, M2C_UNK);        /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802A2D20;

void fn_8001E224(void) {
    memset(&lbl_802A2D20, 0, 0xDC);
    fn_80078B64();
}
