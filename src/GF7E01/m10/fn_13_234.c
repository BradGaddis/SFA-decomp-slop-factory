#include "types.h"

extern u8 lbl_802B2900[];
extern u8 lbl_802A2B60[];
extern const f32 lbl_80385B08;
extern const f32 lbl_13_rodata_12C;
extern void fn_8003CFD0(void *, void *);

void fn_13_234(u8 *p) {
    u8 *q = *(u8 **)(p + 0xC0);

    if (q != NULL && *(u32 *)q == *(u32 *)(p + 0xC4)) {
        q = *(u8 **)(p + 0xC0);
    } else {
        q = NULL;
    }
    if (q == NULL) {
        fn_8003CFD0(lbl_802B2900, p);
    } else {
        if ((*(u16 *)(lbl_802A2B60 + 0x14A) & 4) != 0) {
            *(u16 *)(p + 6) &= ~1;
        } else {
            *(u16 *)(p + 6) |= 1;
        }
        if (*(u8 *)(lbl_802A2B60 + 0x142) == 6) {
            *(f32 *)(p + 0xC8) += lbl_80385B08;
            if (*(f32 *)(p + 0xC8) >= lbl_13_rodata_12C) {
                *(u16 *)(p + 6) &= ~1;
            }
        }
    }
}
