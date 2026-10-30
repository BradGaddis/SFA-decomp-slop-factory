#include "types.h"

extern u8* lbl_80386450;
extern u8 lbl_802B2900[];
extern u8* fn_8003D1D4(u8*, u32, s32, s32);
extern void fn_80020288(u8*, s32);
extern void fn_11_39460(void);

void fn_11_393E4(void) {
    u8* p;

    if (lbl_80386450 == NULL) {
        return;
    }
    p = fn_8003D1D4(lbl_802B2900, *(u32*)(lbl_80386450 + 0x10C), -1, 0x180);
    if (p == NULL) {
        return;
    }
    fn_80020288(p, 0);
    *(u32*)(p + 0x20) = (u32)fn_11_39460;
    *(u32*)(lbl_80386450 + 0x11C) = 1;
}
