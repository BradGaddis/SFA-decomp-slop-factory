#include "types.h"

extern "C" {
extern f32 lbl_80385DF4;
extern const s32 lbl_80389700;
extern f32 lbl_80389718;

void fn_800D5908(u32, void*, s32);
u32 fn_800D4BA4(u32);

u32 fn_800E8FBC(u32 arg0) {
    u32 b;
    f32 f;
    u32 a;

    f = lbl_80389718 * lbl_80385DF4;
    a = lbl_80389700;
    *(u8*)((u8*)&a + 3) = (u8)(s32)f;
    b = a;
    fn_800D5908(arg0, &b, -1);
    return fn_800D4BA4(arg0);
}
}
