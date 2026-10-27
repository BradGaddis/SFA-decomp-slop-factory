#include "types.h"

M2C_UNK memcpy(void *, M2C_UNK *, M2C_UNK, M2C_UNK *); /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802D1920;
__declspec(section ".data") extern M2C_UNK lbl_802D19A0;

void fn_800A70F4(f32 farg0, f32 farg1) {
    M2C_FIELD(&lbl_802D1920, f32 *, 0x18) = farg0;
    M2C_FIELD(&lbl_802D1920, f32 *, 0x1C) = farg1;
    memcpy((u8 *)&lbl_802D1920 + 0x2C, &lbl_802D19A0, 0x30, &lbl_802D1920);
}
