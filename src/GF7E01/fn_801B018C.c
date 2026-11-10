#include "types.h"

__declspec(section ".rodata") extern f64 lbl_80219F68;
__declspec(section ".rodata") extern f64 lbl_80219F70;
__declspec(section ".rodata") extern f64 lbl_80219F78;
__declspec(section ".rodata") extern f64 lbl_80219F80;

extern u8 lbl_80365EC8[];
extern s32 fn_801B028C(void);
extern f64 fn_801FF5C8(f64);

typedef union {
    u32 w[2];
    f64 d;
} Conv;
void fn_801B018C(void) {
    u8 *base;
    f64 *pp;
    f64 *qq;
    f64 *p;
    f64 *q;
    s32 i;
    s32 j;
    f64 c1;
    f64 c0;
    f64 c2;
    u32 r;
    Conv c;
    base = lbl_80365EC8;
    r = fn_801B028C();
    *(s32 *) (base + 0x400) = r;
    c0 = lbl_80219F68;
    p = (f64 *) base;
    q = (f64 *) (base + 0x200);
    c1 = lbl_80219F70;
    c2 = lbl_80219F80;
    for (i = 0; i < 8; i++) {
        f64 amp;
        f64 basev;

        if (i == 0) { amp = lbl_80219F78; } else { amp = lbl_80219F68; }
        c.w[0] = 0x43300000;
        c.w[1] = (u32) i ^ 0x80000000;
        pp = p;
        qq = q;
        basev = c2 * (c.d - c1);
        for (j = 0; j < 8; j++) {
            f64 v;

            c.w[0] = 0x43300000;
            c.w[1] = (u32) j ^ 0x80000000;
            v = amp * fn_801FF5C8(basev * (c0 + (c.d - c1)));
            *pp++ = v;
            *qq = v;
            qq += 8;
        }
        p += 8;
        q += 1;
    }
}
