#include "types.h"

M2C_UNK fn_8001E224(M2C_UNK *);                     /* extern */
M2C_UNK fn_8001EB68();                              /* extern */
M2C_UNK memset(M2C_UNK *, M2C_UNK, M2C_UNK);        /* extern */
extern f32 fn_8015EFD0(s32);
M2C_UNK fn_8001DCC8();
M2C_UNK fn_8001E3D4();
M2C_UNK fn_8002080C();
M2C_UNK fn_80021B28();
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802A2D0C;

void fn_8001D968(void) {
    memset(&lbl_802A2B60, 0, 0x1AC);
    M2C_FIELD(&lbl_802A2B60, s32 *, 0x178) = 0;
    M2C_FIELD(&lbl_802A2B60, s32 *, 0x180) = 0;
    M2C_FIELD(&lbl_802A2B60, s32 *, 0x184) = 0;
    M2C_FIELD(&lbl_802A2B60, s32 *, 0x188) = 0;
    M2C_FIELD(&lbl_802A2B60, s32 *, 0x18C) = 0;
    M2C_FIELD(&lbl_802A2B60, s32 *, 0x190) = 0;
    M2C_FIELD(&lbl_802A2B60, s32 *, 0x194) = 0;
    M2C_FIELD(&lbl_802A2B60, s32 *, 0x178) = 0;
    fn_8001E224(&lbl_802A2B60);
    fn_8001EB68();
    M2C_FIELD(&lbl_802A2D0C, u8 *, 3) = 2;
    M2C_FIELD(&lbl_802A2D0C, u8 *, 0xc) = 0;
    M2C_FIELD(&lbl_802A2D0C, u8 *, 2) = 2;
    M2C_FIELD(&lbl_802A2D0C, f32 *, 8) = fn_8015EFD0(0x4fa);
    M2C_FIELD(&lbl_802A2D0C, u8 *, 4) = 1;
    M2C_FIELD(&lbl_802A2D0C, u8 *, 5) = 1;
    M2C_FIELD(&lbl_802A2D0C, u8 *, 6) = 2;
    fn_8001DCC8();
    fn_8001E3D4();
    fn_8002080C();
    fn_80021B28();
}
