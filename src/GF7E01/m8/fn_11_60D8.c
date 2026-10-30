#include "types.h"

extern u8 lbl_802B2900[];
extern u8* fn_8003D1D4(u8*, s32, s32, s32);
extern void fn_11_3C9B4(u8*, u8*);
extern void fn_11_66B4(u8*, u8*);

u8* fn_11_60D8(s32 a, u8* b) {
    u8* p;
    u8 buf[0x10] __attribute__((aligned(16)));

    p = fn_8003D1D4(lbl_802B2900, a, -1, 0x150);
    if (p != NULL) {
        fn_11_3C9B4(b, buf);
        *(u32*)(p + 0x144) = (u32)b;
        fn_11_66B4(p, buf);
    }
    return p;
}
