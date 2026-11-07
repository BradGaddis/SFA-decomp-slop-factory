#include "types.h"

extern "C" {
extern u8 lbl_802A2B60[];
extern u8 lbl_8025EF30[];
extern s32 lbl_80385B14;
extern f32 lbl_8038A154;
extern f32 lbl_8038A15C;
extern f32 lbl_8038A160;
extern f32 lbl_8038A164;
extern f32 lbl_8038A168;
extern f32 lbl_8038A16C;
extern f32 lbl_8038A170;
extern f32 lbl_8038A174;
extern f32 lbl_8038A178;
extern f32 lbl_8038A17C;
extern f32 lbl_8038A180;
extern f32 lbl_8038A184;
extern f32 lbl_8038A188;
extern f32 lbl_8038A18C;
extern f32 lbl_8038A190;
extern f32 lbl_8038A194;
extern f32 lbl_8038A198;
extern f32 lbl_8038A19C;
extern f32 lbl_8038A1A0;
extern f32 lbl_8038A1A4;
extern f32 lbl_8038A1A8;
extern f32 lbl_8038A1AC;
extern f32 lbl_8038A1B0;
extern f32 lbl_8038A1B4;
extern f32 lbl_8038A1B8;
extern f32 lbl_8038A1BC;
extern f32 lbl_8038A1C0;

extern void fn_800FADE0(f32 *p, s32 a, u32 b, f32 f1, f32 f2, f32 f3, f32 f4, f32 f5);
extern void fn_8016F89C(f32 *p);

void fn_8010B2BC(u8 *self) {
    u8 st;
    s32 g;

    st = *(u8 *)(lbl_802A2B60 + 0x13C);
    g = lbl_80385B14;
    if ((st != 4) && (st != 8) && ((u8)(st - 0x19) > 1) && (*(u16 *)(lbl_802A2B60 + 0x14A) & 0x10)) {
        return;
    }
    if (g > 4) {
        return;
    }
    switch (*(s32 *)(self + 0x90)) {
    case 1: case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9: case 0xA:
        switch (*(s32 *)(self + 0x94)) {
        case 0: case 1: case 2:
            fn_800FADE0((f32 *)(self + 0x40), 0, 0x10003087, *(f32 *)(self + 0xA4), lbl_8038A15C, lbl_8038A160, lbl_8038A154, lbl_8038A164);
            fn_8016F89C((f32 *)(self + 0x40));
            fn_800FADE0((f32 *)(self + 0x40), 0, 0x10003083, *(f32 *)(self + 0xA8), lbl_8038A168, lbl_8038A16C, lbl_8038A170, lbl_8038A174);
            fn_8016F89C((f32 *)(self + 0x40));
            fn_800FADE0((f32 *)(self + 0x40), 0, 0x10003084, *(f32 *)(self + 0xA8), lbl_8038A178, lbl_8038A16C, lbl_8038A17C, lbl_8038A174);
            fn_8016F89C((f32 *)(self + 0x40));
            break;
        case 3: case 4: case 5:
            fn_800FADE0((f32 *)(self + 0x40), 0, 0x10003087, *(f32 *)(self + 0xA4), lbl_8038A15C, lbl_8038A160, lbl_8038A154, lbl_8038A164);
            fn_8016F89C((f32 *)(self + 0x40));
            { s32 i = *(s32 *)(self + 0x90) * 0x18; u8 *p = (u8 *)lbl_8025EF30 + i; fn_800FADE0((f32 *)(self + 0x40), 3, *(s32 *)(lbl_8025EF30 + i), *(f32 *)(self + 0xAC), lbl_8038A180, lbl_8038A16C, (f32)*(s16 *)(p + 4), (f32)*(s16 *)(p + 6)); }
            fn_8016F89C((f32 *)(self + 0x40));
            { u8 *p = (u8 *)(lbl_8025EF30 + *(s32 *)(self + 0x90) * 0x18); fn_800FADE0((f32 *)(self + 0x40), 3, *(s32 *)(p + 8), *(f32 *)(self + 0xAC), lbl_8038A184, lbl_8038A16C, (f32)*(s16 *)(p + 0xC), (f32)*(s16 *)(p + 0xE)); }
            fn_8016F89C((f32 *)(self + 0x40));
            { u8 *p = (u8 *)(lbl_8025EF30 + *(s32 *)(self + 0x90) * 0x18); fn_800FADE0((f32 *)(self + 0x40), 3, *(s32 *)(p + 0x10), *(f32 *)(self + 0xAC), lbl_8038A188, lbl_8038A16C, (f32)*(s16 *)(p + 0x14), (f32)*(s16 *)(p + 0x16)); }
            fn_8016F89C((f32 *)(self + 0x40));
            break;
        }
        break;
    case 0xB:
        switch (*(s32 *)(self + 0x94)) {
        case 0: case 1: case 2:
        fn_800FADE0((f32 *)(self + 0x40), 0, 0x10003087, *(f32 *)(self + 0xA4), lbl_8038A15C, lbl_8038A160, lbl_8038A154, lbl_8038A164);
        fn_8016F89C((f32 *)(self + 0x40));
        fn_800FADE0((f32 *)(self + 0x40), 3, 0x10003086, *(f32 *)(self + 0xA8), lbl_8038A184, lbl_8038A16C, lbl_8038A18C, lbl_8038A190);
        fn_8016F89C((f32 *)(self + 0x40));
            break;
        }
        break;
    case 0xC:
        switch (*(s32 *)(self + 0x94)) {
        case 1: case 2: case 3:
            fn_800FADE0((f32 *)(self + 0x40), 0, 0x10003087, *(f32 *)(self + 0xA4), lbl_8038A15C, lbl_8038A160, lbl_8038A154, lbl_8038A164);
            fn_8016F89C((f32 *)(self + 0x40));
            fn_800FADE0((f32 *)(self + 0x40), 5, 0x10003083, *(f32 *)(self + 0xA8), lbl_8038A178, lbl_8038A16C, lbl_8038A170, lbl_8038A174);
            { f32 v = *(f32 *)(self + 0xB4); *(f32 *)(self + 0x64) = v; *(f32 *)(self + 0x60) = v; }
            *(f32 *)(self + 0x7C) = *(f32 *)(self + 0xBC);
            fn_8016F89C((f32 *)(self + 0x40));
            break;
        case 4: case 5:
            fn_800FADE0((f32 *)(self + 0x40), 0, 0x10003087, *(f32 *)(self + 0xA4), lbl_8038A15C, lbl_8038A160, lbl_8038A154, lbl_8038A164);
            fn_8016F89C((f32 *)(self + 0x40));
            fn_800FADE0((f32 *)(self + 0x40), 5, 0x10003083, *(f32 *)(self + 0xA8), lbl_8038A178, lbl_8038A16C, lbl_8038A170, lbl_8038A174);
            fn_8016F89C((f32 *)(self + 0x40));
            fn_800FADE0((f32 *)(self + 0x40), 3, 0x10003085, *(f32 *)(self + 0xAC), lbl_8038A178, lbl_8038A16C, lbl_8038A194, lbl_8038A174);
            { f32 v = *(f32 *)(self + 0xB8); *(f32 *)(self + 0x64) = v; *(f32 *)(self + 0x60) = v; }
            *(f32 *)(self + 0x7C) = *(f32 *)(self + 0xC0);
            fn_8016F89C((f32 *)(self + 0x40));
            break;
        case 6:
            fn_800FADE0((f32 *)(self + 0x40), 0, 0x10003087, *(f32 *)(self + 0xA4), lbl_8038A15C, lbl_8038A160, lbl_8038A154, lbl_8038A164);
            *(f32 *)(self + 0x7C) = *(f32 *)(self + 0xBC);
            fn_8016F89C((f32 *)(self + 0x40));
            fn_800FADE0((f32 *)(self + 0x40), 5, 0x10003083, *(f32 *)(self + 0xA8), lbl_8038A178, lbl_8038A16C, lbl_8038A170, lbl_8038A174);
            *(f32 *)(self + 0x7C) = *(f32 *)(self + 0xBC);
            fn_8016F89C((f32 *)(self + 0x40));
            fn_800FADE0((f32 *)(self + 0x40), 3, 0x10003085, *(f32 *)(self + 0xAC), lbl_8038A178, lbl_8038A16C, lbl_8038A194, lbl_8038A174);
            *(f32 *)(self + 0x7C) = *(f32 *)(self + 0xBC);
            fn_8016F89C((f32 *)(self + 0x40));
            break;
        }
        break;
    case 0xD:
        fn_800FADE0((f32 *)(self + 0x40), 5, 0x10003083, lbl_8038A198, lbl_8038A19C, lbl_8038A16C, lbl_8038A170, lbl_8038A174);
        *(f32 *)(self + 0x7C) = *(f32 *)(self + 0xBC);
        fn_8016F89C((f32 *)(self + 0x40));
        fn_800FADE0((f32 *)(self + 0x40), 3, 0x10003890, lbl_8038A198, lbl_8038A19C, lbl_8038A16C, lbl_8038A1A0, lbl_8038A174);
        *(f32 *)(self + 0x7C) = *(f32 *)(self + 0xBC);
        fn_8016F89C((f32 *)(self + 0x40));
        break;
    case 0xE:
        fn_800FADE0((f32 *)(self + 0x40), 0, 0x10000002, lbl_8038A1A4, lbl_8038A1A4, lbl_8038A16C, lbl_8038A1A8, lbl_8038A1AC);
        *(f32 *)(self + 0x7C) = *(f32 *)(self + 0xBC);
        fn_8016F89C((f32 *)(self + 0x40));
        if (*(s32 *)(self + 0x94) >= 2) {
            fn_800FADE0((f32 *)(self + 0x40), 0, 0x10003087, lbl_8038A1B0, lbl_8038A15C, lbl_8038A160, lbl_8038A154 + *(f32 *)(self + 0xA4), lbl_8038A164);
            if (*(s32 *)(self + 0x94) >= 5) {
                *(f32 *)(self + 0x7C) = lbl_8038A1B4 * *(f32 *)(self + 0xC0);
            } else {
                *(f32 *)(self + 0x7C) = lbl_8038A1B4;
            }
            fn_8016F89C((f32 *)(self + 0x40));
        }
        fn_800FADE0((f32 *)(self + 0x40), 5, 0x100039A7, lbl_8038A198 - *(f32 *)(self + 0xAC), lbl_8038A1B8, lbl_8038A16C, lbl_8038A1BC, lbl_8038A174);
        *(f32 *)(self + 0x7C) = *(f32 *)(self + 0xC0);
        fn_8016F89C((f32 *)(self + 0x40));
        fn_800FADE0((f32 *)(self + 0x40), 3, 0x100039A8, lbl_8038A198 + *(f32 *)(self + 0xAC), lbl_8038A1B8, lbl_8038A16C, lbl_8038A1BC, lbl_8038A174);
        *(f32 *)(self + 0x7C) = *(f32 *)(self + 0xC0);
        fn_8016F89C((f32 *)(self + 0x40));
        break;
    }
}
}
