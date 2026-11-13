#include "types.h"

typedef struct {
    u8 pad00[0x12];
    s16 f12;
    u8 pad14[0x1C - 0x14];
    f32 f1c;
    f32 f20;
    f32 f24;
    f32 f28;
    f32 f2c;
} E;

typedef struct {
    u8 pad00[0x1C];
    void *f1c;
    u8 pad20[0x38 - 0x20];
    f32 f38;
} Q;

typedef struct {
    u8 pad00[0x0E];
    u16 f0e;
    u8 pad10[0x1C - 0x10];
    void *f1c;
    void *f20;
    u8 pad24[0x28 - 0x24];
    void *f28;
    u8 pad2c[0x38 - 0x2C];
    f32 f38;
    f32 f3c;
    f32 f40;
    f32 f44;
    f32 f48;
    f32 f4c;
    f32 f50;
    f32 f54;
    f32 f58;
    u16 f5c;
    s16 f5e;
    u8 pad60[0x180 - 0x60];
    u8 f180;
    u8 pad181[0x194 - 0x181];
    f32 f194;
} S;

extern "C" u8 lbl_802B2900[];
extern "C" u8 lbl_8020B378[];

extern "C" __declspec(section ".sdata") S *lbl_80385EC0;
extern "C" __declspec(section ".sdata") Q *lbl_80385DD0;

extern "C" f32 lbl_80388460;
extern "C" f32 lbl_80388448;

extern "C" S *fn_8003D1D4(void *, u32, s32, u32);
extern "C" void fn_8003CE84(void *, void *);
extern "C" void fn_8003CFD0(void *, void *);
extern "C" void fn_8001295C(void *, void *, s32);
extern "C" void fn_80089A30(void);
extern "C" void fn_80089A24(void);

extern "C" void fn_8008A020(u32 arg) {
    E *e;
    Q *q;
    S *p;
    f32 tmp[9];
    f32 r;
    f32 v;
    f32 d;
    f32 z;

    if (lbl_80385EC0 != 0) {
        fn_8003CE84(lbl_802B2900, lbl_80385EC0);
        fn_8003CFD0(lbl_802B2900, lbl_80385EC0);
        lbl_80385EC0 = 0;
    }
    p = fn_8003D1D4(lbl_802B2900, arg, -1, 0x400);
    if (p != 0) {
        p->f0e = 0x198;
        p->f1c = lbl_8020B378;
        q = lbl_80385DD0;
        if (q != 0) {
            e = (E *)q->f1c;
            p->f5e = e->f12;
            fn_8001295C(tmp, &e->f12 + 1, 0);
            v = tmp[6];
            d = lbl_80388460;
            p->f38 = v;
            z = lbl_80388448;
            p->f3c = tmp[7];
            p->f40 = tmp[8];
            p->f48 = e->f1c / d;
            p->f4c = e->f20 / d;
            p->f44 = e->f24;
            p->f50 = lbl_80385DD0->f38;
            p->f54 = e->f28 / d;
            p->f58 = e->f2c / d;
            if (p->f48 > z) {
                r = __fres(p->f48);
                p->f54 = p->f54 * r;
                p->f58 = p->f58 * r;
            } else {
                p->f54 = z;
                p->f58 = z;
            }
        } else {
            z = lbl_80388448;
            p->f5e = 0;
            p->f38 = z;
            p->f3c = z;
            p->f40 = z;
            p->f48 = z;
            p->f4c = z;
            p->f44 = z;
            p->f50 = z;
            p->f54 = z;
            p->f58 = z;
        }
        p->f5c = 0;
        p->f20 = (void *)fn_80089A30;
        p->f28 = (void *)fn_80089A24;
        p->f180 = 1;
        p->f194 = lbl_80388448;
        lbl_80385EC0 = p;
    }
}
