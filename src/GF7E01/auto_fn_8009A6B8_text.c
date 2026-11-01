#include "types.h"

extern u8 lbl_802B2900[];
extern u8 lbl_8020B878[];
extern void* lbl_80385F90;
extern void* fn_8003D1D4(void*, void*, s32, s32);
extern void fn_8003CFD0(void*, void*);
extern void fn_8009A438(void);
extern void fn_8009A6AC(void);

void* fn_8009A6B8(void* name) {
    void* p;
    u32 old = (u32)lbl_80385F90;
    if (old != 0) {
        fn_8003CFD0(lbl_802B2900, (void*)old);
    }
    p = fn_8003D1D4(lbl_802B2900, name, -1, 0x400);
    if (p != 0) {
        *(u16*)((char*)p + 0xE) = 0x3C;
        *(void**)((char*)p + 0x1C) = lbl_8020B878;
        *(void**)((char*)p + 0x20) = (void*)fn_8009A438;
        *(void**)((char*)p + 0x28) = (void*)fn_8009A6AC;
        *(u16*)((char*)p + 6) = *(u16*)((char*)p + 6) & 0xFFFE;
        *(u8*)((char*)p + 0x38) = 0;
    }
    lbl_80385F90 = p;
    return p;
}
