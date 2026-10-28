#include "types.h"

extern "C" {
extern u8 lbl_802B2900[];
extern u8 *fn_8003D1D4(void *, s32, s32, s32);
extern u32 lbl_80386380;
extern void fn_801076BC(void);
extern void fn_80107A70(void);
extern void fn_80107A64(void);
}

extern "C" void fn_80107660(s32 a) {
    u8 *p;

    p = fn_8003D1D4(lbl_802B2900, a, -1, 0x400);
    if (p != NULL) {
        *(u32 *)(p + 0x20) = (u32)fn_80107A70;
        *(u32 *)(p + 0x28) = (u32)fn_80107A64;
        lbl_80386380 = (u32)p;
        fn_801076BC();
    }
}
