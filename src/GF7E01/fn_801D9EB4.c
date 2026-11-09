#include "types.h"
void fn_801D9EB4(u32 arg0, u8 *p, u32 *out1, u32 *out2)
{
    s32 a = *(s32 *)(p + 0xC);
    s32 b = *(s32 *)(p + 0x8);
    s16 c = *(s16 *)(p + 0x1E);
    s32 d = *(s32 *)(p + 0x10);
    s32 e = *(s32 *)(p + 0x18);
    s32 f = *(s32 *)(p + 0x14);
    s32 v;
    v = (b * 0x34B54) + (a * 0xE0E) + ((a / 10) * 2) + (d * 60) + e + f;
    *out1 = v * 1000 + c * 500;
    *out2 = arg0;
}
