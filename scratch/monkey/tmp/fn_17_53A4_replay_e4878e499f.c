#include "types.h"

extern f32 lbl_17_rodata_1AC;
extern const f32 lbl_17_rodata_1B0;
extern const f32 lbl_17_rodata_13C;
extern const f32 lbl_17_rodata_1B4;
extern f32 lbl_17_rodata_F4;
extern u8 lbl_802B2900[];
extern u8 lbl_17_bss_270[];
extern void fn_8003CE84(void *, void *);
extern void fn_8003CFD0(void *, void *);
extern void *memset(void *, s32, u32);
extern s32 fn_80025494(void *);
extern void fn_800D335C(void *, void *, u32, u32, void *, u32, u32, u32, f32);
extern void fn_800D32DC(void *, u32, f32, f32);

void fn_17_53A4(u8 *self) {
    u32 a = 0;
    u32 b = (u32)-1;
    u8 t0[8];
    u8 pair[8];

    *(f32 *)(self + 0x88) -= lbl_17_rodata_1AC;
    if (*(f32 *)(self + 0x88) < lbl_17_rodata_1B0) {
        fn_8003CE84(lbl_802B2900, self);
        fn_8003CFD0(lbl_802B2900, self);
        return;
    }
    memset(lbl_17_bss_270, 0, 0x2C);
    *(u8 **)lbl_17_bss_270 = self;
    *(u32 *)(lbl_17_bss_270 + 0x24) = 0x2F0;
    *(u8 *)(lbl_17_bss_270 + 0x20) = 1;
    *(f32 *)(lbl_17_bss_270 + 4) = *(f32 *)(self + 0x80);
    *(f32 *)(lbl_17_bss_270 + 8) = *(f32 *)(self + 0x84);
    *(f32 *)(lbl_17_bss_270 + 0xC) = *(f32 *)(self + 0x88);
    *(f32 *)(lbl_17_bss_270 + 0x10) = lbl_17_rodata_1AC;
    *(u16 *)(lbl_17_bss_270 + 0x28) = 0x41;
    *(u8 *)(lbl_17_bss_270 + 0x2A) = 5;
    if (fn_80025494(lbl_17_bss_270) == 0)
        return;
    fn_800D335C(t0, &a, 0, 0xE2, *(u8 **)(self + 0x100) + 0x140, 0, 0, 1,
                lbl_17_rodata_13C);
    *(u32 *)(pair + 0) = a;
    *(u32 *)(pair + 4) = b;
    fn_800D32DC(pair, 0, lbl_17_rodata_1B4, lbl_17_rodata_F4);
    fn_8003CE84(lbl_802B2900, self);
    fn_8003CFD0(lbl_802B2900, self);
}

int _selftest_fixture_probe(void) { return 7; }

int _selftest_session_probe(void) { return 11; }
