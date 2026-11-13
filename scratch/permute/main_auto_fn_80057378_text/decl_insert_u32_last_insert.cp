#include "types.h"

extern "C" {
extern void fn_80057408();
extern void *fn_8003D1D4(void *, u32, s32, s32);
__declspec(section ".data") extern u8 lbl_802B2900;
extern u32 lbl_80385D68;
void fn_80057378(u32 arg0) {
    u8 *p;
    u32 b0;
    p = (u8 *) fn_8003D1D4(&lbl_802B2900, arg0, -1, 0xB8);
    if (p != NULL) {
        lbl_80385D68 = (u32) p;
        *(u32 *)(p + 0x38) = 0;
        *(u32 *)(p + 0x3C) = 0;
        *(u32 *)(p + 0x40) = 0;
        *(u32 *)(p + 0x44) = 0;
        *(u32 *)(p + 0x48) = 0;
        *(u32 *)(p + 0x4C) = 0;
        *(u32 *)(p + 0x50) = 0;
        *(u32 *)(p + 0x54) = 0;
        *(u32 *)(p + 0x58) = 0;
        *(u32 *)(p + 0x5C) = 0;
        *(u32 *)(p + 0x60) = 0;
        *(u32 *)(p + 0x64) = 0;
        *(u32 *)(p + 0x68) = 0;
        *(u32 *)(p + 0x6C) = 0;
        *(u32 *)(p + 0x70) = 0;
        *(u32 *)(p + 0x74) = 0;
        *(void **)(p + 0x28) = (void *) fn_80057408;
    }
}
}
