#include "types.h"
extern u32 fn_80169320(u32 arg0);
extern s32 fn_8016110C(void *p);
void fn_80162078(u32 arg0)
{
    u32 v; s32 i; u16 n; u8 *q; u8 *p;
    v = fn_80169320(arg0);
    if (v == 0) return;
    p = (u8 *)v;
    if (p[8] < 4 || p[9] < 1) return;
    n = *(u16 *)(p + 0xA);
    q = p + 0x20;
    i = 0;
    while (i < n) { if (*(u32 *)(q + 0x24) != 0) fn_8016110C(q); i++; q += 0x80; }
}
