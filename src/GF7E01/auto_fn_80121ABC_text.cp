#include "types.h"

extern "C" {
extern u8 lbl_802B2900[];
extern u8 *fn_8003D1D4(void *, s32, s32, s32);
extern void fn_80121B1C(void);
}

extern "C" void fn_80121ABC(u32 *a) {
    u8 *p;

    p = fn_8003D1D4(lbl_802B2900, (s32)a, -1, 0xC4);
    if (p != NULL) {
        *(u32 *)(p + 0x20) = (u32)fn_80121B1C;
        *(u32 *)(p + 0x38) = (u32)a;
        *(u32 *)(p + 0x3C) = *a;
    }
}
