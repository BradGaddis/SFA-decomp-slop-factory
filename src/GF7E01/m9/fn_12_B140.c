#include "types.h"

typedef struct { u32 x, y, z; } V3;

extern u32 fn_80122B14(void);
extern u32 fn_8001DA20(u32, void *);
extern void fn_8015E8A8(void *, const void *, const void *);
extern f32 fn_8015ECE4(void *);
extern void fn_8015E904(void *, void *);
extern void fn_800315D8(void *, void *, f32, s32);
extern void fn_80123F20(void *, void *);
extern void fn_80124060(void *, void *, s32, f32);
extern void fn_801227AC(void *, V3 *, f32);
extern void fn_80123D9C(void *, u32, s32, s32);
extern void fn_80121C0C(void *, void *, s32);
extern void fn_8003CFD0(void *, void *);
extern u8 lbl_80223CE8[];
extern u8 lbl_802B2900[];
extern V3 lbl_12_rodata_548;
extern f32 lbl_12_rodata_5A8[];
extern f32 lbl_12_rodata_5A4[];

void fn_12_B140(u8 *arg0) {
    u8 b[0x10] __attribute__((aligned(16)));
    u8 a[0x10] __attribute__((aligned(16)));
    V3 v __attribute__((aligned(16)));
    u16 flags;

    if (fn_80122B14() != 0 && *(s8 *) (arg0 + 0xFE) == 1) {
        fn_8001DA20(0, b);
        fn_8015E8A8(a, b, arg0 + 0x80);
        fn_8015ECE4(a);
        fn_8015E904(a, a);
        fn_800315D8(arg0 + 0x1F0, a, lbl_12_rodata_5A4[0], 0x44C);
        *(f32 *) (arg0 + 0x110) = *(f32 *) (arg0 + 0x1F0);
        *(f32 *) (arg0 + 0x114) = *(f32 *) (arg0 + 0x1F4);
        *(f32 *) (arg0 + 0x118) = *(f32 *) (arg0 + 0x1F8);
        fn_80123F20(arg0 + 0x90, arg0 + 0x1F0);
        fn_80124060(arg0, arg0 + 0x80, 0x3F, *(f32 *) (lbl_80223CE8 + 0xC78));
        v = lbl_12_rodata_548;
        fn_801227AC(arg0, &v, lbl_12_rodata_5A8[0]);
    }
    flags = *(u16 *) (arg0 + 0x100);
    if (flags & 0x4000) {
        if (flags & 0x2000) {
            fn_80123D9C(arg0 + 0x80, *(u32 *) (arg0 + 0xA8), 0x39, 0x230);
            fn_80121C0C(arg0 + 0x80, arg0 + 0x110, 2);
            *(u16 *) (arg0 + 0x100) &= ~0x2000;
        } else {
            fn_8003CFD0(lbl_802B2900, arg0);
        }
    }
}
