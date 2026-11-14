#include "types.h"

extern u32 fn_800FBAE4();
extern u32 fn_800FC6D4();
extern u32 fn_800FC6E0();
extern u32 fn_8003D1D4();
extern void fn_800FADE0();
extern void fn_80020288();

__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern u32 lbl_803862E8;
extern f32 lbl_80389C54;
extern f32 lbl_80389C58;
extern f32 lbl_80389C5C;
extern f32 lbl_80389C60;
extern f32 lbl_80389C64;
extern f32 lbl_80389C68;
extern const f32 lbl_80389C6C;
extern const f32 lbl_80389C70;

void fn_800FB918(u32 arg0) {
    u32 s;
    u32 e;
    s32 i;
    f32 v58;
    f32 v60;
    f32 v54;
    f32 v64;
    f32 v68;

    s = arg0;
    /* add `extern f32 fn_8003D1D4(s32);` at file scope if retail shows a bare `bl` with no conversion */
    s = fn_8003D1D4((u32) &lbl_802B2900, s, -1U, 0x400U);
    if (s != 0) {
        lbl_803862E8 = s;
        M2C_FIELD(s, f32 *, 0x38) = (f32) lbl_80389C54;
        if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 1) {
            M2C_FIELD(s, f32 *, 0x3C) = (f32) lbl_80389C58;
        } else {
            M2C_FIELD(s, f32 *, 0x3C) = (f32) lbl_80389C5C;
        }
        e = s;
        v68 = lbl_80389C68;
        v64 = lbl_80389C64;
        v54 = lbl_80389C54;
        v60 = lbl_80389C60;
        v58 = lbl_80389C58;
        for (i = 4; i != 0; i--) {
            M2C_FIELD(e, u8 *, 0x68) = 0xFF;
            M2C_FIELD(e, u8 *, 0x69) = 0xFF;
            M2C_FIELD(e, u8 *, 0x6A) = 0;
            M2C_FIELD(e, u8 *, 0x6B) = 0xFF;
            M2C_FIELD(e, u8 *, 0x70) = 0xFF;
            M2C_FIELD(e, u8 *, 0x71) = 0xFF;
            M2C_FIELD(e, u8 *, 0x72) = 0;
            M2C_FIELD(e, u8 *, 0x73) = 0xFF;
            M2C_FIELD(e, u8 *, 0x64) = 0x28;
            M2C_FIELD(e, u8 *, 0x65) = 0xC8;
            M2C_FIELD(e, u8 *, 0x66) = 0xF8;
            M2C_FIELD(e, u8 *, 0x67) = 0xFF;
            M2C_FIELD(e, u8 *, 0x6C) = 0x28;
            M2C_FIELD(e, u8 *, 0x6D) = 0xC8;
            M2C_FIELD(e, u8 *, 0x6E) = 0xF8;
            M2C_FIELD(e, u8 *, 0x6F) = 0xFF;
            M2C_FIELD(e, f32 *, 0x90) = v58;
            M2C_FIELD(e, f32 *, 0x94) = v60;
            M2C_FIELD(e, f32 *, 0x98) = v54;
            M2C_FIELD(e, f32 *, 0x40) = v54;
            M2C_FIELD(e, f32 *, 0x44) = v54;
            M2C_FIELD(e, s32 *, 0x48) = 0;
            M2C_FIELD(e, f32 *, 0x9C) = v64;
            M2C_FIELD(e, f32 *, 0xA0) = v64;
            M2C_FIELD(e, s32 *, 0x4C) = 0;
            M2C_FIELD(e, f32 *, 0x50) = v68;
            M2C_FIELD(e, s32 *, 0x58) = 0;
            M2C_FIELD(e, s32 *, 0x54) = 0;
            M2C_FIELD(e, s32 *, 0x5C) = 0x4000;
            M2C_FIELD(e, s32 *, 0x60) = 0x4000;
            M2C_FIELD(e, s32 *, 0xA4) = 1;
            M2C_FIELD(e, u8 *, 0xA8) = 1;
            e += 0x70;
        }
        fn_800FADE0((void *) (s + 0x300), 0, 0x10002F63, (f32) lbl_80389C54, (f32) lbl_80389C54, (f32) lbl_80389C6C,
                    (f32) lbl_80389C70, (f32) lbl_80389C70);
        M2C_FIELD(s, s32 *, 0x340) = 0x01000810;
        M2C_FIELD(s, f32 *, 0x204) = (f32) lbl_80389C54;
        M2C_FIELD(s, f32 *, 0x200) = (f32) lbl_80389C54;
        M2C_FIELD(s, f32 *, 0x210) = (f32) lbl_80389C54;
        M2C_FIELD(s, s32 *, 0x214) = 0;
        fn_80020288(s, 0);
        M2C_FIELD(s, u32 *, 0x20) = (u32) fn_800FC6E0;
        M2C_FIELD(s, u32 *, 0x2C) = (u32) fn_800FBAE4;
        M2C_FIELD(s, u32 *, 0x28) = (u32) fn_800FC6D4;
        M2C_FIELD(s, u16 *, 6) = (u16) (M2C_FIELD(s, u16 *, 6) | 1);
    }
}
