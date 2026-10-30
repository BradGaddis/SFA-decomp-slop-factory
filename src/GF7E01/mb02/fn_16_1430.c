#include "types.h"

extern f32 lbl_80385B08[];
extern const f32 lbl_16_rodata_23C[];
extern u8 lbl_802B2900[];
extern s32 fn_80091020(s32, f32);
extern void fn_8003CE84(void *, void *);
extern void fn_8003CFD0(void *, void *);

void fn_16_1430(u8 *p) {
    *(f32 *)(p + 0x2a0) = *(f32 *)(p + 0x2a0) - lbl_80385B08[0];
    if (*(f32 *)(p + 0x2a0) <= lbl_16_rodata_23C[0]) {
        if (*(s32 *)(p + 0x2b8) != -1) {
            fn_80091020(*(s32 *)(p + 0x2b8), lbl_16_rodata_23C[0]);
        }
        fn_8003CE84(lbl_802B2900, p);
        fn_8003CFD0(lbl_802B2900, p);
    }
}
