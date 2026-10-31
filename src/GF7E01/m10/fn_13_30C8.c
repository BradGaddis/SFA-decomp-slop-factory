#include "types.h"

extern f32 lbl_80385B08[];
extern const f32 lbl_13_rodata_204[];
extern u8 lbl_13_bss_450[];
extern u8 lbl_802B2900[];
extern void fn_8015D214();
extern void fn_8015EA1C();
extern void fn_13_36C0();
extern void fn_8003CFD0();

void fn_13_30C8(u8 *self) {
    u8 v[0x10] __attribute__((aligned(16)));
    u8 w[0x18] __attribute__((aligned(16)));
    u8 *p;

    *(f32 *) (self + 0x54) -= lbl_80385B08[0];
    if (*(f32 *) (self + 0x54) <= lbl_13_rodata_204[0]) {
        p = *(u8 **) lbl_13_bss_450;
        if (p != NULL && *(u32 *) p == *(u32 *) (lbl_13_bss_450 + 4)) {
            p = *(u8 **) lbl_13_bss_450;
        } else {
            p = NULL;
        }
        if (p != NULL) {
            fn_8015D214(p + 0x40);
            fn_8015EA1C(v, self + 0x40);
            *(f32 *) (w + 8) = *(f32 *) (v + 0);
            *(f32 *) (w + 0xC) = *(f32 *) (v + 4);
            *(f32 *) (w + 0x10) = *(f32 *) (v + 8);
            fn_13_36C0(*(u8 **) (self + 0x10), w, *(f32 *) (v + 4),
                       *(f32 *) (v + 0));
        }
        *(f32 *) (self + 0x54) = *(f32 *) (self + 0x58);
        *(u32 *) (self + 0x4C) -= 1;
        if (*(s32 *) (self + 0x4C) <= 0) {
            fn_8003CFD0(lbl_802B2900, self);
        }
    }
}
