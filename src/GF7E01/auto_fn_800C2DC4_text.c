#include "types.h"
void* fn_8003D1D4(void*, void*, s32, s32);
void fn_800C2E14(void);
extern u8 lbl_802B2900[];
extern u32 lbl_80386130;
void* fn_800C2DC4(void* p) {
    p = fn_8003D1D4(lbl_802B2900, p, -1, 0x38);
    if (p) {
        *(u32*)((u8*)p + 0x28) = (u32)fn_800C2E14;
        lbl_80386130 = (u32)p;
    }
    return p;
}
