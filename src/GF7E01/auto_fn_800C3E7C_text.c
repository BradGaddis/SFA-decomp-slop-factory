#include "types.h"

M2C_UNK memcpy(M2C_UNK *, s32, M2C_UNK);            /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802D2590;

void fn_800C3E7C(s32 *arg0) {
    memcpy(&lbl_802D2590, *arg0, 0x140);
}
