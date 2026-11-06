#include "types.h"

extern u8 lbl_802A2B60[];
extern u8 lbl_17_bss_270[];
extern void fn_8015D1C4(void *);
extern void fn_8015D214(void *);
extern void fn_8015D974(void *);
extern void fn_8003D8A8(void *);
extern void fn_80011CCC(void *, void *);
extern void fn_80025494(void *);
extern void fn_80025C58(void *);
extern void *memset(void *, s32, u32);

void fn_17_40B4(u8 *self) {
    u8 tmp[0x40] __attribute__((aligned(16)));
    u8 *p;
    f32 val;
    u32 field;

    if (*(u16 *)(lbl_802A2B60 + 0x148) & 1)
        return;
    switch (*(s32 *)(self + 0x34)) {
    case 0:
        fn_8015D1C4(lbl_802A2B60);
        fn_8003D8A8(self + 0x40);
        break;
    case 1:
        fn_8015D214(*(u8 **)(self + 0x160) + 0x40);
        fn_80011CCC(tmp, *(u8 **)(self + 0x160) + 0x1C8);
        fn_8015D974(tmp);
        fn_8015D974(self + 0x170);
        fn_8003D8A8(self + 0x40);
        break;
    case 2:
        fn_8015D214(self + 0x1B0);
        fn_8003D8A8(self + 0x40);
        break;
    }
    if (*(u8 *)(self + 0x118) != 0) {
        p = *(u8 **)(self + 0x110);
        val = *(f32 *)(self + 0x114);
        memset(lbl_17_bss_270, 0, 0x2C);
        *(u8 **)lbl_17_bss_270 = self;
        *(u32 *)(lbl_17_bss_270 + 0x24) = 0x2F0;
        *(u8 *)(lbl_17_bss_270 + 0x20) = 1;
        *(f32 *)(lbl_17_bss_270 + 4) = *(f32 *)(self + 0x70);
        *(f32 *)(lbl_17_bss_270 + 8) = *(f32 *)(self + 0x74);
        *(f32 *)(lbl_17_bss_270 + 0xC) = *(f32 *)(self + 0x78);
        *(f32 *)(lbl_17_bss_270 + 0x10) = val;
        field = (u32)p;
        *(u16 *)(lbl_17_bss_270 + 0x28) = (u16)field;
        *(u8 *)(lbl_17_bss_270 + 0x2A) = 5;
        fn_80025494(lbl_17_bss_270);
        *(u8 *)(self + 0x118) = 0;
    }
    if (*(u16 *)(self + 6) & 2)
        fn_80025C58(self);
}
