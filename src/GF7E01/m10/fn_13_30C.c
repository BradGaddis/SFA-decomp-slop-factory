#include "types.h"

extern void fn_80177900(s32, s32);
extern void *memset(void *, s32, u32);
extern u8 *fn_8003D1D4(void *, void *, s32, s32);
extern void fn_801263D0(s32, u8);
extern void fn_13_4B0(void);
extern void fn_13_450(void);
extern void fn_13_408(void);
extern void fn_13_160(u8 *);
extern u32 lbl_80385AF4;
extern u8 lbl_13_bss_0[];
extern u8 lbl_802A2B60[];
extern u8 lbl_802B2900[];

void fn_13_30C(u8 *p) {
    u8 *r;
    lbl_80385AF4 = 0x1E;
    *(u32 *)lbl_13_bss_0 = 0;
    fn_80177900(3, 1);
    memset(lbl_802A2B60 + 0x170, 0, 4);
    *(u32 *)(lbl_802A2B60 + 0x178) = 0;
    *(u8 *)(lbl_802A2B60 + 0x14C) = 0;
    r = fn_8003D1D4(lbl_802B2900, p, -1, 0x4C);
    if (r != 0) {
        fn_801263D0(0, *(u8 *)(lbl_802A2B60 + 0x125));
        *(u32 *)(r + 0x40) = 0;
        *(u32 *)(r + 0x44) = 0;
        *(u32 *)(r + 0x48) = 0;
        *(void **)(r + 0x20) = fn_13_4B0;
        *(void **)(r + 0x24) = fn_13_450;
        *(void **)(r + 0x28) = fn_13_408;
        fn_13_160(r);
        *(u32 *)(r + 0x34) = 0;
        *(u32 *)(r + 0x38) = 0;
    }
}
