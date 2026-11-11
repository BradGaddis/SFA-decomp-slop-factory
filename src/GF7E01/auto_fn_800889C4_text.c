#include "types.h"

u8 *fn_8003D1D4();
s16 fn_80067C60();
void fn_80014E84();
__declspec(section ".data") extern u32 fn_8008889C;
__declspec(section ".data") extern u32 fn_800888C0;
__declspec(section ".data") extern u8 lbl_8020B364;
__declspec(section ".data") extern s16 lbl_8022C730[];
__declspec(section ".data") extern f32 lbl_8022C744[];
__declspec(section ".data") extern u8 lbl_802B2900;

u8 *fn_800889C4(s32 arg0, s32 arg1, u8 *arg2, u8 *arg3, s32 arg4)
{
    u8 *p;

    p = (u8 *)fn_8003D1D4(&lbl_802B2900, arg0, -1, 0x400);
    if (p != NULL) {
        *(u16 *)(p + 0xE) = 0xD0;
        *(u32 *)(p + 0x1C) = (u32)&lbl_8020B364;
        *(s16 *)(p + 0xC0) = arg1;
        *(f32 *)(p + 0x80) = *(f32 *)(arg2 + 0x0);
        *(f32 *)(p + 0x84) = *(f32 *)(arg2 + 0x4);
        *(f32 *)(p + 0x88) = *(f32 *)(arg2 + 0x8);
        *(s32 *)(p + 0x90) = *(s16 *)(arg3 + 0x0);
        *(s32 *)(p + 0x94) = *(s16 *)(arg3 + 0x2);
        *(s32 *)(p + 0x98) = *(s16 *)(arg3 + 0x4);
        fn_80014E84(p + 0x40, arg3, 4, arg2);
        *(f32 *)(p + 0xC4) = lbl_8022C744[arg1 * 3];
        *(f32 *)(p + 0xC8) = lbl_8022C744[arg1 * 3 + 1];
        *(f32 *)(p + 0xCC) = lbl_8022C744[arg1 * 3 + 2];
        *(u16 *)(p + 0xC2) = fn_80067C60(lbl_8022C730[arg1], p, 0, p + 0x40, p + 0xC4, arg4 | 0x1000);
        *(u32 *)(p + 0x20) = (u32)&fn_800888C0;
        *(u32 *)(p + 0x28) = (u32)&fn_8008889C;
    }
    return p;
}
