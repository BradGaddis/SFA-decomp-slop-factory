#define fn_8008FEF8__FPUcUi fn_8008FEF8
#include "types.h"

extern "C" u8 lbl_802A2D0C[];
extern "C" u8 lbl_802B2900[];
extern "C" u8 lbl_8020B4A4[];
extern "C" u8 lbl_8020B4B0[];
extern "C" u8 lbl_802A2B60[];
extern "C" s16 lbl_8022CC50[];
extern "C" u32 lbl_80385F10;
extern "C" s16 lbl_80385F14;
extern "C" u32 lbl_80385F18;

u8 *fn_8003D1D4(void *, u8 *, s32, u32);
u32 fn_8003CE84(void *, u32);
u32 fn_8003CFD0(void *, u32);
u32 fn_8008F624();
u32 fn_8008EDB8();
u32 fn_80090154(u8 *, s16, s16);
u32 fn_8001747C(...);

u8 *fn_8008FEF8(u8 *arg0, u32 arg1) {
    u8 *p;
    u8 v;

    if (lbl_802A2D0C[4] == 0) {
        return 0;
    }
    if (lbl_80385F18 != 0) {
        fn_8003CE84(lbl_802B2900, lbl_80385F18);
        fn_8003CFD0(lbl_802B2900, lbl_80385F18);
        lbl_80385F18 = 0;
    }
    lbl_80385F10 = 0;
    lbl_80385F14 = 0;
    p = fn_8003D1D4(lbl_802B2900, arg0, -1, 0x400);
    if (p != 0) {
        *(u16 *)(p + 0xE) = 0x58;
        *(u32 *)(p + 0x1C) = (u32)lbl_8020B4A4;
        *(u32 *)(p + 0x24) = (u32)fn_8008F624;
        *(u32 *)(p + 0x28) = (u32)fn_8008EDB8;
        *(u16 *)(p + 0x44) = (u16)arg1;
        *(u16 *)(p + 0x46) = 7;
        *(u16 *)(p + 0x48) = 0;
        *(u32 *)(p + 0x38) = 0;
        *(u16 *)(p + 0x40) = 0;
        *(u32 *)(p + 0x3C) = 0;
        *(u16 *)(p + 0x42) = 0;
        *(u32 *)(p + 0x54) = 0;
        v = lbl_802A2B60[0x13C];
        lbl_80385F18 = (u32)p;
        switch (v) {
        case 0:
        case 15:
        case 19:
        case 27:
        case 28:
        case 31:
            fn_80090154(p, lbl_8022CC50[v], lbl_80385F14);
            break;
        }
        fn_8001747C(lbl_8020B4B0);
        return p;
    }
    return 0;
}
