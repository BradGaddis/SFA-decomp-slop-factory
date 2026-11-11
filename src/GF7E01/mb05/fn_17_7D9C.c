#include "types.h"

extern void fn_17_8280();
extern u8 lbl_802B2900[];
extern void *fn_8003D1D4(void *, void *, s32, s32);
extern void fn_8003CE84(void *, void *);
extern void fn_8003CFD0(void *, void *);
extern f32 fn_8015F068(s32);
extern f32 fn_8015EFD0(s32);
extern void fn_8015E904(void *, void *);
extern void fn_8015E8DC(void *, void *, f32);
extern void fn_8015D214(void *);
extern void fn_8015D2A4(s32);
extern void fn_8015D25C(void *);
extern s32 fn_80091E9C(s32, s32, s32, s32, f32, f32);

extern const f32 lbl_17_rodata_1CC;
extern const f32 lbl_17_rodata_C0;
extern const f32 lbl_17_rodata_C8;
extern const f32 lbl_17_rodata_CC;
extern s32 lbl_80385AFC;
extern f32 lbl_80385B00;

void fn_17_7D9C(u8 *arg0) {
    f32 sp8[3];
    u8 *obj;
    s32 a;
    f32 t1;
    f32 t2;

    switch (*(s32 *) (arg0 + 0x34)) {
    case 0:
        obj = fn_8003D1D4(lbl_802B2900, arg0, -1, 0xD0);
        if (obj != NULL) {
            *(u8 **) (obj + 0x38) = arg0;
            *(s32 *) (obj + 0x3C) = 0xD;
            *(f32 *) (obj + 0x40) = lbl_17_rodata_C0;
            *(void **) (obj + 0x20) = (void *) fn_17_8280;
        }
        *(u8 *) (arg0 + 0x2D3) = 0;
        *(s32 *) (arg0 + 0x34) += 1;
        break;
    case 1:
        if (*(u8 *) (arg0 + 0x2D3) != 0) {
            a = *(s32 *) (arg0 + 0x10C) * 0x2AAA;
            t1 = lbl_17_rodata_1CC * fn_8015F068(a);
            t2 = lbl_17_rodata_1CC * fn_8015EFD0(a);
            sp8[0] = t1 - *(f32 *) (arg0 + 0x70);
            sp8[1] = t2 - *(f32 *) (arg0 + 0x74);
            sp8[2] = lbl_17_rodata_C0 - *(f32 *) (arg0 + 0x78);
            fn_8015E904(sp8, sp8);
            fn_8015E8DC(arg0 + 0x2D4, sp8, lbl_17_rodata_CC * lbl_80385B00);
            *(s32 *) (arg0 + 0x24) = 0;
            fn_80091E9C(0x39, 0, 0, 0, lbl_17_rodata_C8, lbl_17_rodata_C0);
            *(s32 *) (arg0 + 0x34) += 1;
        }
        break;
    case 2:
        fn_8015D214(arg0 + 0x40);
        fn_8015D2A4((-(lbl_80385AFC << 9)) >> 8);
        fn_8015D25C(arg0 + 0x40);
        *(f32 *) (arg0 + 0x70) += *(f32 *) (arg0 + 0x2D4);
        *(f32 *) (arg0 + 0x74) += *(f32 *) (arg0 + 0x2D8);
        *(f32 *) (arg0 + 0x78) += *(f32 *) (arg0 + 0x2DC);
        if (*(f32 *) (arg0 + 0x78) < lbl_17_rodata_C0) {
            fn_8003CE84(lbl_802B2900, arg0);
            fn_8003CFD0(lbl_802B2900, arg0);
        }
        break;
    }
}
