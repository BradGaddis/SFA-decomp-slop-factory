#include "types.h"
void* fn_8003D1D4(void*, void*, s32, s32);
void fn_800C3A58(void);
extern u8 lbl_802B2900[];
extern f32 lbl_80389170;
void* fn_800C3A04(void* p) {
    f32 f;
    p = fn_8003D1D4(lbl_802B2900, p, -1, 0x6c);
    if (p) {
        f = lbl_80389170;
        *(u32*)((u8*)p + 0x28) = (u32)fn_800C3A58;
        *(f32*)((u8*)p + 0x38) = f;
    }
    return p;
}
