#include "types.h"

extern "C" {
extern f32 lbl_80385DF4;
extern const s32 lbl_80389700;
extern f32 lbl_80389718;

void fn_800D5908(u32, void*, s32);
u32 fn_800D4BA4(u32);

u32 fn_800E8FBC(u32 arg0) {
    union { u32 w; u8 b[4]; } u;
    u32 b;

    u.w = lbl_80389700;
    u.b[3] = (u8)(s32)(lbl_80389718 * lbl_80385DF4);
    b = u.w;
    fn_800D5908(arg0, &b, -1);
    return fn_800D4BA4(arg0);
}
}
