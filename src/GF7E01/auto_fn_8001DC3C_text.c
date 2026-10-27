#include "types.h"

M2C_UNK memset(void *, M2C_UNK, M2C_UNK);           /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802A2D20;
__declspec(section ".data") extern M2C_UNK lbl_802A2DFC;

void fn_8001DC3C(void) {
    memset((u8 *)&lbl_802A2D20 + 0xAE, 0, 4);
    memset((u8 *)&lbl_802A2DFC + 0x3C, 0, 4);
}
