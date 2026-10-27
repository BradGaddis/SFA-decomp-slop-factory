#include "types.h"

M2C_UNK fn_800D5E48();                               /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8025ACA0;
__declspec(section ".data") extern M2C_UNK lbl_802D28C0;

void fn_800D6560(void *arg0, u8 *arg1) {
    if (arg1 != NULL) {
        M2C_FIELD(arg0, u8 **, 0xE0) = arg1;
        M2C_FIELD(arg0, u8 **, 0xE4) = arg1 + 0x30;
    } else {
        M2C_FIELD(arg0, M2C_UNK **, 0xE0) = &lbl_8025ACA0;
        M2C_FIELD(arg0, M2C_UNK **, 0xE4) = &lbl_802D28C0;
    }
    M2C_FIELD(arg0, u16 *, 0x44) = (u16) (M2C_FIELD(arg0, u16 *, 0x44) & 0xFFFFFF7F);
    fn_800D5E48();
}
