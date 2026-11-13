#include "types.h"
extern "C" void g(u8 *p);
extern "C" s32 f(u32 a, u32 b, u32 c, u32 d, f32 x, f32 y) {
    u8 *p = (u8*)a;
    f32 v = x;
    *(f32*)(p+0x48) = y;
    *(f32*)(p+0x4C) = v * 3.0f;
    return 1;
}
