#include "types.h"

M2C_UNK memcpy(void *, M2C_UNK *, M2C_UNK, M2C_UNK *); /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802D1920;
__declspec(section ".data") extern M2C_UNK lbl_802D19A0;

void fn_800A719C(s32 arg0, s32 arg1) {
    if (arg0 >= 0) {
        M2C_FIELD(&lbl_802D1920, s32 *, 4) = arg0;
    }
    if (arg1 >= 0) {
        M2C_FIELD(&lbl_802D1920, s32 *, 8) = arg1;
    }
    M2C_FIELD(&lbl_802D1920, s32 *, 0xC) = (s32) M2C_FIELD(&lbl_802D1920, s32 *, 4);
    memcpy((u8 *)&lbl_802D1920 + 0x2C, &lbl_802D19A0, 0x30, &lbl_802D1920);
}
