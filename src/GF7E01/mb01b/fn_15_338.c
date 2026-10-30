#include "types.h"

extern u8 *fn_8001DB04(u8);
extern void fn_15_2570(u8 *);
extern void fn_8005E7EC(u8 *);
extern void fn_15_474(u8 *);
extern void fn_15_454(u8 *);
extern const f32 lbl_15_rodata_C0;

void fn_15_338(u8 *self) {
    u8 *p;

    p = fn_8001DB04(*(u8 *)(self + 0xF4));
    if (p != 0) {
        *(u8 **)(self + 0xC8) = p;
        *(u32 *)(self + 0xCC) = *(u32 *)p;
        *(u8 *)(self + 0x124) = 0;
        *(u8 *)(self + 0x125) = 0;
        *(u8 *)(self + 0x126) = 0;
        *(u8 *)(self + 0x127) = 0;
        *(u8 *)(self + 0x128) = 0;
        *(u8 *)(self + 0x129) = 0;
        *(u8 *)(self + 0x12B) = 0;
        *(u8 *)(self + 0x12C) = 0;
        *(u8 *)(self + 0x12D) = 0;
        *(u8 *)(self + 0x12E) = 1;
        *(u8 *)(self + 0x12F) = 0;
        *(u8 *)(self + 0x130) = 0;
        *(u8 *)(self + 0x131) = 0;
        *(f32 *)(self + 0x134) = lbl_15_rodata_C0;
        *(u8 *)(self + 0x144) = 0;
        *(u8 *)(self + 0x145) = 0;
        *(u8 *)(self + 0x146) = 0;
        *(u8 *)(self + 0x147) = 0;
        *(u8 *)(self + 0x148) = 0;
        *(u8 *)(self + 0x149) = 0;
        *(u8 *)(self + 0x14A) = 0;
        *(u8 *)(self + 0x14B) = 0;
        *(u8 *)(self + 0x14C) = 0;
        *(u8 *)(self + 0x14D) = 0;
        *(u8 *)(self + 0x14E) = 0;
        *(u8 *)(self + 0x14F) = 0;
        *(u8 *)(self + 0x150) = 0;
        *(u32 *)(self + 0x154) = 0;
        *(u32 *)(self + 0x158) = 0;
        *(u32 *)(self + 0x15C) = 0;
        *(u32 *)(self + 0x160) = 0;
        *(u32 *)(self + 0x164) = 0;
        *(u32 *)(self + 0x168) = 0;
        *(u32 *)(self + 0x16C) = 0;
        *(u8 *)(self + 0x170) = 0;
        *(u8 *)(self + 0x171) = 0;
        *(u32 *)(self + 0x174) = 0;
        *(u32 *)(self + 0xC4) = 0;
        fn_15_2570(self);
        fn_8005E7EC(self);
        *(void **)(self + 0x20) = (void *)fn_15_474;
        *(void **)(self + 0x24) = (void *)fn_15_454;
        fn_15_474(self);
    }
}
