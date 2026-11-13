#include "types.h"

typedef struct {
    u8 pad00[0x06];
    u16 f06;
    u8 pad08[0x20 - 0x08];
    void *f20;
    u8 pad24[0x2C - 0x24];
    void *f2C;
    u8 pad30[0x40 - 0x30];
    f32 f40;
    f32 f44;
    f32 f48;
    u8 pad4c[0x50 - 0x4C];
    f32 f50;
    f32 f54;
    f32 f58;
    f32 f5C;
    f32 f60;
    f32 f64;
    u32 f68;
    u32 f6C;
    f32 f70;
    f32 f74;
    f32 f78;
    f32 f7C;
    u32 f80;
    u32 f84;
    u8 pad88[0x94 - 0x88];
    s32 f94;
} Sub;

typedef struct {
    u8 pad00[0x34];
    s32 f34;
    u8 pad38[0x90 - 0x38];
    f32 f90;
    u8 pad94[0x98 - 0x94];
    f32 f98;
    f32 f9C;
} S;

extern "C" u8 lbl_802B2900[];
extern "C" s32 lbl_80227BE8[];

extern "C" f32 lbl_80387A40;
extern "C" f32 lbl_80387A4C;
extern "C" f32 lbl_80387A50;
extern "C" f32 lbl_80387A68;
extern "C" f32 lbl_80387A6C;
extern "C" f32 lbl_80387A70;
extern "C" f32 lbl_80387A74;
extern "C" f32 lbl_80387A78;
extern "C" f32 lbl_80387A7C;

extern "C" __declspec(section ".sdata") f32 lbl_80385B00;
extern "C" __declspec(section ".sdata") f32 lbl_80385B08;

extern "C" Sub *fn_8003D1D4(void *, void *, s32, u32);
extern "C" void fn_80057A88(void);
extern "C" void fn_80057CBC(void);

extern "C" void fn_80057844(S *arg0) {
    Sub *p;
    s32 i;

    switch (arg0->f34) {
    case 0: {
        f32 c1 = lbl_80387A50;

        arg0->f90 = lbl_80387A40;
        arg0->f9C = c1;
        arg0->f98 = c1;
        for (i = 0; i < 13; i++) {
            p = fn_8003D1D4(lbl_802B2900, arg0, -1, 0x400);
            if (p != 0) {
                f32 c0 = lbl_80387A40;
                f32 c1 = lbl_80387A50;
                f32 c3 = lbl_80387A6C;
                f32 c4 = lbl_80387A4C;
                f32 c5 = lbl_80387A70;
                f32 c6 = lbl_80387A68;
                s32 v = lbl_80227BE8[i * 3];

                p->f20 = (void *)fn_80057A88;
                p->f2C = (void *)fn_80057CBC;
                p->f06 |= 1;
                p->f84 = 0x1000090C;
                p->f40 = c3 * (f32)i + c4;
                p->f44 = c5;
                p->f48 = c1;
                p->f50 = c6 * (f32)v;
                p->f54 = c0;
                p->f58 = c6;
                p->f5C = c6;
                p->f60 = c1;
                p->f64 = c1;
                p->f68 = 0;
                p->f6C = 0;
                p->f70 = c1;
                p->f74 = c1;
                p->f78 = c1;
                p->f7C = c1;
                p->f80 = 0x1000004;
                p->f94 = i;
            }
        }
        arg0->f34++;
        break;
    }
    case 1: {
        arg0->f90 = arg0->f90 + lbl_80385B08;
        if (arg0->f90 > lbl_80387A74) {
            arg0->f98 = arg0->f98 - lbl_80387A78 * lbl_80385B00;
            arg0->f98 = (lbl_80387A40 > arg0->f98) ? lbl_80387A40 : arg0->f98;
        }
        if (arg0->f90 > lbl_80387A7C) {
            arg0->f9C = arg0->f9C - lbl_80387A78 * lbl_80385B00;
            arg0->f9C = (lbl_80387A40 > arg0->f9C) ? lbl_80387A40 : arg0->f9C;
        }
        if (arg0->f9C <= lbl_80387A40) {
            arg0->f34--;
        }
        break;
    }
    }
}
