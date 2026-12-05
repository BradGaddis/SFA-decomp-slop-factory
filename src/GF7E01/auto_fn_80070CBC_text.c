#include "types.h"

typedef struct { f32 x; f32 y; f32 z; } Vec3;

typedef struct {
    s16 f0;
    s16 f1;
    s16 f2;
    s16 f3;
} E8;

typedef struct {
    s16 f0;
    s16 f1;
    s16 f2;
    s16 f3;
    s16 f4;
    s16 f5;
    s16 f6;
    s16 f7;
    s16 f8;
    s16 f9;
    s16 fA;
    s16 fB;
} E18;

typedef struct {
    s16 f0;
    s16 f1;
    s16 f2;
    s16 f3;
    s16 f4;
    s16 f5;
    s16 f6;
    s16 f7;
    s16 f8;
    s16 f9;
    s16 fA;
    s16 fB;
    s16 fC;
    s16 fD;
    s16 fE;
    s16 fF;
    s16 f10;
    s16 f11;
    s16 f12;
    s16 f13;
    s16 f14;
    s16 f15;
    s16 f16;
    s16 f17;
} E30;

typedef struct {
    Vec3 v0;
    u8 pad00C[0x20 - 0x0C];
    f32 f20;
    u8 pad024[0x2C - 0x24];
    f32 m[16];
    u8 pad06C[0x94 - 0x6C];
    f32 f94;
    f32 f98;
} GObj;

typedef struct { f32 x; f32 y; f32 z; f32 r; } Sphere;
typedef struct { f32 m[12]; } Mtx;

typedef struct {
    u8 *base;
    u8 *p4;
    u8 *p8;
    u8 pad00C[0x1C - 0x0C];
    u8 *p1C;
} DD0;

extern DD0 *lbl_80385DD0;
extern GObj *lbl_80385190;
extern u32 lbl_80385DCC;
extern s16 lbl_80385E2C;
extern u8 lbl_802A2B60[];
extern void (*lbl_8022A3D0[])(s32, s32);
extern const f32 lbl_80387DE8;
extern const f32 lbl_80387DEC;

extern f64 __fabs(f64);
extern void fn_8008AD70(f32);
extern void fn_80014854(void *);
extern u32 fn_80160E14(s32, s32, void *);
extern void fn_80013454(void *, void *, void *);
extern void fn_80013160(Vec3 *, Vec3 *, void *);
extern void fn_8016106C(s32, s32);
extern void fn_80016D70(s32, void *, f32);
extern void fn_80177604(void);
extern void fn_801775E4(void);
extern void fn_8007017C(u32, u32, u32, f32);
extern void fn_8006F414(u32, u32, u32, f32);
extern void fn_8008ABB4(void);

void fn_80070CBC(s32 a, s32 b) {
    Mtx w;
    Vec3 out;
    Sphere sph;
    Vec3 v;
    u8 *tbl;
    s16 *e;
    E18 *q;
    E30 *r;
    s32 i;
    s32 ok;
    s32 lo;
    s32 hi;
    u32 mask;
    f32 rad;
    f32 *m;

    if (lbl_80385DD0 == 0) {
        return;
    }
    lbl_80385E2C &= ~0x340;
    mask = 0;
    if (lbl_802A2B60[0x13E] == 8) {
        hi = 2;
        lo = 4;
    } else {
        hi = 1;
        lo = 3;
    }
    mask |= 0x200;
    if (lbl_802A2B60[0x153] <= hi) {
        mask |= 0x100;
    }
    if (lbl_802A2B60[0x153] >= lo) {
        mask |= 0x40;
    }
    lbl_80385E2C |= mask;

    switch (a) {
    case 1:
        tbl = lbl_80385DD0->base;
        fn_8008AD70(*(f32 *) (lbl_80385DD0->p1C + 0xC));
        e = (s16 *) (tbl + b * 8);
        if (!(e[3] & 0x80)) {
            if (lbl_80385DD0 != 0) {
                tbl = lbl_80385DD0->base;
                e = (s16 *) (tbl + b * 8);
                fn_80014854(&w);
                if (!(e[3] & lbl_80385E2C)) {
                    if (e[2] != 1) {
                        w.m[9] = lbl_80385190->v0.x;
                        w.m[10] = lbl_80387DEC;
                        w.m[11] = lbl_80385190->v0.z;
                    } else {
                        w.m[9] = lbl_80385190->v0.x;
                        w.m[10] = lbl_80385190->v0.y;
                        w.m[11] = lbl_80385190->v0.z;
                    }
                    for (i = e[0]; i <= e[1]; i++) {
                        if (fn_80160E14(i, -1, &sph)) {
                            fn_80013454(&out, &sph, &w);
                            m = lbl_80385190->m;
                            v.x = out.x - m[9];
                            v.y = out.y - m[10];
                            v.z = out.z - m[11];
                            rad = sph.r;
                            fn_80013160(&v, &v, m);
                            if (v.z > rad) {
                                ok = 0;
                            } else if (lbl_80385190->f94 * __fabs(v.z) + rad < lbl_80385190->f98 * __fabs(v.x)
                                || lbl_80385190->f98 * __fabs(v.y) > lbl_80385190->f94 * __fabs(v.z) * lbl_80385190->f20 + rad) {
                                ok = 0;
                            } else {
                                ok = 1;
                            }
                            if (ok) {
                                fn_8016106C(i, 3);
                                fn_80016D70(i, &w, lbl_80387DE8);
                            }
                        }
                        if (!(e[3] & 0x10)) {
                            fn_80177604();
                            fn_801775E4();
                        }
                    }
                }
            }
        } else {
            if (lbl_8022A3D0[lbl_80385DCC]) {
                lbl_8022A3D0[lbl_80385DCC](1, b);
            }
        }
        fn_8008ABB4();
        break;
    case 2:
        q = (E18 *) lbl_80385DD0->p4;
        if (!(q[b].f3 & 0x80)) {
            fn_8007017C(lbl_80385DCC, b, 0, lbl_80387DE8);
            break;
        }
        if (lbl_8022A3D0[lbl_80385DCC]) {
            lbl_8022A3D0[lbl_80385DCC](2, b);
        }
        break;
    case 3:
        r = (E30 *) lbl_80385DD0->p8;
        if (!(r[b].f4 & 0x80)) {
            fn_8006F414(lbl_80385DCC, b, 0, lbl_80387DE8);
            break;
        }
        if (lbl_8022A3D0[lbl_80385DCC]) {
            lbl_8022A3D0[lbl_80385DCC](3, b);
        }
        break;
    }
}
