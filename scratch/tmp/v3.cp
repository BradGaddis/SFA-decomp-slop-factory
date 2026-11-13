#include "types.h"

extern "C" u32 fn_8001FBCC(u8 *, u32, f32, f32);
extern "C" u32 fn_800260E4(u8 *, u32);
extern "C" u32 fn_80032D8C(u8 *, u32);

extern "C" void fn_800260A4();
extern "C" void fn_80026060();

__declspec(section ".data") extern u8 lbl_80223460[];
__declspec(section ".data") extern u8 lbl_80223490[];

extern "C" void fn_8002010C(u8 *arg0, u32 arg1, u32 arg2, f32 farg0, f32 farg1)
{
    f32 a;
    f32 b;
    f32 c;

    *(s8 *) (arg0 + 4) = (s8) arg1;
    switch (arg1) {
    case 0:
        *(s8 *) (arg0 + 5) = 0;
        return;
    case 1:
        *(s8 *) (arg0 + 5) = 1;
        *(void **) (arg0 + 0x2C) = (void *) fn_80026060;
        *(void **) (arg0 + 0x24) = (void *) fn_800260A4;
        a = *(f32 *) (lbl_80223460 + 0);
        b = *(f32 *) (lbl_80223460 + 4);
        *(f32 *) (arg0 + 0x9C) = a;
        c = *(f32 *) (lbl_80223460 + 8);
        *(f32 *) (arg0 + 0xA0) = b;
        *(f32 *) (arg0 + 0xA4) = c;
        *(u16 *) (arg0 + 6) = (u16) (*(u16 *) (arg0 + 6) | 1);
        ((f64 *) (arg0 + 0x40))[0] = ((f64 *) lbl_80223490)[0];
        ((f64 *) (arg0 + 0x40))[1] = ((f64 *) lbl_80223490)[1];
        ((f64 *) (arg0 + 0x40))[2] = ((f64 *) lbl_80223490)[2];
        ((f64 *) (arg0 + 0x40))[3] = ((f64 *) lbl_80223490)[3];
        ((f64 *) (arg0 + 0x40))[4] = ((f64 *) lbl_80223490)[4];
        ((f64 *) (arg0 + 0x40))[5] = ((f64 *) lbl_80223490)[5];
        ((f64 *) (arg0 + 0x40))[6] = ((f64 *) lbl_80223490)[6];
        ((f64 *) (arg0 + 0x40))[7] = ((f64 *) lbl_80223490)[7];
        return;
    case 2:
        *(s8 *) (arg0 + 5) = 3;
        fn_800260E4(arg0, arg2);
        return;
    case 9:
        *(s8 *) (arg0 + 5) = 0x43;
        fn_800260E4(arg0, arg2);
        *(u16 *) (arg0 + 0xC8) = (u16) (*(u16 *) (arg0 + 0xC8) | 0x400);
        return;
    case 3:
        *(s8 *) (arg0 + 5) = 7;
        fn_800260E4(arg0, arg2);
        return;
    case 4:
        *(s8 *) (arg0 + 5) = 0x27;
        fn_8001FBCC(arg0, arg2, farg0, farg1);
        return;
    case 5:
        *(s8 *) (arg0 + 5) = 0xF;
        fn_80032D8C(arg0, arg2);
        return;
    case 6:
    case 7:
        *(s8 *) (arg0 + 5) = 0x1F;
        fn_80032D8C(arg0, arg2);
        return;
    default:
        *(s8 *) (arg0 + 5) = 0;
        return;
    }
}
