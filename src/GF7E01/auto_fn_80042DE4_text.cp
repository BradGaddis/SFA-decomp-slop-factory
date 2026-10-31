#include "types.h"

extern "C" {

extern u8 lbl_80227000[];
extern f32 lbl_80387640;
extern void fn_8003E14C(u32, void*, void*, int);
extern u32 fn_8003E900(u32, int);
extern void fn_80040C8C(void*, void*, f32, int);
extern void fn_800406C8(void*, void*, f32, int);

void fn_80042DE4(u32 a, u8* b) {
    u8* t = lbl_80227000;
    u32 arr[3];
    arr[0] = (u32)b;
    arr[1] = (u32)(b + 0x80);
    arr[2] = (u32)(b + 0x90);
    fn_8003E14C(a, t + 0x1B8, arr, 1);
    u8* p;
    if ((p = (u8*)fn_8003E900(a, 0)) != 0) {
        fn_80040C8C(p + 0x110, t + 0x2C, lbl_80387640, 0);
        fn_800406C8(p + 0x17C, t + 0x4C, lbl_80387640, 0);
    }
    if ((p = (u8*)fn_8003E900(a, 1)) != 0) {
        fn_80040C8C(p + 0x110, t + 0xB0, lbl_80387640, 0);
        fn_800406C8(p + 0x17C, t + 0xD0, lbl_80387640, 0);
    }
    if ((p = (u8*)fn_8003E900(a, 2)) != 0) {
        fn_80040C8C(p + 0x110, t + 0x134, lbl_80387640, 0);
        fn_800406C8(p + 0x17C, t + 0x154, lbl_80387640, 0);
    }
}

}
