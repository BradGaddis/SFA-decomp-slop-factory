#include "types.h"
typedef struct S { u32 n; u32 pad; u8 *p; } S;
extern M2C_UNK __files;
extern u8 lbl_8_rodata_DF4[];
extern void fn_801F7510(void *, void *, ...);
extern void abort(void);
extern void fn_8_4AFDC(void *, u8 *, u8 *, u32, u8 *);
void *fn_8_4A2A8(void *dst, S *s, u32 off, u32 len, u32 arg4) {
    u32 n = s->n;
    u32 r;
    u8 sp8[8];
    *(u32*)((u8*)dst + 4) = 0;
    if (off > n) { fn_801F7510((u8*)&__files + 0xA0, lbl_8_rodata_DF4); abort(); }
    r = n - off;
    if (r > len) r = len;
    sp8[0] = sp8[4];
    fn_8_4AFDC(dst, s->p + off, s->p + off + r, arg4, sp8);
    return dst;
}
