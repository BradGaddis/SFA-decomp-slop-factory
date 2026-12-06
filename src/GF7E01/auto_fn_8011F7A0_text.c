#include "types.h"

typedef struct { f32 x, y, z; } Vec;

extern u8 lbl_802A2B60[];
extern u8 lbl_802B2900[];
extern u8 lbl_8025F7C0[];
extern u8 lbl_8025F7E4[];
extern u8 lbl_8021D1E0[];
extern Vec lbl_80223460;
extern f32 lbl_8038A6D8;
extern f32 lbl_8038A6E0;

extern void fn_801201FC(u8 *, u8 *, s16 *, s32);
extern void *fn_8003D1D4(u8 *, u32, s32, u32);
extern void fn_8002010C(void *, s32, s32);
extern void *fn_8015FFD4(s32);
extern void fn_8003CFD0(u8 *, void *);
extern void fn_8015E8DC(f32 *, f32 *, f32);
extern void fn_80014E84(void *, s16 *, f32 *, s32);
extern s32 fn_80067D2C(s32, void *, s32, void *, s32);
extern void *memcpy();

extern void fn_8011FA4C(void);
extern void fn_80120128(void);
extern void fn_801216F8(void);
extern void fn_80121664(void);

void fn_8011F7A0(u8 *arg0) {
    s16 v[3];
    s16 w[3];
    u8 *o;
    u8 *base;
    u8 *p;
    u8 *s;
    u32 j;
    s32 i;

    for (j = 0; j < 3; j++) {
        v[0] = 0;
        v[1] = 0;
        v[2] = 0;
        fn_801201FC(arg0, lbl_8025F7C0 + j * 12, v, 0);
    }
    if (*(u8 *)(lbl_802A2B60 + 0x13d) == 1)
        return;
    o = fn_8003D1D4(lbl_802B2900, (u32)arg0, -1, 0x170);
    if (o == 0)
        return;
    fn_8002010C(o, 1, 0);
    *(u32 *)(o + 0x20) = (u32)fn_8011FA4C;
    *(u32 *)(o + 0x2c) = (u32)fn_80120128;
    *(u32 *)(o + 0x24) = (u32)fn_801216F8;
    *(u32 *)(o + 0x28) = (u32)fn_80121664;
    *(u16 *)(o + 6) = *(u16 *)(o + 6) | 1;
    *(u8 *)(o + 0xc4) = 20;
    base = fn_8015FFD4(0xF00);
    if (base != 0) {
        f32 c = lbl_8038A6D8;
        f32 ax = lbl_80223460.x;
        f32 ay = lbl_80223460.y;
        f32 az = lbl_80223460.z;
        p = base;
        for (i = 0; i < 20; i++) {
            memcpy(p, o, 0x38);
            *(s32 *)(p + 0x34) = -1;
            memcpy(p + 0x40, lbl_8021D1E0, 0x40);
            *(f32 *)(p + 0x80) = c;
            *(f32 *)(p + 0x84) = c;
            *(f32 *)(p + 0x88) = c;
            *(u32 *)(p + 0x90) = 0;
            *(u32 *)(p + 0x94) = 0;
            *(u32 *)(p + 0x98) = 0;
            *(f32 *)(p + 0x9c) = ax;
            *(f32 *)(p + 0xa0) = ay;
            *(f32 *)(p + 0xa4) = az;
            *(u32 *)(p + 0xa8) = 0;
            *(u8 *)(p + 0xac) = 0;
            *(u16 *)(p + 0xb0) = 0;
            p += 0xc0;
        }
    } else {
        base = 0;
    }
    *(u8 **)(o + 0xc0) = base;
    if (*(u32 *)(o + 0xc0) == 0) {
        fn_8003CFD0(lbl_802B2900, o);
        return;
    }
    s = *(u8 **)(o + 0xc0);
    {
    f32 e0 = lbl_8038A6E0;
    for (i = 0; i < 20; i++) {
        u8 *e = lbl_8025F7E4 + i * 0x14;
        *(f32 *)(s + 0x80) = *(f32 *)(e + 8);
        *(f32 *)(s + 0x84) = *(f32 *)(e + 0xc);
        *(f32 *)(s + 0x88) = *(f32 *)(e + 0x10);
        fn_8015E8DC((f32 *)(s + 0x80), (f32 *)(s + 0x80), e0);
        *(volatile u32 *)(s + 0x90) = 0;
        *(volatile u32 *)(s + 0x94) = 0;
        *(volatile u32 *)(s + 0x98) = 0;
        w[0] = (s16)*(volatile u32 *)(s + 0x90);
        w[1] = (s16)*(volatile u32 *)(s + 0x94);
        w[2] = (s16)*(volatile u32 *)(s + 0x98);
        fn_80014E84(s + 0x40, w, (f32 *)(s + 0x80), *(u8 *)(s + 0xac));
        *(s32 *)(s + 0x34) = fn_80067D2C(*(u32 *)(e + 4), s, 0, s + 0x40, 0x21ff);
        *(u32 *)(s + 0xa8) = *(u32 *)(e + 0);
        s += 0xc0;
    }
    }
}
