#include "types.h"

extern "C" {

extern u8 lbl_802271E0[];
extern f32 lbl_80387648;
extern void fn_8003E14C(u32, void*, void*, int);
extern u32 fn_8003E900(u32, int);
extern void fn_80040C8C(void*, void*, f32, int);
extern void fn_800406C8(void*, void*, f32, int);

void fn_80043144(u32 a, u8* b) {
    u8* t = lbl_802271E0;
    u32 arr[3];
    arr[0] = (u32)b;
    arr[1] = (u32)(b + 0x80);
    arr[2] = (u32)(b + 0x90);
    fn_8003E14C(a, t + 0xB0, arr, 1);
    u8* p;
    if ((p = (u8*)fn_8003E900(a, 0)) != 0) {
        fn_80040C8C(p + 0x110, t + 0x2C, lbl_80387648, 0);
        fn_800406C8(p + 0x17C, t + 0x4C, lbl_80387648, 0);
    }
}

}
