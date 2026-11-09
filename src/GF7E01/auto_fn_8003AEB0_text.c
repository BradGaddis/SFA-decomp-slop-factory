#include "types.h"

M2C_UNK fn_800951BC(s32, s32, f32, f32, f32);       /* extern */
__declspec(section ".data") extern u32 lbl_802B2900;
extern s32 lbl_80385AE4;
extern s32 lbl_80385AF4;
extern f32 lbl_80385AF8;
extern s32 lbl_80385AFC;
extern f32 lbl_80385B00;
extern s32 lbl_80385B04;
extern f32 lbl_80385B08;
extern const f32 lbl_80387498;
extern const f32 lbl_8038749C;

u32 fn_8003AEB0(u32 arg0, u32 arg1, u32 arg2, f32 farg0, f32 farg1) {
    f32 temp_f2;
    f32 temp_f3;
    s32 temp_r3;

    fn_8003B274(0U);
    temp_r3 = 0x3C00 / (s32) lbl_80385AF4;
    {
        s32 v = lbl_80385AF4;
        f32 x1 = (f32) v;
        f32 x2 = (f32) v;
        f32 x3 = (f32) v;
        temp_f2 = lbl_80387498 / x1;
        lbl_80385AFC = temp_r3;
        temp_f3 = x2;
        lbl_80385B00 = temp_f2;
        lbl_80385AF8 = temp_f3;
        lbl_80385B04 = 0x10000 / (s32) lbl_80385AF4;
        lbl_80385B08 = lbl_8038749C / x3;
        fn_800951BC(temp_r3, lbl_80385AF4, lbl_8038749C, temp_f2, temp_f3);
    }
    lbl_80385AE4 += 1;
    return fn_8003CC58(lbl_802B2900, 0U);
}
