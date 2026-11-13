#pragma ppc_unroll_factor_limit 1
#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

extern "C" u8 lbl_802A2B60[];
extern "C" u8 lbl_802B2900[];
extern "C" const f32 lbl_803870B8;
extern "C" f32 lbl_803870C8;
extern "C" const f32 lbl_803870D8;
extern "C" void *fn_8003D1D4(void *, s32, s32, s32);
extern "C" u32 fn_8001F194(u32);
extern "C" void fn_800264B8(void);
extern "C" void fn_800D335C(void *, void *, s32, s32, void *, s32, s32, s32, f32);
extern "C" u32 fn_8009145C(u32, void *, s32, s32, f32, f32);

extern "C" u32 fn_80026670(u32 arg0, u8 *arg1, u32 arg2, u32 arg3) {
    u8 *p;
    u8 sp8[8];
    u32 res;
    f32 ax, ay, az;

    p = (unsigned char *) (fn_8003D1D4((void *)(lbl_802B2900),*(s32 *) (&lbl_802A2B60[0x18C]),-1,0x400));
    if (p != 0) {
        res = fn_8001F194((u16) arg2);
        *(void **) (p + 0x20) = (void *) fn_800264B8;
        *(s32 *) (p + 0x2C) = 0;
        *(u32 *) (p + 0xC0) = arg2;
        *(s16 *) (p + 0xD4) = (s16) arg3;
        *(f32 *) (p + 0xC4) = lbl_803870B8;
        *(f32 *) (p + 0xC8) = lbl_803870D8;
        *(f32 *) (p + 0xCC) = lbl_803870B8;
        *(f32 *) (p + 0xD0) = (f32) * (s16 *) (res + 6);
        ax = *(f32 *) (arg1 + 0);
        ay = *(f32 *) (arg1 + 4);
        az = *(f32 *) (arg1 + 8);
        *(f32 *) (p + 0x80) = ax;
        *(f32 *) (p + 0x84) = ay;
        *(f32 *) (p + 0x88) = az;
        *(u16 *) (p + 6) |= 1;
        fn_800D335C(sp8, p + 0xD8, 0, 0x2A2, arg1, 0, 0, 1, lbl_803870C8);
    }
    return fn_8009145C(0x85, arg1, 0, 0, lbl_803870C8, lbl_803870B8);
}
