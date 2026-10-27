#include "types.h"

M2C_UNK memset(void *, s32, s32);                   /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
extern s32 lbl_80385AF4;
extern M2C_UNK lbl_80385CC0;

void fn_8002187C(void *arg0) {
    memset(arg0, 0, 8);
    M2C_FIELD(arg0, s32 *, 0) = (s32) (M2C_FIELD(&lbl_802A2B60, s32 *, 0x15C) - (lbl_80385AF4 * 0xA));
    M2C_FIELD(arg0, s8 *, 4) = 4;
    M2C_FIELD(&lbl_80385CC0, s8 *, 0) = 0;
    M2C_FIELD(&lbl_80385CC0, s8 *, 1) = 0;
    M2C_FIELD(&lbl_80385CC0, s8 *, 2) = 0;
    M2C_FIELD(&lbl_80385CC0, s8 *, 3) = 0;
}
