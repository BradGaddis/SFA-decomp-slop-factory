#include "types.h"

extern void fn_8003CE84(void *, void *);
extern u8 lbl_802B2900[];
extern u8 lbl_802A50C0[];
extern f32 lbl_802A2B50[];
void fn_13_298C(u8 *p) {
    fn_8003CE84(lbl_802B2900, p);
    *(u8 **)(p + 0x38) = lbl_802A50C0 + *(u32 *)(lbl_802A50C0 + 4);
    *(u32 *)(p + 0x3C) = 0;
    *(f32 *)(p + 0x40) = lbl_802A2B50[0];
    *(f32 *)(p + 0x44) = lbl_802A2B50[1];
    *(f32 *)(p + 0x48) = lbl_802A2B50[2];
}
