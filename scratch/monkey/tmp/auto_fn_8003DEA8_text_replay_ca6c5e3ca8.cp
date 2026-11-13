#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern const f32 lbl_80387520;
extern const f32 lbl_80387524;
extern const f32 lbl_80387528;
extern const f32 lbl_80387534;

extern void fn_8003E030();
extern u8 *fn_8003D1D4(M2C_UNK *, s32, s32, s32);

u32 fn_8003DEA8(u32 arg0, u32 arg1, f32 farg0, f32 farg1, f32 farg2, f32 farg3) {
    u8 *p;
    p = (u8 *)arg0;
    /* add `extern f32 fn_8003D1D4(s32);` at file scope if retail shows a bare `bl` with no conversion */
    p = fn_8003D1D4(&lbl_802B2900, (s32)p, -1, 0xD0);
    if (p != NULL) {
        *(void **)(p + 0x2C) = (void *)&fn_8003E030;
        *(u16 *)(p + 6) |= 1;
        *(s32 *)(p + 0x84) = 0x10000002;
        *(f32 *)(p + 0x40) = farg0;
        *(f32 *)(p + 0x44) = farg1;
        *(f32 *)(p + 0x48) = lbl_80387524;
        *(f32 *)(p + 0x50) = lbl_80387520;
        *(f32 *)(p + 0x54) = lbl_80387520;
        *(f32 *)(p + 0x58) = lbl_80387528;
        *(f32 *)(p + 0x5C) = lbl_80387528;
        *(f32 *)(p + 0x60) = farg2;
        *(f32 *)(p + 0x64) = farg3;
        *(s32 *)(p + 0x68) = 0;
        *(s32 *)(p + 0x6C) = 0;
        *(f32 *)(p + 0x70) = (f32)(arg1 >> 0x18) / lbl_80387534;
        *(f32 *)(p + 0x74) = (f32)((arg1 >> 0x10) & 0xFF) / lbl_80387534;
        *(f32 *)(p + 0x78) = (f32)((arg1 >> 8) & 0xFF) / lbl_80387534;
        *(f32 *)(p + 0x7C) = (f32)(arg1 & 0xFF) / lbl_80387534;
        *(s32 *)(p + 0x80) = 0x01020004;
    }
    return (u32)p;
}
