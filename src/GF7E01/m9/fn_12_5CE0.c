#include "types.h"

extern u8 lbl_12_rodata_234[];
extern u8 lbl_12_rodata_240[];
extern u8 lbl_12_rodata_254[];
extern u8 lbl_12_rodata_2F8[];
extern u8 lbl_8021D22C[];
extern u8 lbl_802B2900[];
extern f32 lbl_80385B08;

extern void fn_8003CFD0(void *, void *);
extern void fn_80125BDC(void *);
extern void fn_801243BC(void *);
extern void fn_8009145C(s32, void *, u32, u32, f32, f32);
extern void fn_800D335C(void *, u32, u32, u32, void *, u32, u32, u32, f32);
extern void fn_800D2044(void *, u32, u32);
extern void fn_80121C0C(void *, void *, u32);
extern void fn_80121A08(void *, u32);

void fn_12_5CE0(u8 *arg0) {
    u8 loc[21];
    s32 id;
    u32 a;
    u32 b;

    if (*(u32 *) (arg0 + 0x150) != *(u32 *) (arg0 + 0x10) ||
        *(u32 *) (arg0 + 0x154) != *(u32 *) (*(u32 *) (arg0 + 0x10))) {
        fn_8003CFD0(lbl_802B2900, arg0);
        return;
    }
    if (*(u16 *) (arg0 + 0x100) & 0x1000) {
        fn_80125BDC(arg0 + 0x158);
        if (*(f32 *) (arg0 + 0x188) <= *(f32 *) lbl_12_rodata_234) {
            *(f32 *) (arg0 + 0x11c) += lbl_80385B08;
        }
        if (*(f32 *) (arg0 + 0x11c) > *(f32 *) lbl_12_rodata_2F8) {
            *(f32 *) (arg0 + 0x11c) = *(f32 *) lbl_12_rodata_234;
            *(f32 *) (arg0 + 0x188) = *(f32 *) (arg0 + 0x190);
        }
    }
    fn_801243BC(arg0 + 0xe8);
    if (!(*(u16 *) (arg0 + 0x100) & 0x4000)) {
        return;
    }
    if (*(u16 *) (arg0 + 0x100) & 0x2000) {
        id = 69;
        if (*(s32 *) (arg0 + 0xa8) == 0x16B1) {
            id = 70;
        }
        fn_8009145C(id, arg0 + 0x70, 0, 0, *(f32 *) lbl_12_rodata_240,
                    *(f32 *) lbl_12_rodata_234);
        fn_800D335C(loc + 8, 0, 0, 0x227, arg0 + 0x70, 0, 0, 1,
                    (*(s32 *) (arg0 + 0xa8) == 0x16B1) ? *(f32 *) lbl_12_rodata_2F8
                                                      : *(f32 *) lbl_12_rodata_254);
        a = *(u32 *) (loc + 8);
        b = *(u32 *) (loc + 0xc);
        *(u32 *) (loc + 0x10) = a;
        *(u32 *) (loc + 0x14) = b;
        *(u32 *) (loc + 0x0) = a;
        *(u32 *) (loc + 0x4) = b;
        fn_800D2044(loc, 1, a);
        *(u16 *) (arg0 + 0x100) &= ~0x2000;
        if (*(s32 *) (arg0 + 0xa8) != 0x16B1) {
            fn_80121C0C(arg0 + 0x70, lbl_8021D22C, 0);
        }
        if (*(s8 *) (arg0 + 0x1a0) != 0 && *(s16 *) (arg0 + 0xde) <= 0) {
            fn_80121A08(arg0 + 0x70, 0x18);
        }
    } else {
        fn_8003CFD0(lbl_802B2900, arg0);
    }
}
