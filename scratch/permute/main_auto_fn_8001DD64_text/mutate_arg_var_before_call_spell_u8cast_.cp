#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_80078AC0(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);

M2C_UNK fn_80078AC0(u8, u8, s16, s16, u8, u8, s16, s16); /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802A2D20;
__declspec(section ".data") extern M2C_UNK lbl_802A2DFC;

extern "C" void fn_8001DD64(void) {
    s32 sp20;
    s32 sp1C;
    s32 sp18;
    s32 sp14;
    s32 sp10;
    s32 spC;
    s32 sp8;

    sp20 = (s32) M2C_FIELD(&lbl_802A2D20, u8 *, 0x85);
    M2C_FIELD(&lbl_802A2DFC, s16 *, 0x2C) = (s16) M2C_FIELD(&lbl_802A2D20, s16 *, 0x78);
    sp8 = (s32) M2C_FIELD(&lbl_802A2D20, u8 *, 0x87);
    M2C_FIELD(&lbl_802A2DFC, s8 *, 0x30) = (s8) sp20;
    spC = (s32) M2C_FIELD(&lbl_802A2D20, s16 *, 0x88);
    M2C_FIELD(&lbl_802A2DFC, s8 *, 0x31) = (s8) sp8;
    sp10 = (s32) M2C_FIELD(&lbl_802A2D20, s16 *, 0x8A);
    M2C_FIELD(&lbl_802A2DFC, s16 *, 0x32) = (s16) spC;
    sp14 = (s32) M2C_FIELD(&lbl_802A2D20, u8 *, 0x95);
    M2C_FIELD(&lbl_802A2DFC, s16 *, 0x34) = (s16) sp10;
    sp18 = (s32) M2C_FIELD(&lbl_802A2D20, u8 *, 0x97);
    M2C_FIELD(&lbl_802A2DFC, s8 *, 0x36) = (s8) sp14;
    sp1C = (s32) M2C_FIELD(&lbl_802A2D20, s16 *, 0x98);
    M2C_FIELD(&lbl_802A2DFC, s8 *, 0x37) = (s8) sp18;
    M2C_FIELD(&lbl_802A2DFC, s32 *, 0) = (s32) M2C_FIELD(&lbl_802A2D20, s32 *, 0xC);
    M2C_FIELD(&lbl_802A2DFC, s16 *, 4) = (s16) M2C_FIELD(&lbl_802A2D20, s16 *, 0x18);
    M2C_FIELD(&lbl_802A2DFC, f32 *, 8) = (f32) M2C_FIELD(&lbl_802A2D20, f32 *, 0x1C);
    M2C_FIELD(&lbl_802A2DFC, u8 *, 0xC) = (u8) M2C_FIELD(&lbl_802A2D20, u8 *, 0x25);
    M2C_FIELD(&lbl_802A2DFC, u8 *, 0xD) = (M2C_FIELD & 0xFF)(&lbl_802A2D20, u8 *, 0x27);
    M2C_FIELD(&lbl_802A2DFC, s16 *, 0xE) = (s16) M2C_FIELD(&lbl_802A2D20, s16 *, 0x28);
    M2C_FIELD(&lbl_802A2DFC, s16 *, 0x10) = (s16) M2C_FIELD(&lbl_802A2D20, s16 *, 0x2A);
    M2C_FIELD(&lbl_802A2DFC, u8 *, 0x12) = (u8) M2C_FIELD(&lbl_802A2D20, u8 *, 0x35);
    M2C_FIELD(&lbl_802A2DFC, u8 *, 0x13) = (u8) M2C_FIELD(&lbl_802A2D20, u8 *, 0x37);
    M2C_FIELD(&lbl_802A2DFC, s16 *, 0x14) = (s16) M2C_FIELD(&lbl_802A2D20, s16 *, 0x38);
    M2C_FIELD(&lbl_802A2DFC, s16 *, 0x16) = (s16) M2C_FIELD(&lbl_802A2D20, s16 *, 0x3A);
    M2C_FIELD(&lbl_802A2DFC, u8 *, 0x18) = (u8) M2C_FIELD(&lbl_802A2D20, u8 *, 0x45);
    M2C_FIELD(&lbl_802A2DFC, u8 *, 0x19) = (u8) M2C_FIELD(&lbl_802A2D20, u8 *, 0x47);
    M2C_FIELD(&lbl_802A2DFC, s16 *, 0x1A) = (s16) M2C_FIELD(&lbl_802A2D20, s16 *, 0x48);
    M2C_FIELD(&lbl_802A2DFC, s16 *, 0x1C) = (s16) M2C_FIELD(&lbl_802A2D20, s16 *, 0x4A);
    M2C_FIELD(&lbl_802A2DFC, u8 *, 0x1E) = (u8) M2C_FIELD(&lbl_802A2D20, u8 *, 0x55);
    M2C_FIELD(&lbl_802A2DFC, u8 *, 0x1F) = (u8) M2C_FIELD(&lbl_802A2D20, u8 *, 0x57);
    M2C_FIELD(&lbl_802A2DFC, s16 *, 0x20) = (s16) M2C_FIELD(&lbl_802A2D20, s16 *, 0x58);
    M2C_FIELD(&lbl_802A2DFC, s16 *, 0x22) = (s16) M2C_FIELD(&lbl_802A2D20, s16 *, 0x5A);
    M2C_FIELD(&lbl_802A2DFC, u8 *, 0x24) = (u8) M2C_FIELD(&lbl_802A2D20, u8 *, 0x65);
    M2C_FIELD(&lbl_802A2DFC, u8 *, 0x25) = (u8) M2C_FIELD(&lbl_802A2D20, u8 *, 0x67);
    M2C_FIELD(&lbl_802A2DFC, s16 *, 0x26) = (s16) M2C_FIELD(&lbl_802A2D20, s16 *, 0x68);
    M2C_FIELD(&lbl_802A2DFC, s16 *, 0x28) = (s16) M2C_FIELD(&lbl_802A2D20, s16 *, 0x6A);
    M2C_FIELD(&lbl_802A2DFC, u8 *, 0x2A) = (u8) M2C_FIELD(&lbl_802A2D20, u8 *, 0x75);
    M2C_FIELD(&lbl_802A2DFC, u8 *, 0x2B) = (u8) M2C_FIELD(&lbl_802A2D20, u8 *, 0x77);
    M2C_FIELD(&lbl_802A2DFC, s16 *, 0x2E) = (s16) M2C_FIELD(&lbl_802A2D20, s16 *, 0x7A);
    M2C_FIELD(&lbl_802A2DFC, s16 *, 0x38) = (s16) sp1C;
    M2C_FIELD(&lbl_802A2DFC, s16 *, 0x3A) = (s16) M2C_FIELD(&lbl_802A2D20, s16 *, 0x9A);
    fn_80078AC0(M2C_FIELD(&lbl_802A2D20, u8 *, 0x77), M2C_FIELD(&lbl_802A2D20, u8 *, 0x75), M2C_FIELD(&lbl_802A2D20, s16 *, 0x6A), M2C_FIELD(&lbl_802A2D20, s16 *, 0x68), M2C_FIELD(&lbl_802A2D20, u8 *, 0x67), M2C_FIELD(&lbl_802A2D20, u8 *, 0x65), M2C_FIELD(&lbl_802A2D20, s16 *, 0x5A), M2C_FIELD(&lbl_802A2D20, s16 *, 0x58));
    M2C_FIELD(&lbl_802A2DFC, u8 *, 0x3C) = (u8) M2C_FIELD(&lbl_802A2D20, u8 *, 0xAE);
    M2C_FIELD(&lbl_802A2DFC, u8 *, 0x3D) = (u8) M2C_FIELD(&lbl_802A2D20, u8 *, 0xAF);
    M2C_FIELD(&lbl_802A2DFC, u8 *, 0x3E) = (u8) M2C_FIELD(&lbl_802A2D20, u8 *, 0xB0);
    M2C_FIELD(&lbl_802A2D20, s8 *, 0xB8) = 1;
}
