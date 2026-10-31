#include "types.h"
extern u8 lbl_802B2900;
extern u8 lbl_7_bss_20;
__declspec(section ".data") extern u32 lbl_80385AF4;
extern void fn_7_9424(); extern void fn_8009FA0C(); extern void fn_7_9258(); extern void fn_7_92D0();
extern u8 *fn_8003D1D4(void *, void *, s32, s32);

u8 *fn_7_90C0(u8 *p) {
    if ((p = fn_8003D1D4(&lbl_802B2900, p, -1, 0xB8)) != 0) {
        *(u32 *)(p + 0x20) = (u32)fn_7_9424;
        *(u32 *)(p + 0x24) = (u32)fn_8009FA0C;
        *(u32 *)(p + 0x2C) = (u32)fn_7_92D0;
        *(u32 *)(p + 0x28) = (u32)fn_7_9258;
        *(u16 *)(p + 6) |= 1;
        *(u32 *)&lbl_7_bss_20 = (u32)p;
        lbl_80385AF4 = 0x3C;
    }
    return p;
}
