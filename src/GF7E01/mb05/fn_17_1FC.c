#include "types.h"

extern u8 lbl_802A2B60[];
extern u8 lbl_17_bss_0[];
extern u8 lbl_802B2900[];
extern void fn_8003CE84(void *, void *);
extern void *fn_8003D1D4(void *, void *, s32, s32);
extern void fn_8002010C(void *, s32, s32);
extern void fn_17_330(void);

void fn_17_1FC(u8 *arg) {
    u8 *b = lbl_17_bss_0;
    u8 *g = lbl_802A2B60;
    u8 *s;
    u8 *r;

    if (*(u16 *)(g + 0x14A) & 0x100) {
        if (*(u16 *)(arg + 8) != 0) {
            fn_8003CE84(lbl_802B2900, arg);
        }
    } else if ((*(u8 *)(g + 0x177) >> 1) & 1) {
        if (*(u16 *)(arg + 8) != 0) {
            fn_8003CE84(lbl_802B2900, arg);
        }
    } else if (*(u16 *)(arg + 8) == 0) {
        s = *(u8 **)(b + 0x260);
        *(u32 *)(b + 0x264) = (u32)s + *(u32 *)(s + 4);
        *(u32 *)(b + 0x268) = (u32)s + *(u32 *)(s + 8);
        *(u32 *)(b + 0x26C) = (u32)s + *(u32 *)(s + 0xC);
        r = fn_8003D1D4(lbl_802B2900, arg, -1, 0x280);
        if (r != NULL) {
            fn_8002010C(r, 1, 0);
            *(u32 *)(r + 0x94) = 0x8000;
            *(u32 *)(r + 0xA8) = 0;
            *(u8 *)(r + 0xAC) = 2;
            *(u8 *)(r + 0x14C) = 0;
            *(void **)(r + 0x20) = fn_17_330;
            *(u32 *)(r + 0x24) = 0;
            *(u32 *)(r + 0x2C) = 0;
            *(u32 *)(r + 0x28) = 0;
            *(u16 *)(r + 6) &= 0xFFFE;
        }
    }
}
