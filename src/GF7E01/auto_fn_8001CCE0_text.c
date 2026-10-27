#include "types.h"

M2C_UNK memcpy(M2C_UNK *, M2C_UNK *, M2C_UNK);      /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8029E460;
extern M2C_UNK lbl_80386EB0;

void fn_8001CCE0(s32 *arg0) {
    if (arg0 != NULL) {
        *arg0 = 0x22EC;
    }
    memcpy(&lbl_8029E460, &lbl_80386EB0, 4);
    M2C_FIELD(&lbl_8029E460, s32 *, 4) = 0x22EC;
}
