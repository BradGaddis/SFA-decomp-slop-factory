#include "types.h"

extern void fn_801DA180(s32 a, u8 *s, s32 *out, s32 *outa)
{
    s32 h = *(s32 *)(s + 0x8);
    s32 m = *(s32 *)(s + 0xc);
    s32 sec = *(s32 *)(s + 0x10);
    s32 lo = *(s32 *)(s + 0x14) + *(s32 *)(s + 0x18);
    s16 f = *(s16 *)(s + 0x1e);

    s32 t = m * 60 + h * 3600 + sec;

    *out = f * 500 + (lo * 1000 + t * a);
    *outa = a;
}
