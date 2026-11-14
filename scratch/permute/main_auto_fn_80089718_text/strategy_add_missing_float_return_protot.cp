#include "types.h"

typedef struct {
    u8 pad00[0x06];
    u16 f06;
    u8 pad08[0x0E - 0x08];
    u16 f0e;
    u8 pad10[0x1C - 0x10];
    void *f1c;
    void *f20;
    u8 pad24[0x28 - 0x24];
    void *f28;
    void *f2c;
    u8 pad30[0x38 - 0x30];
    u16 f38;
    u16 f3a;
    u8 pad3c[0x3D8 - 0x3C];
    f32 f3D8;
    f32 f3DC;
    f32 f3E0;
} P;

typedef struct {
    f32 f00;
    f32 f04;
    f32 f08;
    f32 f0C;
    u8 pad10[0x28 - 0x10];
    s16 f28;
    s16 f2A;
    s16 f2C;
} Row;

typedef struct {
    u8 pad00[0x3C];
    f32 f3C;
    f32 f40;
    f32 f44;
    f32 f48;
    f32 f4C;
    f32 f50;
    f32 f54;
    f32 f58;
    f32 f5C;
    u16 f60;
    s16 f62;
    s16 f64;
    s16 f66;
} Sub;

extern "C" u8 lbl_802B2900[];
extern "C" u8 lbl_8022C7B0[];

extern "C" __declspec(section ".sdata") u8 lbl_80388438[];
extern "C" __declspec(section ".sdata") P *lbl_803853D0[];

extern "C" f32 lbl_80388414;
extern "C" f32 lbl_80388404;
extern "C" f32 lbl_80388440;
extern "C" f32 lbl_80388444;
extern "C" f32 lbl_80385B00;

extern "C" P *fn_8003D1D4(void *, void *, s32, u32);
extern "C" void fn_8003CE84(void *, void *);
extern "C" void fn_8003CFD0(void *, void *);
extern "C" s32 fn_80015AB8(s32);
extern "C" s32 fn_80015AFC(s32);
extern "C" void fn_80088AE8(void);
extern "C" void fn_80088B00(void);
extern "C" void fn_80089388(void);

extern "C" P *fn_80089718(void *arg0, s32 arg1, s32 arg2) {
    Row *row;
    P *p;
    Sub *s;
    P *old;
    s32 i;
    f32 c0;
    f32 c1;
    f32 c2;
    f32 c3;

    old = lbl_803853D0[arg2 & 1];
    if (old != 0) {
        fn_8003CE84(lbl_802B2900, old);
        fn_8003CFD0(lbl_802B2900, lbl_803853D0[arg2 & 1]);
        lbl_803853D0[arg2 & 1] = 0;
    }
    /* add `extern f32 fn_8003D1D4(s32);` at file scope if retail shows a bare `bl` with no conversion */
    p = fn_8003D1D4(lbl_802B2900, arg0, -1, 0x400);
    if (p != 0) {
        p->f0e = 0x3E4;
        p->f1c = lbl_80388438;
        p->f20 = (void *)fn_80089388;
        p->f28 = (void *)fn_80088AE8;
        p->f2c = (void *)fn_80088B00;
        p->f06 |= 1;
        p->f38 = arg1;
        row = (Row *)(lbl_8022C7B0 + arg1 * 0x50);
        c3 = lbl_80388404;
        c2 = lbl_80388444;
        c0 = lbl_80388414;
        c1 = lbl_80388440;
        s = (Sub *)p;
        for (i = 0; i < row->f2C; i++) {
            s->f3C = row->f00 * (f32)(fn_80015AB8(2) - 0x8000) / c1;
            s->f40 = row->f04 * (f32)(fn_80015AB8(2) - 0x8000) / c1;
            s->f44 = row->f08 * (f32)(fn_80015AB8(2) - 0x8000) / c1;
            s->f48 = c0;
            s->f4C = c0;
            s->f50 = c0;
            s->f54 = row->f0C * (lbl_80385B00 * (f32)(fn_80015AFC(2) - 0x80)) * c2;
            s->f58 = row->f0C * (lbl_80385B00 * (f32)(fn_80015AFC(2) - 0x80)) * c2;
            s->f5C = row->f0C * (lbl_80385B00 * (f32)(fn_80015AFC(2) - 0x80)) * c2;
            s->f60 = (s16)(fn_80015AFC(2) << 8);
            s->f62 = (s16)((row->f28 * (fn_80015AFC(2) - 0x80)) >> 7);
            s->f64 = 0;
            s->f66 = row->f2A;
            p->f3D8 = c3;
            p->f3DC = c3;
            p->f3E0 = c0;
            s->f48 = c0;
            s->f4C = c0;
            s->f50 = c0;
            s = (Sub *)((u8 *)s + 0x2C);
        }
        p->f3a = arg2 & 1;
        lbl_803853D0[arg2 & 1] = p;
    }
    return p;
}
