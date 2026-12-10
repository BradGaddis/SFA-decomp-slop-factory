#include "types.h"

extern u8 *lbl_7_bss_10;
extern u8 lbl_7_data_4E0[];
extern f32 lbl_7_rodata_1B4;
extern f32 lbl_7_rodata_1BC;
extern f32 lbl_7_rodata_1C0;
extern f32 lbl_7_rodata_1C4;
extern f32 lbl_7_rodata_1C8;
extern f32 lbl_7_rodata_1CC;
extern f32 lbl_7_rodata_1D0;
extern u8 lbl_7_rodata_1D4[];
extern f32 lbl_7_rodata_1DC;
extern u8 lbl_7_rodata_1E0[];
extern u8 lbl_7_rodata_1EC[];
extern u8 lbl_7_rodata_1F0[];
extern f32 lbl_7_rodata_1F4;
extern f32 lbl_7_rodata_1F8;
extern u8 lbl_8022BE28[];
extern u8 lbl_802A2D0C[];
extern f32 lbl_7_rodata_1DC_impl;

extern void memcpy();
extern void fn_801775E4();
extern void fn_8017703C(f32, f32, f32, f32, f32, f32);
extern void fn_801803D0(s32, f32, f32, f32);
extern void fn_800A7134(f32, f32, f32, f32);
extern void fn_800A8E6C(s32, s32);
extern void fn_800A8DA8(s32);
extern void fn_800A8D94(s32, s32);
extern u32 fn_800A8E98(u32, void *, u32);
extern void fn_800A8278(s32, u32, s32);
extern void fn_8015D1C4();
extern void fn_801800C4(void *, void *, void *);
extern void fn_80160D18(s32, f32);
extern void fn_801781FC(u32, u32, u32);
extern void fn_8017A544(s32, u32, u32);
extern void fn_8015CD34();
extern void fn_8015D974(u32);
extern void fn_80162108(s32);
extern void fn_8015CD98();
extern void fn_800AFD24(s32, s32, s32);
extern void fn_801621B0(s16, f32);
extern void fn_80162250(s16, s16, f32);
extern void fn_80162418(s16, s32, f32);
extern f32 fn_800A6738(void *, ...);
extern void fn_801F7320(void *, void *, f32, ...);
extern s32 fn_800A6FE8(void *);
extern void fn_80177604();
extern void fn_8018079C(f32, f32, f32, f32, f32, f32);

void fn_7_4B4C(u8 *arg0) {
    s32 sp8[4];
    s32 b0;
    s32 var24;
    s32 var25;
    s32 var26;
    s32 var22;
    s32 var23;
    s32 var28;
    u8 *p;

    p = *(u8 **) (arg0 + 0x2CC);
    *(u8 *) ((*(u8 **) (p + 0x10)) + ((*(u32 *) (arg0 + 0xAC)) << 4) + 8) = 1;
    fn_801775E4();
    fn_8017703C(lbl_7_rodata_1BC, lbl_7_rodata_1BC, lbl_7_rodata_1C0, lbl_7_rodata_1C4, lbl_7_rodata_1BC, lbl_7_rodata_1B4);
    fn_801803D0(0x1555, lbl_7_rodata_1C8, lbl_7_rodata_1CC, lbl_7_rodata_1D0);
    fn_800A7134(lbl_7_rodata_1B4, lbl_7_rodata_1B4, lbl_7_rodata_1B4, *(f32 *) (arg0 + 0x74));
    fn_800A8E6C(0, 0xA);
    if (lbl_802A2D0C[6] == 1) {
        fn_800A8DA8(0x25);
        fn_800A8D94(0, 0);
    } else {
        fn_800A8DA8(0x18);
        fn_800A8D94(0, 0);
    }
    b0 = lbl_802A2D0C[6];
    fn_800A8278(0x280, fn_800A8E98(*(u32 *) (lbl_7_bss_10 + 0x210), lbl_7_rodata_1D4, ((1 - b0) | (b0 - 1)) >> 31), 3);
    fn_8015D1C4();
    b0 = *(u32 *) (arg0 + 0x34);
    if (b0 >= 0xC) {
        if (b0 < 0xF) {
            goto block8;
        }
        goto block15;
    }
    if (b0 == 1) {
block8:
        fn_801800C4(lbl_7_data_4E0 + 0x210, lbl_7_data_4E0 + 0x220, lbl_7_data_4E0 + 0x230);
        fn_80160D18(0, lbl_7_rodata_1BC);
        fn_801781FC(*(u32 *) (arg0 + 0x200), (u32) (arg0 + 0x300), 0);
        fn_8017A544(*(s32 *) (arg0 + 0x204), *(u32 *) (arg0 + 0x200), (u32) (arg0 + 0x300));
        var24 = 0;
        var25 = 0;
        var26 = 0;
        while (var24 < (s32) (*(u16 *) (*(u8 **) (arg0 + 0x300) + 2))) {
            memcpy(*(u8 **) (arg0 + 0x204) + var26, *(u8 **) (arg0 + 0x204) + var25 + 0x40, 0x40);
            var25 += 0x80;
            var26 += 0x40;
            var24 += 1;
        }
        fn_8015CD34();
        fn_8015D974(*(s32 *) (arg0 + 0x204) + 0x600);
        fn_80162108(0x1FA2);
        fn_8015CD98();
        fn_800AFD24((s32) (*(u16 *) (*(u8 **) (arg0 + 0x300) + 2)) >> 1, *(s32 *) (arg0 + 0x208), *(s32 *) (arg0 + 0x204));
        fn_8015CD34();
        fn_8015D974(*(s32 *) (arg0 + 0x204) + 0x1C0);
        if (*(f32 *) (arg0 + 0x224) < lbl_7_rodata_1CC) {
            fn_801621B0(*(s16 *) (lbl_8022BE28 + 0x30), *(f32 *) (arg0 + 0x228) * lbl_7_rodata_1DC);
        } else {
            fn_80162250(*(s16 *) (lbl_8022BE28 + 0x30), *(s16 *) (lbl_8022BE28 + 0x32), *(f32 *) (arg0 + 0x228) * lbl_7_rodata_1DC);
        }
        fn_8015CD98();
        fn_80162418(*(s16 *) (lbl_8022BE28), *(s32 *) (arg0 + 0x204), *(f32 *) (arg0 + 0x228) * lbl_7_rodata_1DC);
    }
block15:
    b0 = *(u32 *) (arg0 + 0x34);
    if (b0 >= 0xF) {
        goto block21;
    }
    if (b0 < 0xD) {
        goto block21;
    }
    var28 = 0;
    p = arg0;
    while (var28 < (s32) (s8) arg0[0x272]) {
        fn_800A7134(lbl_7_rodata_1B4, lbl_7_rodata_1B4, lbl_7_rodata_1B4, *(f32 *) (p + 0x2A0));
        var22 = (var28 / 5) * 0x1A9;
        var23 = (var28 % 5) * 0x3C;
        fn_800A719C(var22 + 0x1E, var23 + 0x55);
        fn_801F7320(&sp8, lbl_7_rodata_1EC, fn_800A6738(lbl_7_rodata_1E0, var28 + 1), *(u32 *) (p + 0x278));
        fn_800A719C((var22 + 0x96) - fn_800A6FE8(&sp8), var23 + 0x6F);
        fn_800A6738(lbl_7_rodata_1F0, (s32) &sp8);
        p += 4;
        var28 += 1;
    }
block21:
    fn_80177604();
    fn_8018079C(lbl_7_rodata_1BC, lbl_7_rodata_1C0, lbl_7_rodata_1C4, lbl_7_rodata_1BC, lbl_7_rodata_1F4, lbl_7_rodata_1F8);
}