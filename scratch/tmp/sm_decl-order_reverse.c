#include "types.h"

typedef struct {
    f32 z;
    f32 y;
    f32 x;
} Vec;

typedef struct {
    u32 b;
    u32 a;
} Pair;

typedef struct {
    s16 z;
    s16 y;
    s16 x;
} S16x3;

typedef struct {
    f32 v[2];
} Hdr;

typedef struct {
    f32 a70;
    s32 a6C;
    u8 pad6A[0x6C - 0x6A];
    s16 a68;
    f32 a64;
    u8 pad4D[0x64 - 0x4D];
    u8 a4C;
    u8 pad2C[0x4C - 0x2C];
    s32 a28;
    s32 a24;
    s32 a20;
    u8 pad1C[0x20 - 0x1C];
    f32 lerp[4];
    Vec pos;
} Dst;

extern const f32 lbl_12_rodata_86C;
extern const f32 lbl_12_rodata_870;
extern const f32 lbl_12_rodata_880;
extern const f32 lbl_12_rodata_8A0;
extern u8 lbl_80223CE8[];
extern u8 lbl_802B2900[];
extern f32 lbl_80385B08;

extern void fn_800D335C(void *, void *, void *, s32, void *, void *, s32, s32,
                        f32);
extern void fn_800D1780(Pair *, u32, u32, u32, s32, s32);
extern void fn_80106FBC(Dst *);
extern void fn_8003CFD0(void *, void *);

void fn_12_12B94(u8 *self) {
    Vec dir;
    Hdr hdr1;
    Pair p;
    Hdr hdr2;
    Pair res;
    S16x3 trig;
    Dst sp __attribute__((aligned(16)));
    s32 state;
    s32 i;
    u8 *src;
    f32 tz;
    f32 ty;
    f32 tx;
    f32 neg;
    f32 dz;
    f32 dx;
    f32 dy;
    f32 r;

    if (*(s8 *) (self + 0xFE) != 1) {
        goto block_16;
    }
    state = *(s32 *) (self + 0x34);
    if (state == 0) {
        *(s32 *) (self + 0x34) = state + 1;
        return;
    }
    if (state == 1) {
        u8 *b = *(u8 **) (self + 0x158);
        u8 *a = *(u8 **) (self + 0x154);
        dy = *(f32 *) (a + 0x84) - *(f32 *) (b + 0x84);
        dx = *(f32 *) (a + 0x80) - *(f32 *) (b + 0x80);
        r = lbl_12_rodata_86C * *(f32 *) (lbl_80223CE8 + 0x11B8);
        dz = *(f32 *) (a + 0x88) - *(f32 *) (b + 0x88);
        if (!((r * r) > ((dz * dz) + ((dx * dx) + (dy * dy))))) {
            goto block_14;
        }
        res.a = 0;
        res.b = -1;
        src = self;
        r = lbl_12_rodata_880;
        i = 0;
    loop_9:
        {
            u8 *q = *(u8 **) (src + 0x154);
            neg = -*(f32 *) (lbl_80223CE8 + 0x11B8);
            *(f32 *) (q + 0xE0) = r * *(f32 *) (q + 0xE0);
            *(f32 *) (q + 0xE4) = r * *(f32 *) (q + 0xE4);
            *(f32 *) (q + 0xE8) = r * *(f32 *) (q + 0xE8);
            *(u8 *) (q + 0xF9) = 1;
            tx = *(f32 *) (q + 0xE0) * neg;
            dir.x = tx;
            ty = *(f32 *) (q + 0xE4) * neg;
            dir.y = ty;
            tz = *(f32 *) (q + 0xE8) * neg;
            dir.z = tz;
            dir.x = tx + *(f32 *) (q + 0x80);
            dir.y = ty + *(f32 *) (q + 0x84);
            dir.z = tz + *(f32 *) (q + 0x88);
            trig.x = (s16) *(s32 *) (q + 0x90);
            trig.y = (s16) *(s32 *) (q + 0x94);
            trig.z = (s16) *(s32 *) (q + 0x98);
        }
        fn_800D335C(&hdr2, &res, self, 0x13F, &dir, &trig, 4, 1,
                    lbl_12_rodata_86C);
        p.a = res.a;
        p.b = res.b;
        fn_800D1780(&p, 0, 0, 0, 0, 1);
        i += 1;
        src += 4;
        if (i < 2) {
            goto loop_9;
        }
        fn_800D335C(&hdr1, &res, self, 0x71, &dir, &trig, 0, 1,
                    lbl_12_rodata_8A0);
        *(s32 *) (self + 0x34) = *(s32 *) (self + 0x34) + 1;
        *(f32 *) (self + 0x11C) = lbl_12_rodata_870;
        goto block_14;
    }
    if (state != 2) {
        goto block_14;
    }
    *(f32 *) (self + 0x11C) = *(f32 *) (self + 0x11C) - lbl_80385B08;
    if (*(f32 *) (self + 0x11C) <= lbl_12_rodata_870) {
        *(u8 *) (*(u8 **) (self + 0x154) + 0xF9) = 0;
        *(u8 *) (*(u8 **) (self + 0x158) + 0xF9) = 0;
        *(s32 *) (self + 0x34) = *(s32 *) (self + 0x34) + 1;
    }
block_14:
    fn_80106FBC(&sp);
    if ((s32) (sp.a6C - *(s16 *) (self + 0x150)) > 4) {
        fn_8003CFD0(lbl_802B2900, self);
    }
block_16:
    return;
}
