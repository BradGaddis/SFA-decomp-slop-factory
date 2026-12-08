#include "types.h"

typedef struct {
    u32 w[27];
} Blk6C;

typedef struct {
    u32 w[72];
} Blk120;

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
    f32 fA[27];
    u8 pad1[4];
    f32 fC[72];
} Sp;

void fn_13_6D34(u8 *arg0, s32 arg1) {
    Sp sp __attribute__((aligned(16)));
    u8 *h;
    u8 *p;
    s32 i = arg1;
    s32 v;
    u32 one;

    *(Blk6C *) (&sp.fA[0]) = *(const Blk6C *) &lbl_13_rodata_408;
    *(Blk6C *) (&sp.wB[0]) = *(const Blk6C *) &lbl_13_rodata_474;

    h = fn_8003D1D4(&lbl_802B2900, arg0, -1, 0x400);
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
    *(u32 *) (h + 0xE0) = (u32) arg0;
    if (arg0 != 0) {
        *(u32 *) (h + 0xE4) = *(u32 *) arg0;
    }
    v = (s16) *(s16 *) (&lbl_13_data_1A0 + i * 2);
    if ((s16) v < 0) {
        *(u16 *) (h + 0xC8) = *(u16 *) (h + 0xC8) | 0x4000;
    } else {
        *(u16 *) (h + 0xDC) = fn_80067D2C((s32) v, h, 0, h + 0x40, 0x1801);
    }
    *(void **) (h + 0xC4) = (void *) fn_13_6AC4;
    *(Blk120 *) (&sp.fC[0]) = *(const Blk120 *) &lbl_13_rodata_580;

    p = fn_8003D1D4(&lbl_802B2900, h, -1, 0x400);
    if (p == 0) {
        goto end;
    }
    fn_8002010C(p, 1, 0);
    *(void **) (p + 0x20) = (void *) fn_13_5300;
    *(u16 *) (p + 0x06) = *(u16 *) (p + 0x06) & 0xFFFE;
    one = 1;
    *(u8 *) (p + 0xB0) = (*(u8 *) (p + 0xB0) & ~0x80) | (u8) (one << 7);
    *(f32 *) (p + 0x80) = sp.fC[8 * i + 0];
    *(f32 *) (p + 0x84) = sp.fC[8 * i + 1];
    *(f32 *) (p + 0x88) = sp.fC[8 * i + 2];
    *(u32 *) (p + 0x90) = *(u32 *) ((u8 *) sp.fC + 0x10 + 32 * i);
    *(u32 *) (p + 0x94) = *(u32 *) ((u8 *) sp.fC + 0x14 + 32 * i);
    *(u32 *) (p + 0x98) = *(u32 *) ((u8 *) sp.fC + 0x18 + 32 * i);
    if (i < 4) {
        fn_800D335C((u8 *) &sp, h + 0xC0, h, 0x257, 0, 0, 0, lbl_13_rodata_6BC, 1);
        *(u32 *) ((u8 *) &sp + 0x08) = *(u32 *) (h + 0xC0);
        *(u32 *) ((u8 *) &sp + 0x0C) = *(u32 *) (h + 0xC4);
        fn_800D2EF8((u8 *) &sp + 0x08, h + 0x40);
    }
    fn_800D335C((u8 *) &sp + 0x10, h + 0xC8, h, 0x18A, (s32) &lbl_802A2B50, 0, 0,
                lbl_13_rodata_6BC, 1);
    *(u32 *) ((u8 *) &sp + 0x18) = *(u32 *) (h + 0xC8);
    *(u32 *) ((u8 *) &sp + 0x1C) = *(u32 *) (h + 0xCC);
    fn_800D2EF8((u8 *) &sp + 0x18, h + 0x40);
end:
    return;
}