#include "types.h"

typedef struct {
    u32 f00;
    u8 f04;
    u8 pad05;
    u16 f06;
    u8 pad08[0x0E - 0x08];
    u16 f0e;
    u8 pad10[0x1C - 0x10];
    void *f1c;
    void *f20;
    void *f24;
    void *f28;
    void *f2c;
    u8 pad30[0x38 - 0x30];
    u32 f38;
    u32 f3C;
    u32 f40;
    u32 f44;
    u32 f48;
    u32 f4C;
    f32 f50;
    f32 f54;
    f32 f58;
    f32 f5C;
    u8 f60[0xC0 - 0x60];
    void *fC0;
    u32 fC4;
    u32 fC8;
    f32 fCC;
    f32 fD0;
    f32 fD4;
    f32 fD8;
    f32 fDC;
    f32 fE0;
    f32 fE4;
    s16 fE8;
    s16 fEA;
    s16 fEC;
    s16 fEE;
    f32 fF0;
    f32 fF4;
    f32 fF8;
    s16 fFC;
    s16 fFE;
    u8 f100;
    u8 f101;
    u8 pad102[0x104 - 0x102];
    f32 f104;
    f32 f108;
    f32 f10C;
    f32 f110;
    f32 f114;
    f32 f118;
    s16 f11C;
    s16 f11E;
    s16 f120;
    s16 f122;
    s16 f124;
    s16 f126;
    s16 f128;
    u8 f12A;
} P;

typedef struct {
    u8 pad00[0x38];
    P *f38;
    P *f3C;
    u16 f40;
    u16 f42;
} G;

typedef struct {
    f32 f00;
    f32 f04;
    f32 f08;
} Vec3;

extern "C" u8 lbl_802B2900[];
extern "C" u8 lbl_8022CBA0[];

extern "C" __declspec(section ".sdata") G *lbl_80385EEC;
extern "C" __declspec(section ".sdata") s16 lbl_803853D8[];

extern "C" f32 lbl_80388508;
extern "C" f32 lbl_8038850C;

extern "C" P *fn_8003D1D4(void *, void *, s32, u32);
extern "C" void fn_800139B8(void *, void *, s32, void *);
extern "C" f32 fn_8015EFD0(s32);
extern "C" void fn_80014854(void *);
extern "C" void fn_8008B0E8(void);
extern "C" void fn_8008B0EC(void);
extern "C" void fn_8008B0F8(void);
extern "C" void fn_8008B494(void);

extern "C" P *fn_8008D558(void *arg0, s32 arg1, f32 *arg2, s16 *arg3, u32 *arg4,
                          f32 *arg5, s32 arg6, s32 arg7, f32 arg8, f32 arg9) {
    P *p;
    G *g;
    u8 *base;
    f32 z;
    s16 *sp;
    f32 *fp;
    f32 c;

    base = lbl_8022CBA0;
        sp = lbl_803853D8;
    g = lbl_80385EEC;
    if (g == 0) {
        return 0;
    }
    /* add `extern f32 fn_8003D1D4(s32);` at file scope if retail shows a bare `bl` with no conversion */
    p = fn_8003D1D4(lbl_802B2900, g, -1, 0x400);
    if (p != 0) {
        p->f0e = 0x13C;
        p->f1c = ((void **)base)[arg1 & 0xF];
        p->f04 = 0xA;
        fn_800139B8((u8 *)p + 0x60, lbl_803853D8, 0, 0);
        p->fEA = arg1;
        p->fCC = arg8;
        p->fD0 = arg9;
        p->fE4 = -fn_8015EFD0(arg6);
        p->f5C = lbl_80388508;
        p->f128 = arg6;
        p->f100 = 1;
        p->fFE = 0x7FF;
        p->fE8 = arg7;
        if (arg3 != 0) {
            sp = arg3;
        }
        fp = (f32 *)(base + 0x48);
        if (arg2 != 0) {
            fp = arg2;
        }
        fn_800139B8(p->f60, sp, 0, fp);
        p->f104 = fp[0];
        p->f108 = fp[1];
        p->f10C = fp[2];
        p->f11C = sp[0];
        p->f11E = sp[1];
        p->f120 = sp[2];
        if (arg4 != 0) {
            p->f38 = arg4[0];
            p->f3C = arg4[1];
            p->f40 = arg4[2];
            p->f44 = arg4[3];
            p->f48 = arg4[4];
            p->f4C = arg4[5];
        } else {
            u32 *q = (u32 *)(base + 0x54);
            p->f38 = q[0];
            p->f3C = q[1];
            p->f40 = q[2];
            p->f44 = q[3];
            p->f48 = q[4];
            p->f4C = q[5];
        }
        if (arg5 != 0) {
            p->f50 = arg5[0];
            p->f54 = arg5[1];
            p->f58 = arg5[2];
        } else {
            f32 *q = (f32 *)(base + 0x6C);
            p->f50 = q[0];
            p->f54 = q[1];
            p->f58 = q[2];
        }
        fn_80014854((u8 *)p + 0x90);
        c = lbl_8038850C;
        p->f110 = c;
        p->f114 = c;
        p->f118 = c;
        p->f122 = 0;
        p->f124 = 0;
        p->f126 = 0;
        p->fF0 = c;
        p->fF4 = c;
        p->fF8 = c;
        p->fFC = 0;
        p->fC0 = arg0;
        p->fC4 = 0;
        p->fC8 = 0;
        p->fD4 = c;
        z = lbl_80388508;
        p->fD8 = z;
        p->fDC = c;
        p->fE0 = z;
        p->fEC = 0;
        p->fEE = 0;
        p->f20 = (void *)fn_8008B494;
        p->f24 = (void *)fn_8008B0F8;
        p->f06 |= 1;
        p->f2c = (void *)fn_8008B0EC;
        p->f28 = (void *)fn_8008B0E8;
        p->f101 = 0;
        p->f12A = 0;
        if ((s8)p->f100 != 0) {
            if (p->fCC <= c) {
                switch (p->fEA) {
                case 0:
                case 1:
                case 3:
                case 4:
                    lbl_80385EEC->f38 = p;
                    lbl_80385EEC->f40 = (u16)p->f00;
                    break;
                case 6:
                case 7:
                    lbl_80385EEC->f3C = p;
                    lbl_80385EEC->f42 = (u16)p->f00;
                    break;
                }
            }
        }
    }
    return p;
}
