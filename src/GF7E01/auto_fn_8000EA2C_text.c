#include "types.h"

extern s32 lbl_80385B58;
extern s32 lbl_80385B5C;
extern s32 lbl_80385B60;
extern f32 lbl_80385B64;
extern f32 lbl_80385B68;
extern f32 lbl_80385B6C;
extern const f32 lbl_80386C24;
extern f32 lbl_80386C30;

extern u32 fn_800A16AC(void);
extern void fn_800A16B4(s8);
extern void fn_800A0EEC(s32, s32, s32, s32, f32, f32, f32, f32);

void fn_8000EA2C(u32 arg0, u32 arg1, u32 arg2) {
    s8 temp;

    temp = fn_800A16AC();
    lbl_80385B58 = arg0;
    lbl_80385B5C = arg1;
    lbl_80385B60 = arg2;
    fn_800A16B4(1);
    if (lbl_80385B58 != 0) {
        lbl_80385B64 = (f32) lbl_80385B58;
        lbl_80385B68 = lbl_80385B6C;
    } else if (lbl_80385B5C != 0) {
        lbl_80385B64 = (f32) lbl_80385B5C;
        lbl_80385B68 = lbl_80386C30;
        lbl_80385B6C = lbl_80386C30;
        fn_800A0EEC(0, 0, 0x280, 0x1C0, lbl_80386C24, lbl_80386C24, lbl_80386C24, lbl_80386C30);
    } else if (lbl_80385B60 != 0) {
        lbl_80385B64 = (f32) lbl_80385B60;
        lbl_80385B6C = lbl_80385B68;
        fn_800A0EEC(0, 0, 0x280, 0x1C0, lbl_80386C24, lbl_80386C24, lbl_80386C24, lbl_80386C30);
    } else {
        lbl_80385B6C = lbl_80386C24;
    }
    fn_800A16B4(temp);
}
