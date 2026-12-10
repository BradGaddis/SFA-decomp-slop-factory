#include "types.h"

typedef struct {
    f32 x, y, z;
} Vec;

typedef struct {
    Vec a;
    Vec b;
    u8 gap[8];
    Vec c;
} Frame;

extern u8 lbl_13_bss_190[];
extern u8 lbl_13_data_10[];
extern const f32 lbl_13_rodata_188;
extern const f32 lbl_13_rodata_18C;
extern const f32 lbl_13_rodata_1A4;
extern const f32 lbl_13_rodata_1AC;
extern const f32 lbl_80385B08;

extern void fn_13_1A60();
extern void fn_80040C8C(void *, void *, s32, f32);
extern void fn_8015D1C4();
extern void fn_80020318(void *);
extern void fn_8015D484(u32);
extern void fn_8015EA1C(void *, void *);
extern void fn_8015E8A8(void *, void *, void *);
extern void fn_800319F0(void *, void *, void *);
extern void fn_8003E828(s32);
extern void fn_8003E878(s32);

void fn_13_21A8(u8 *a) {
    Frame sp __attribute__((aligned(16)));
    u8 *g;
    u8 *d;
    Vec *lo;
    Vec *hi;
    u8 *p;
    u8 *q;
    f32 t;

    d = lbl_13_data_10;
    g = lbl_13_bss_190;
    fn_80040C8C(a + 0x110, d + 0x4C, 1, lbl_13_rodata_188);
    *(void **)(a + 0x20) = (void *)fn_13_1A60;
    *(u32 *)(a + 0x24) = 0;
    p = *(u8 **)(g + 0x2C0);
    if (p != 0) {
        if (*(u32 *)p == *(u32 *)(g + 0x2C4)) {
        } else {
            p = 0;
        }
    } else {
        p = 0;
    }
    if (p != 0) {
        *(f32 *)(g + 0x2B4) += lbl_80385B08 * lbl_13_rodata_18C;
        if (*(f32 *)(g + 0x2B4) > lbl_13_rodata_1A4) {
            *(f32 *)(g + 0x2B4) = lbl_13_rodata_1A4;
        }
        lo = (Vec *)(d + 0x30);
        hi = (Vec *)(d + 0x40);
        t = *(f32 *)(g + 0x2B4);
        sp.a.x = t * (hi->x - lo->x) + lo->x;
        sp.a.y = t * (hi->y - lo->y) + lo->y;
        sp.a.z = t * (hi->z - lo->z) + lo->z;
        fn_8015D1C4();
        fn_80020318(p + 0x80);
        fn_8015D484(*(u32 *)(p + 0x94));
        fn_8015EA1C(a + 0x40, &sp.a);
        q = *(u8 **)(g + 0x2B8);
        if (q != 0 && *(u32 *)q == *(u32 *)(g + 0x2BC)) {
        } else {
            q = 0;
        }
        if (q != 0) {
            sp.c.x = lbl_13_rodata_18C * (*(f32 *)(q + 0x80) + *(f32 *)(p + 0x80));
            sp.c.y = lbl_13_rodata_18C * (*(f32 *)(q + 0x84) + *(f32 *)(p + 0x84));
            sp.c.z = lbl_13_rodata_18C * (*(f32 *)(q + 0x88) + *(f32 *)(p + 0x88));
        } else {
            sp.c.x = *(f32 *)(p + 0x80);
            sp.c.y = *(f32 *)(p + 0x84);
            sp.c.z = *(f32 *)(p + 0x88);
        }
        fn_8015E8A8(&sp.b, a + 0x40, &sp.c);
        fn_800319F0(a + 0x50, a + 0x54, &sp.b);
    }
    *(s32 *)(a + 0x58) = -0x11C7;
    *(f32 *)(a + 0x1C0) = *(f32 *)(a + 0x40);
    *(f32 *)(a + 0x1C4) = *(f32 *)(a + 0x44);
    *(f32 *)(a + 0x1C8) = *(f32 *)(a + 0x48);
    *(u32 *)(a + 0x1D0) = *(u32 *)(a + 0x50);
    *(u32 *)(a + 0x1D4) = *(u32 *)(a + 0x54);
    *(u32 *)(a + 0x1D8) = *(u32 *)(a + 0x58);
    *(f32 *)(a + 0x128) = lbl_13_rodata_1AC;
    *(f32 *)(a + 0x5C) = lbl_13_rodata_1AC;
    *(f32 *)(a + 0x12C) = lbl_13_rodata_1A4;
    *(f32 *)(a + 0x60) = lbl_13_rodata_1A4;
    fn_8003E828(1);
    fn_8003E878(1);
}