#include "types.h"

M2C_UNK fn_800218EC(u8, u8, M2C_UNK *, u8, M2C_UNK *); /* extern */
M2C_UNK memset(M2C_UNK *, M2C_UNK, M2C_UNK);        /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802A2D20;
__declspec(section ".data") extern M2C_UNK lbl_802A2DFC;

void fn_8001E07C(void) {
    u8 temp_r31;

    temp_r31 = (s8) M2C_FIELD(&lbl_802A2D20, u8 *, 0);
    memset(&lbl_802A2D20, 0, 0xDC);
    fn_80078B64();
    M2C_FIELD(&lbl_802A2D20, s16 *, 0x28) = 0x3E8;
    M2C_FIELD(&lbl_802A2D20, s16 *, 0x2A) = 0x3E8;
    M2C_FIELD(&lbl_802A2D20, s16 *, 0x38) = 0x3E8;
    M2C_FIELD(&lbl_802A2D20, s16 *, 0x3A) = 0x3E8;
    M2C_FIELD(&lbl_802A2D20, s16 *, 0x48) = 0x3E8;
    M2C_FIELD(&lbl_802A2D20, s16 *, 0x4A) = 0x3E8;
    M2C_FIELD(&lbl_802A2D20, s16 *, 0x58) = 0x3E8;
    M2C_FIELD(&lbl_802A2D20, s16 *, 0x5A) = 0x3E8;
    M2C_FIELD(&lbl_802A2D20, s16 *, 0x68) = 0x3E8;
    M2C_FIELD(&lbl_802A2D20, s16 *, 0x6A) = 0x3E8;
    M2C_FIELD(&lbl_802A2D20, s16 *, 0x78) = 0x3E8;
    M2C_FIELD(&lbl_802A2D20, s16 *, 0x7A) = 0x3E8;
    M2C_FIELD(&lbl_802A2D20, s16 *, 0x88) = 0x3E8;
    M2C_FIELD(&lbl_802A2D20, s16 *, 0x8A) = 0x3E8;
    M2C_FIELD(&lbl_802A2D20, s16 *, 0x98) = 0x3E8;
    M2C_FIELD(&lbl_802A2D20, s16 *, 0x9A) = 0x3E8;
    M2C_FIELD(&lbl_802A2DFC, s32 *, 0) = (s32) M2C_FIELD(&lbl_802A2D20, s32 *, 0xC);
    M2C_FIELD(&lbl_802A2DFC, s16 *, 4) = (s16) M2C_FIELD(&lbl_802A2D20, s16 *, 0x18);
    M2C_FIELD(&lbl_802A2DFC, f32 *, 8) = (f32) M2C_FIELD(&lbl_802A2D20, f32 *, 0x1C);
    M2C_FIELD(&lbl_802A2DFC, u8 *, 0xC) = (u8) M2C_FIELD(&lbl_802A2D20, u8 *, 0x25);
    M2C_FIELD(&lbl_802A2DFC, u8 *, 0xD) = (u8) M2C_FIELD(&lbl_802A2D20, u8 *, 0x27);
    M2C_FIELD(&lbl_802A2DFC, s16 *, 0xE) = 0x3E8;
    M2C_FIELD(&lbl_802A2DFC, s16 *, 0x10) = 0x3E8;
    M2C_FIELD(&lbl_802A2DFC, u8 *, 0x12) = (u8) M2C_FIELD(&lbl_802A2D20, u8 *, 0x35);
    M2C_FIELD(&lbl_802A2DFC, u8 *, 0x13) = (u8) M2C_FIELD(&lbl_802A2D20, u8 *, 0x37);
    M2C_FIELD(&lbl_802A2DFC, s16 *, 0x14) = 0x3E8;
    M2C_FIELD(&lbl_802A2DFC, s16 *, 0x16) = 0x3E8;
    M2C_FIELD(&lbl_802A2DFC, u8 *, 0x18) = (u8) M2C_FIELD(&lbl_802A2D20, u8 *, 0x45);
    M2C_FIELD(&lbl_802A2DFC, u8 *, 0x19) = (u8) M2C_FIELD(&lbl_802A2D20, u8 *, 0x47);
    M2C_FIELD(&lbl_802A2DFC, s16 *, 0x1A) = 0x3E8;
    M2C_FIELD(&lbl_802A2DFC, s16 *, 0x1C) = 0x3E8;
    M2C_FIELD(&lbl_802A2DFC, u8 *, 0x1E) = (u8) M2C_FIELD(&lbl_802A2D20, u8 *, 0x55);
    M2C_FIELD(&lbl_802A2DFC, u8 *, 0x1F) = (u8) M2C_FIELD(&lbl_802A2D20, u8 *, 0x57);
    M2C_FIELD(&lbl_802A2DFC, s16 *, 0x20) = 0x3E8;
    M2C_FIELD(&lbl_802A2DFC, s16 *, 0x22) = 0x3E8;
    M2C_FIELD(&lbl_802A2DFC, u8 *, 0x24) = (u8) M2C_FIELD(&lbl_802A2D20, u8 *, 0x65);
    M2C_FIELD(&lbl_802A2DFC, u8 *, 0x25) = (u8) M2C_FIELD(&lbl_802A2D20, u8 *, 0x67);
    M2C_FIELD(&lbl_802A2DFC, s16 *, 0x26) = 0x3E8;
    M2C_FIELD(&lbl_802A2DFC, s16 *, 0x28) = 0x3E8;
    M2C_FIELD(&lbl_802A2DFC, u8 *, 0x2A) = (u8) M2C_FIELD(&lbl_802A2D20, u8 *, 0x75);
    M2C_FIELD(&lbl_802A2DFC, u8 *, 0x2B) = (u8) M2C_FIELD(&lbl_802A2D20, u8 *, 0x77);
    M2C_FIELD(&lbl_802A2DFC, s16 *, 0x2C) = 0x3E8;
    M2C_FIELD(&lbl_802A2DFC, s16 *, 0x2E) = 0x3E8;
    M2C_FIELD(&lbl_802A2DFC, u8 *, 0x30) = (u8) M2C_FIELD(&lbl_802A2D20, u8 *, 0x85);
    M2C_FIELD(&lbl_802A2DFC, u8 *, 0x31) = (u8) M2C_FIELD(&lbl_802A2D20, u8 *, 0x87);
    M2C_FIELD(&lbl_802A2DFC, s16 *, 0x32) = 0x3E8;
    M2C_FIELD(&lbl_802A2DFC, s16 *, 0x34) = 0x3E8;
    M2C_FIELD(&lbl_802A2DFC, u8 *, 0x36) = (u8) M2C_FIELD(&lbl_802A2D20, u8 *, 0x95);
    M2C_FIELD(&lbl_802A2DFC, u8 *, 0x37) = (u8) M2C_FIELD(&lbl_802A2D20, u8 *, 0x97);
    M2C_FIELD(&lbl_802A2DFC, s16 *, 0x38) = 0x3E8;
    M2C_FIELD(&lbl_802A2DFC, s16 *, 0x3A) = 0x3E8;
    fn_80078AC0();
    M2C_FIELD(&lbl_802A2DFC, u8 *, 0x3C) = (M2C_FIELD & 0xFF)(&lbl_802A2D20, u8 *, 0xAE);
    M2C_FIELD(&lbl_802A2DFC, u8 *, 0x3D) = (u8) M2C_FIELD(&lbl_802A2D20, u8 *, 0xAF);
    M2C_FIELD(&lbl_802A2DFC, u8 *, 0x3E) = (u8) M2C_FIELD(&lbl_802A2D20, u8 *, 0xB0);
    M2C_FIELD(&lbl_802A2D20, u8 *, 0) = (u8) temp_r31;
    M2C_FIELD(&lbl_802A2D20, s8 *, 1) = 0;
    fn_800218EC(M2C_FIELD(&lbl_802A2D20, u8 *, 0xB0), M2C_FIELD(&lbl_802A2D20, u8 *, 0xAF), &lbl_802A2DFC, M2C_FIELD(&lbl_802A2D20, u8 *, 0xAE), &lbl_802A2D20);
}
