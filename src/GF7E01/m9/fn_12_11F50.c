#include "types.h"

extern u8 lbl_80223CE8[];
extern u8 lbl_802B2900[];
extern const f32 lbl_12_rodata_7D8[];
extern const f32 lbl_12_rodata_7B8[];
extern void fn_8003CFD0(void *, void *);
extern void fn_801243BC(void *);
extern void fn_8015D214(void *);
extern void fn_8015D660(s32);
extern void fn_8015D840(f32, f32, f32);
extern void fn_8015D25C(void *);
extern void fn_80025C58(void *);
extern void fn_12_122CC(u8 *);
extern void fn_800D31D8(void *, s32, f32);
extern void fn_80123D9C(void *, u32, s32, s32);
extern void fn_80121C0C(void *, void *, s32);

void fn_12_11F50(u8 *arg0) {
    u8 *p;
    s32 i;
    u8 *e;

    if (*(u32 *) (arg0 + 0x184) != *(u32 *) (arg0 + 0x10) ||
        *(u32 *) (arg0 + 0x188) != *(u32 *) (*(u32 *) (arg0 + 0x10))) {
        fn_8003CFD0(lbl_802B2900, arg0);
        return;
    }
    fn_801243BC(arg0 + 0xE8);
    p = *(u8 **) (arg0 + 0x10);
    fn_8015D214(p + 0x40);
    fn_8015D660(*(s8 *) (arg0 + 0x150) << 14);
    fn_8015D840(*(f32 *) (p + 0x1FC), *(f32 *) (p + 0x200), lbl_12_rodata_7D8[0]);
    fn_8015D660(*(u32 *) (p + 0x1F4));
    fn_8015D25C(arg0 + 0x40);
    if (*(u16 *) (arg0 + 0x6) & 0x2) {
        fn_80025C58(arg0);
    }
    *(f32 *) (arg0 + 0x16C) = *(f32 *) (arg0 + 0x70);
    *(f32 *) (arg0 + 0x170) = *(f32 *) (arg0 + 0x74);
    *(f32 *) (arg0 + 0x174) = *(f32 *) (arg0 + 0x78);
    *(f32 *) (arg0 + 0x178) = *(f32 *) (p + 0x80);
    *(f32 *) (arg0 + 0x17C) = *(f32 *) (p + 0x84);
    *(f32 *) (arg0 + 0x180) = *(f32 *) (p + 0x88);
    if (*(u8 *) (p + 0x1F1) != 0) {
        if (!(*(u16 *) (arg0 + 0x100) & 0x4000)) {
            *(u16 *) (arg0 + 0x6) |= 0x2;
        } else {
            *(u16 *) (arg0 + 0x6) &= ~0x2;
        }
        *(u16 *) (arg0 + 0x100) |= 0x1000;
        {
            u8 b = 0;
            if (*(u32 *) (arg0 + 0x154) != 0 &&
                *(u32 *) (*(u32 *) (arg0 + 0x154)) == *(u32 *) (arg0 + 0x158)) {
                b = 1;
            }
            if (!b) {
                fn_12_122CC(arg0);
            }
        }
    } else {
        *(u16 *) (arg0 + 0x6) &= ~0x2;
        *(u16 *) (arg0 + 0x100) &= ~0x1000;
        {
            u8 b = 0;
            if (*(u32 *) (arg0 + 0x154) != 0 &&
                *(u32 *) (*(u32 *) (arg0 + 0x154)) == *(u32 *) (arg0 + 0x158)) {
                b = 1;
            }
            if (b) {
                e = arg0;
                for (i = 0; i < 3; i++, e += 8) {
                    u8 c = 0;
                    if (*(u32 *) (e + 0x154) != 0 &&
                        *(u32 *) (*(u32 *) (e + 0x154)) == *(u32 *) (e + 0x158)) {
                        c = 1;
                    }
                    if (c) {
                        fn_800D31D8(e + 0x154, 1, lbl_12_rodata_7B8[0]);
                    }
                }
            }
        }
    }
    if (*(u16 *) (arg0 + 0x100) & 0x4000) {
        if (*(u16 *) (arg0 + 0x100) & 0x2000) {
            fn_80123D9C(arg0 + 0x70, *(u32 *) (arg0 + 0xA8), 0x39, 0x230);
            fn_80121C0C(arg0 + 0x70, arg0 + 0x110, 2);
            *(u8 *) (p + 0x23B) += 1;
            *(u16 *) (arg0 + 0x100) &= ~0x2000;
        } else {
            fn_8003CFD0(lbl_802B2900, arg0);
        }
    }
}
