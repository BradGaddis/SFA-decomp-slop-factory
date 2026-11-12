#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern u8 lbl_802A2B60[];
extern u8 lbl_802A2E54[];
extern u32 lbl_80386350;
extern f32 lbl_803862D8;
extern f32 lbl_803862DC;
extern f32 lbl_803862E0;
extern f32 lbl_803862E4;
extern const f32 lbl_80389E80;
extern const f32 lbl_80389E84;
extern const f32 lbl_80389E88;
extern const f32 lbl_80389E8C;
extern const f32 lbl_80389E90;

void fn_80103C58();
void fn_80102E94();
void fn_80102E88();
u32 fn_8003D1D4(void *arg0, u32 arg1, s32 arg2, s32 arg3);

void fn_80102D38(u32 arg0) {
    u32 p;
    s32 i;

    p = fn_8003D1D4(&lbl_802B2900, arg0, -1, 0x190);
    if (p != 0) {
        lbl_80386350 = p;
        M2C_FIELD(p, f32 *, 0x48) = lbl_80389E80;
        M2C_FIELD(p, f32 *, 0x50) = lbl_80389E84;
        M2C_FIELD(p, f32 *, 0x54) = lbl_80389E84;
        M2C_FIELD(p, f32 *, 0x60) = lbl_80389E88;
        M2C_FIELD(p, f32 *, 0x64) = lbl_80389E88;
        M2C_FIELD(p, u32 *, 0x68) = 0;
        M2C_FIELD(p, u32 *, 0x6C) = 0;
        M2C_FIELD(p, f32 *, 0x70) = lbl_80389E88;
        M2C_FIELD(p, f32 *, 0x74) = lbl_80389E88;
        M2C_FIELD(p, f32 *, 0x78) = lbl_80389E88;
        M2C_FIELD(p, f32 *, 0x7C) = lbl_80389E88;
        M2C_FIELD(p, u32 *, 0x80) = 0x1000014;
        M2C_FIELD(p, u32 *, 0x20) = (u32) fn_80103C58;
        M2C_FIELD(p, u32 *, 0x2C) = (u32) fn_80102E94;
        M2C_FIELD(p, u32 *, 0x28) = (u32) fn_80102E88;
        M2C_FIELD(p, u16 *, 6) = (u16) (M2C_FIELD(p, u16 *, 6) | 1);
        for (i = 0; i < 4; i++) {
            M2C_FIELD(p + i * 4, u32 *, 0xFC) = 0xFFFF8000;
            M2C_FIELD(p + i * 4, u32 *, 0x110) = 0xFFFF8000;
            M2C_FIELD(p + i, u8 *, 0x188) = 1;
            M2C_FIELD(p + i, u8 *, 0xF4) = lbl_802A2B60[i * 0x48 + 0x15];
        }
        M2C_FIELD(p, u32 *, 0x124) = 0xFFFF8000;
        lbl_803862D8 = lbl_80389E8C;
        lbl_803862DC = lbl_80389E84;
        lbl_803862E0 = lbl_80389E90;
        lbl_803862E4 = lbl_80389E84;
        M2C_FIELD(lbl_80386350, u32 *, 0x17C) = 1;
        M2C_FIELD(lbl_80386350, u8 *, 0x95) = lbl_802A2E54[8];
    }
}
