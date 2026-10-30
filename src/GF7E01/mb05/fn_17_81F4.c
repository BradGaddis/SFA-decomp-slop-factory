#include "types.h"

extern s32 fn_80091E9C(s32, s32, s32, s32, f32, f32);
extern void fn_80091020(void *, f32);
extern void fn_8003CFD0(u8 *, void *);
extern f32 lbl_80385B08;
extern const f32 lbl_17_rodata_1C8;
extern const f32 lbl_17_rodata_C0;
extern const f32 lbl_17_rodata_C8;
extern u8 lbl_802B2900[];

void fn_17_81F4(u8 *p) {
    f32 v = *(f32 *)(p + 0x110);

    *(f32 *)(p + 0x110) = v - lbl_80385B08;
    if (*(f32 *)(p + 0x110) < lbl_17_rodata_C0) {
        fn_80091020((void *)fn_80091E9C(0x26, 0, 0, 0, lbl_17_rodata_C8,
                                        lbl_17_rodata_C0), lbl_17_rodata_1C8);
        fn_8003CFD0(lbl_802B2900, p);
    }
}
