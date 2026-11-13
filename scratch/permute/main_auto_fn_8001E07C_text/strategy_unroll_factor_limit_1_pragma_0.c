#pragma ppc_unroll_factor_limit 1
#include "types.h"

M2C_UNK fn_800218EC(u8, u8, M2C_UNK *, u8, M2C_UNK *); /* extern */
M2C_UNK memset(M2C_UNK *, M2C_UNK, M2C_UNK);        /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802A2D20;
__declspec(section ".data") extern M2C_UNK lbl_802A2DFC;

void fn_8001E07C(void) {
    s32 v0;
    s16 v1;
    f32 v2;
    u8 b0, b1, b2, b3, b4, b5, b6, b7;
    u8 b8, b9, b10, b11, b12, b13, b14, b15;
    u8 e0, e1, e2;
    u8 *d;
    s8 temp_r31;

    temp_r31 = (s8) M2C_FIELD(&lbl_802A2D20, u8 *, 0);
    memset(&lbl_802A2D20, 0, 0xDC);
    fn_80078B64();

    v0 = M2C_FIELD(&lbl_802A2D20, s32 *, 0xC);
    v1 = M2C_FIELD(&lbl_802A2D20, s16 *, 0x18);
    v2 = M2C_FIELD(&lbl_802A2D20, f32 *, 0x1C);
    b0 = M2C_FIELD(&lbl_802A2D20, u8 *, 0x25);
    b1 = M2C_FIELD(&lbl_802A2D20, u8 *, 0x27);
    b2 = M2C_FIELD(&lbl_802A2D20, u8 *, 0x35);
    b3 = M2C_FIELD(&lbl_802A2D20, u8 *, 0x37);
    b4 = M2C_FIELD(&lbl_802A2D20, u8 *, 0x45);
    b5 = M2C_FIELD(&lbl_802A2D20, u8 *, 0x47);
    b6 = M2C_FIELD(&lbl_802A2D20, u8 *, 0x55);
    b7 = M2C_FIELD(&lbl_802A2D20, u8 *, 0x57);
    b8 = M2C_FIELD(&lbl_802A2D20, u8 *, 0x65);
    b9 = M2C_FIELD(&lbl_802A2D20, u8 *, 0x67);
    b10 = M2C_FIELD(&lbl_802A2D20, u8 *, 0x75);
    b11 = M2C_FIELD(&lbl_802A2D20, u8 *, 0x77);
    b12 = M2C_FIELD(&lbl_802A2D20, u8 *, 0x85);
    b13 = M2C_FIELD(&lbl_802A2D20, u8 *, 0x87);
    b14 = M2C_FIELD(&lbl_802A2D20, u8 *, 0x95);
    b15 = M2C_FIELD(&lbl_802A2D20, u8 *, 0x97);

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

    d = (u8 *) &lbl_802A2DFC;
    *(s32 *) (d + 0x0) = v0;
    *(s16 *) (d + 0x4) = v1;
    *(f32 *) (d + 0x8) = v2;
    *(u8 *) (d + 0xC) = b0;
    *(u8 *) (d + 0xD) = b1;
    *(s16 *) (d + 0xE) = 0x3E8;
    *(s16 *) (d + 0x10) = 0x3E8;
    *(u8 *) (d + 0x12) = b2;
    *(u8 *) (d + 0x13) = b3;
    *(s16 *) (d + 0x14) = 0x3E8;
    *(s16 *) (d + 0x16) = 0x3E8;
    *(u8 *) (d + 0x18) = b4;
    *(u8 *) (d + 0x19) = b5;
    *(s16 *) (d + 0x1A) = 0x3E8;
    *(s16 *) (d + 0x1C) = 0x3E8;
    *(u8 *) (d + 0x1E) = b6;
    *(u8 *) (d + 0x1F) = b7;
    *(s16 *) (d + 0x20) = 0x3E8;
    *(s16 *) (d + 0x22) = 0x3E8;
    *(u8 *) (d + 0x24) = b8;
    *(u8 *) (d + 0x25) = b9;
    *(s16 *) (d + 0x26) = 0x3E8;
    *(s16 *) (d + 0x28) = 0x3E8;
    *(u8 *) (d + 0x2A) = b10;
    *(u8 *) (d + 0x2B) = b11;
    *(s16 *) (d + 0x2C) = 0x3E8;
    *(s16 *) (d + 0x2E) = 0x3E8;
    *(u8 *) (d + 0x30) = b12;
    *(u8 *) (d + 0x31) = b13;
    *(s16 *) (d + 0x32) = 0x3E8;
    *(s16 *) (d + 0x34) = 0x3E8;
    *(u8 *) (d + 0x36) = b14;
    *(u8 *) (d + 0x37) = b15;
    *(s16 *) (d + 0x38) = 0x3E8;
    *(s16 *) (d + 0x3A) = 0x3E8;
    fn_80078AC0();
    e0 = M2C_FIELD(&lbl_802A2D20, u8 *, 0xAE);
    e1 = M2C_FIELD(&lbl_802A2D20, u8 *, 0xAF);
    e2 = M2C_FIELD(&lbl_802A2D20, u8 *, 0xB0);
    *(u8 *) (d + 0x3C) = e0;
    *(u8 *) (d + 0x3D) = e1;
    *(u8 *) (d + 0x3E) = e2;
    M2C_FIELD(&lbl_802A2D20, u8 *, 0) = (u8) temp_r31;
    M2C_FIELD(&lbl_802A2D20, s8 *, 1) = 0;
    fn_800218EC(e2, e1, &lbl_802A2DFC, e0, &lbl_802A2D20);
}
