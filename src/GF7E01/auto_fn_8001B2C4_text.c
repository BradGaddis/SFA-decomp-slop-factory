#include "types.h"

M2C_UNK memcpy(M2C_UNK *, M2C_UNK *, M2C_UNK);      /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802995E0;
__declspec(section ".data") extern M2C_UNK lbl_8029E460;
__declspec(section ".data") extern M2C_UNK lbl_802A074C;

void fn_8001B2C4(void) {
    if ((s8) M2C_FIELD(&lbl_802995E0, u8 *, 2) != 0) {
        memcpy(&lbl_8029E460, &lbl_802A074C, 0x22EC);
    }
}
