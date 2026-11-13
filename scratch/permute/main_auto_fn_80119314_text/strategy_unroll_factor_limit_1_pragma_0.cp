#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern "C" u8 *fn_8003D1D4(u8 *, u32, s32, s32);
extern "C" void fn_8002010C(u32, s32, s32);
extern "C" void fn_8011591C(void *, u32);
extern "C" void fn_80031484(u32);
extern "C" f32 fn_80066520(u32, s32, u32, s32);
extern "C" f32 fn_80014E84(u32, s16 *, s32, u32);
extern "C" void fn_8008C92C(u32, u32, u32, u32, s32, s32, s32, f32);
extern "C" void fn_801194C8(u32, u8 *);
extern "C" u32 fn_80091A44(s32, s32, s32, s32, s32, f32, f32);
extern "C" void fn_8011A564();
extern "C" void fn_8011A7A0();

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

__declspec(section ".data") extern u8 lbl_802B2900[];
__declspec(section ".data") extern f32 lbl_80223470[];
__declspec(section ".sdata") extern const f32 lbl_8038A5D4;
__declspec(section ".sdata") extern const f32 lbl_8038A5D8;
__declspec(section ".sdata") extern const f32 lbl_8038A670;

extern "C" void fn_80119314(u32 arg0, u8 *arg1, s32 arg2) {
    s16 sp8[3];
    u32 obj;
    f32 *p;
    f32 vx;
    f32 vy;
    f32 vz;

    obj = (u32)fn_8003D1D4(lbl_802B2900, arg0, -1, 0x150);
    if (obj != 0) {
        fn_8002010C(obj, 1, 0);
        *(u32 *)(obj + 0x20) = (u32)fn_8011A564;
        *(u32 *)(obj + 0x2C) = (u32)fn_8011A7A0;
        *(u16 *)(obj + 6) = *(u16 *)(obj + 6) | 1;
        vx = *(f32 *)(arg1 + 0);
        vy = *(f32 *)(arg1 + 4);
        vz = *(f32 *)(arg1 + 8);
        *(f32 *)(obj + 0x80) = vx;
        *(f32 *)(obj + 0x84) = vy;
        *(f32 *)(obj + 0x88) = vz;
        fn_8011591C(lbl_80223470, obj + 0x90);
        *(s8 *)(obj + 0xAC) = 5;
        *(f32 *)(obj + 0xC4) = lbl_8038A5D8;
        *(f32 *)(obj + 0xC8) = lbl_8038A5D4;
        fn_80031484(obj + 0x110);
        *(f32 *)(obj + 0x84) = lbl_8038A670 + fn_80066520(obj + 0x80, 0, obj, 0x7FF);
        sp8[0] = *(s32 *)(obj + 0x90);
        sp8[1] = *(s32 *)(obj + 0x94);
        sp8[2] = *(s32 *)(obj + 0x98);
        fn_8008C92C(obj + 0x80, obj + 0xE0, obj + 0xF8, obj + 0xD0, 0, 6, 0,
                    fn_80014E84(obj + 0x40, sp8, 0, obj + 0x80));
        obj = (u32)fn_8003D1D4(lbl_802B2900, obj, -1, 0x230);
        if (obj != 0) {
            p = lbl_80223470;
            *(f32 *)(obj + 0x100) = p[0];
            *(f32 *)(obj + 0x104) = p[1];
            *(f32 *)(obj + 0x108) = p[2];
            fn_801194C8(obj, arg1);
            *(s8 *)(obj + 0xEE) = arg2;
            *(s8 *)(obj + 0xEF) = 0xE;
            obj = fn_80091A44(arg2, 0xAF, 0, 0, 0, lbl_8038A5D4, lbl_8038A5D8);
        }
    }
    return;
}
