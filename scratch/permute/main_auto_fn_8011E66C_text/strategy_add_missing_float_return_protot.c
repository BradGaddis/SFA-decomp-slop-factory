#include "types.h"

s32 fn_8006F160(u32, void *);
f32 fn_80070990(u32, void *, f32);
void fn_8015D214(void *);
void fn_8015D840(f32, f32, f32);
void fn_8015D1C4(void);
u32 fn_801621B0(s32, f32);

__declspec(section ".data") extern u8 lbl_8025F760;
extern const f32 lbl_8038A6D8;
extern const f32 lbl_8038A738;
extern const f32 lbl_8038A6DC;

u32 fn_8011E66C(u8 *p) {
    u8 *q;
    s32 n;
    s32 i;
    s32 j;
    u8 *e;
    u8 *g;
    u32 *hf;
    u8 *b;
    u8 *c;
    u8 *d;
    u8 *base;
    f32 *fp;
    volatile u8 sp8;
    u8 x;
    f32 f31;
    f32 r;
    u32 id;
    u32 ret;

    q = *(u8 **)(p + 0xC0);
    base = p;
    g = &lbl_8025F760;
    hf = (u32 *)(g + 0x2FC);
    /* add `extern f32 fn_8006F160(s32);` at file scope if retail shows a bare `bl` with no conversion */
    n = fn_8006F160(*(u32 *)((u8 *)hf + 0x14), g) + 1;
    f31 = lbl_8038A6D8;
    e = q + ((s32)(s8) * (u8 *)(p + 0xC4) - n) * 0xC0;
    fp = (f32 *)&lbl_8025F760;
    d = base;
    for (i = 0; i < n; i++) {
        x = *(u8 *)(e + 0xB1);
        sp8 = (s8) (((x & 0x20) >> 4) | ((x >> 4) & 1));
        r = fn_80070990(*(u32 *)(e + 0xA8), e + 0x40, fp[(s8)sp8]);
        if (r > f31) {
            fn_8015D214(e + 0x40);
            fn_8015D840(lbl_8038A738 * *(f32 *)(d + 0xF8), lbl_8038A6D8,
                        lbl_8038A6D8);
            ret = fn_801621B0(0x128B, r);
        }
        e += 0xC0;
        d += 4;
    }
    b = base;
    c = g + 0x344;
    for (j = 0; j < 2; j++) {
        fn_8015D1C4();
        fn_8015D840(((f32 *)c)[0], ((f32 *)c)[1], ((f32 *)c)[2]);
        id = 0x11B0;
        if (*(s8 *)(b + 0xE0) == 5) {
            id = 0x11B1;
        }
        ret = fn_801621B0(id, lbl_8038A6DC);
        b += 0x14;
        c += 0xC;
    }
    return ret;
}
