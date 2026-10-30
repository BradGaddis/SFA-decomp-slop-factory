#include "types.h"

extern u8 *fn_8003D1D4(void *, void *, s32, s32);
extern void fn_13_2678(void);
extern void fn_8003CE84(void *, void *);
extern u8 lbl_802B2900[];
extern u8 lbl_802A50C0[];
extern u8 lbl_802A2B60[];
extern f32 lbl_802A2B50[];

u8 *fn_13_28E4(u8 *p) {
    u8 *r = fn_8003D1D4(lbl_802B2900, p, -1, 0x400);
    if (r != 0) {
        *(void **)(r + 0x20) = fn_13_2678;
        fn_8003CE84(lbl_802B2900, r);
        *(u8 **)(r + 0x38) = lbl_802A50C0 + *(u32 *)(lbl_802A50C0 + 4);
        *(u32 *)(r + 0x3C) = 0;
        *(f32 *)(r + 0x40) = lbl_802A2B50[0];
        *(f32 *)(r + 0x44) = lbl_802A2B50[1];
        *(f32 *)(r + 0x48) = lbl_802A2B50[2];
    }
    *(void **)(lbl_802A2B60 + 0x180) = r;
    return r;
}
