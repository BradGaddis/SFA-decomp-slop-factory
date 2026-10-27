#include "types.h"

M2C_UNK fn_8001DF1C();                              /* extern */
M2C_UNK fn_800591F4();                              /* extern */
M2C_UNK fn_80096EE4();                              /* extern */
M2C_UNK fn_800B466C();                              /* extern */
M2C_UNK fn_80177900(M2C_UNK, M2C_UNK);              /* extern */
M2C_UNK memset(void *, M2C_UNK, M2C_UNK, M2C_UNK *); /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
extern const f32 lbl_80386EC8;

void fn_8001D4F8(void) {
    M2C_FIELD(&lbl_802A2B60, s32 *, 0x15C) = 0;
    M2C_FIELD(&lbl_802A2B60, s8 *, 0x14C) = 0;
    M2C_FIELD(&lbl_802A2B60, f32 *, 0x160) = (f32) lbl_80386EC8;
    M2C_FIELD(&lbl_802A2B60, s8 *, 0x168) = 0;
    memset((u8 *)&lbl_802A2B60 + 0x16C, 0, 0xC, &lbl_802A2B60);
    fn_80177900(3, 1);
    fn_8001DF1C();
    fn_80096EE4();
    fn_800591F4();
    fn_800B466C();
}
