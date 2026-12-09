#include "types.h"

typedef struct {
    u32 w[27];
} Blk6C;

typedef struct {
    u32 w[72];
} Blk120;

typedef struct {
    f32 x, y, z;
    u32 pad0;
    u32 a, b, c;
    u32 pad1;
} Ent;

typedef struct {
    u8 hi : 1;
    u8 lo : 7;
} B0;

extern u8 lbl_13_rodata_408;
extern u8 lbl_13_rodata_474;
extern u8 lbl_13_rodata_580;
extern u8 lbl_13_data_1A0;
extern u8 lbl_13_data_1B4;
extern f32 lbl_13_rodata_6BC;
extern u8 lbl_802A2B50;
extern u8 lbl_802B2900;

extern void *fn_8003D1D4(void *, void *, s32, s32);
extern void fn_8002010C(void *, s32, s32);
extern void fn_13_5300(void);
extern void fn_13_6C70(void);
extern void fn_13_6AC4(void);
extern u16 fn_80067D2C(s32, void *, s32, void *, s32);
extern void fn_800D335C(void *, void *, void *, s32, s32, s32, s32, f32, s32);
extern void fn_800D2EF8(void *, void *);

typedef struct {
    u8 pad0[0x20];
    u32 wB[27];
    u32 padA;
    f32 fA[27];
    u8 pad1[4];
    Ent fC[9];
} Sp;

typedef struct { u8 *v; } Holder;
typedef struct { u32 a, b; } Pair;

u8 *fn_13_6D34(u8 *arg0, s32 arg1) {
    Sp sp __attribute__((aligned(16)));
    u8 *h;
    Holder s;
    s32 i = arg1;
    s32 v;

    s.v = arg0;

    *(Blk6C *) (&sp.fA[0]) = *(const Blk6C *) &lbl_13_rodata_408;
    *(Blk6C *) (&sp.wB[0]) = *(const Blk6C *) &lbl_13_rodata_474;

    h = fn_8003D1D4(&lbl_802B2900, s.v, -1, 0x400);
    if (h == 0) {
        goto end;
    }
    fn_8002010C(h, 2, 3);
    *(void **) (h + 0x24) = (void *) fn_13_6C70;
    *(u32 *) (h + 0x2C) = 0;
    *(u16 *) (h + 0xC8) = *(u16 *) (h + 0xC8) | 0x100;
    *(u8 *) (h + 0xCC) = 0x1E;
    *(f32 *) (h + 0x80) = sp.fA[3 * i + 0];
    *(f32 *) (h + 0x84) = sp.fA[3 * i + 1];
    *(f32 *) (h + 0x88) = sp.fA[3 * i + 2];
    *(u32 *) (h + 0x90) = sp.wB[3 * i + 0];
    *(u32 *) (h + 0x94) = sp.wB[3 * i + 1];
    *(u32 *) (h + 0x98) = sp.wB[3 * i + 2];
    *(s32 *) (h + 0xE8) = (s32) (s8) (&lbl_13_data_1B4)[i];
    *(s32 *) (h + 0xEC) = i;
    *(u32 *) (h + 0xE0) = (u32) s.v;
    if (s.v != 0) {
        *(u32 *) (h + 0xE4) = *(u32 *) s.v;
    }
    v = (s16) *(s16 *) (&lbl_13_data_1A0 + i * 2);
    if ((s16) v >= 0) {
        *(u16 *) (h + 0xDC) = fn_80067D2C((s32) v, h, 0, h + 0x40, 0x1801);
    } else {
        *(u16 *) (h + 0xC8) = *(u16 *) (h + 0xC8) | 0x4000;
    }
    *(void **) (h + 0xC4) = (void *) fn_13_6AC4;
    *(Blk120 *) (&sp.fC[0]) = *(const Blk120 *) &lbl_13_rodata_580;

    s.v = (u8 *) fn_8003D1D4(&lbl_802B2900, h, -1, 0x400);
    if (s.v == 0) {
        goto end;
    }
    fn_8002010C(s.v, 1, 0);
    *(void **) (s.v + 0x20) = (void *) fn_13_5300;
    *(u16 *) (s.v + 0x06) = *(u16 *) (s.v + 0x06) & 0xFFFE;
    ((B0 *) (s.v + 0xB0))->hi = 1;
    *(f32 *) (s.v + 0x80) = sp.fC[i].x;
    *(f32 *) (s.v + 0x84) = sp.fC[i].y;
    *(f32 *) (s.v + 0x88) = sp.fC[i].z;
    *(u32 *) (s.v + 0x90) = sp.fC[i].a;
    *(u32 *) (s.v + 0x94) = sp.fC[i].b;
    *(u32 *) (s.v + 0x98) = sp.fC[i].c;
    if (i < 4) {
        fn_800D335C((u8 *) &sp, s.v + 0xC0, s.v, 0x257, 0, 0, 0, lbl_13_rodata_6BC, 1);
        *(Pair *) ((u8 *) &sp + 0x08) = *(Pair *) (s.v + 0xC0);
        fn_800D2EF8((u8 *) &sp + 0x08, s.v + 0x40);
    }
    fn_800D335C((u8 *) &sp + 0x10, s.v + 0xC8, s.v, 0x18A, (s32) &lbl_802A2B50, 0, 0,
                lbl_13_rodata_6BC, 1);
    *(Pair *) ((u8 *) &sp + 0x18) = *(Pair *) (s.v + 0xC8);
    fn_800D2EF8((u8 *) &sp + 0x18, s.v + 0x40);
end:
    return h;
}
