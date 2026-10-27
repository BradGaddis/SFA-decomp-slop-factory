#include "types.h"

M2C_UNK memcpy(void *, void *, M2C_UNK, M2C_UNK *); /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802995E0;
__declspec(section ".data") extern M2C_UNK lbl_8029E460;
__declspec(section ".data") extern M2C_UNK lbl_802A074C;

void fn_8001B30C(void) {
    if ((s8) M2C_FIELD(&lbl_802995E0, u8 *, 2) != 0) {
        memcpy((u8 *)&lbl_802A074C + 0x8C, (u8 *)&lbl_8029E460 + 0x8C, 0x1E, &lbl_802A074C);
        memcpy((u8 *)&lbl_802A074C + 0xAA, (u8 *)&lbl_8029E460 + 0xAA, 0x10, &lbl_802A074C);
        memcpy((u8 *)&lbl_802A074C + 0xBA, (u8 *)&lbl_8029E460 + 0xBA, 8, &lbl_802A074C);
        memcpy((u8 *)&lbl_802A074C + 0xC2, (u8 *)&lbl_8029E460 + 0xC2, 3, &lbl_802A074C);
        memcpy((u8 *)&lbl_802A074C + 0xC5, (u8 *)&lbl_8029E460 + 0xC5, 3, &lbl_802A074C);
        M2C_FIELD(&lbl_802A074C, s32 *, 0xD8) = (s32) M2C_FIELD(&lbl_8029E460, s32 *, 0xD8);
    }
}
