#include "types.h"

typedef struct { f32 x; f32 y; f32 z; } Vec3;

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

extern GObj *lbl_80385190;
extern u32 lbl_80385DCC;
extern u8 **lbl_80385DD0;
extern f32 lbl_80385DF4;
typedef struct { f32 a; f32 b; } DFC;
extern DFC lbl_80385DFC;
extern f32 lbl_80385E04;
typedef struct { s8 b0; s8 b1; s8 b2; s8 b3; } E0C;
extern E0C lbl_80385E0C;
extern s16 lbl_80385E2C;
extern const f32 lbl_80387DE8;
extern const f32 lbl_80387DEC;
extern const f32 lbl_80387EE4;
extern const f32 lbl_80387F10;
extern const f32 lbl_80387F14;

f64 __fabs(f64);
extern void fn_80014854(void *, void *);
extern u32 fn_80160E14(s32, s32, void *);
extern void fn_80013454(void *, void *, void *);
extern void fn_80013160(Vec3 *, Vec3 *, void *);
extern void fn_8016106C(s32, s32);
extern void fn_80016D70(s32, void *, f32);
extern void fn_80177604(void);
extern void fn_801775E4(void);
extern void fn_8007017C(u32, u32, u32, f32);
extern void fn_8008AD38(f32);
extern void fn_8008ABB4(void);

void fn_8006C8C4(s32 a, s32 b) {
    Mtx w;
    Vec3 out;
    Sphere sph;
    Vec3 v;
    u8 *tbl;
    s16 *e;
    s32 i;
    s32 ok;
    f32 dist;
    f32 rad;
    f32 *m;

    switch (a) {
    case 1:
        switch (b) {
        case 0:
        case 1:
        case 2:
        case 3:
        if (!(lbl_80385DF4 < lbl_80387F10)) {
            return;
        }
        dist = lbl_80387DE8 - lbl_80385DF4;
        if (lbl_80385DD0 == 0) {
            return;
        }
        tbl = (u8 *) *lbl_80385DD0;
        e = (s16 *) (tbl + b * 8);
        fn_80014854(&w, tbl);
        if (e[3] & lbl_80385E2C) {
            return;
        }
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
                } else if (lbl_80385190->f98 * __fabs(v.x) > lbl_80385190->f94 * __fabs(v.z) + rad
                    || lbl_80385190->f98 * __fabs(v.y) > lbl_80385190->f94 * __fabs(v.z) * lbl_80385190->f20 + rad) {
                    ok = 0;
                } else {
                    ok = 1;
                }
                if (ok) {
                    fn_8016106C(i, 3);
                    fn_80016D70(i, &w, dist);
                }
            }
            if (!(e[3] & 0x10)) {
                fn_80177604();
                fn_801775E4();
            }
        }
        }
        break;
    case 2:
        switch (b) {
        case 5:
        case 6:
        case 7:
            if (lbl_80385E0C.b0 == 0) {
                fn_8007017C(lbl_80385DCC, b, 0, lbl_80387DE8);
            }
            break;
        case 19:
        case 20:
            if (lbl_80385E0C.b1 == 0) {
                fn_8007017C(lbl_80385DCC, b, 0, lbl_80387DE8);
            }
            break;
        case 9:
        case 17:
            if (lbl_80385E0C.b2 == 0) {
                fn_8007017C(lbl_80385DCC, b, 0, lbl_80387DE8);
            }
            break;
        case 10:
            if (lbl_80385E0C.b0 != 0) {
                fn_8007017C(lbl_80385DCC, b, 0, lbl_80387DE8);
            }
            break;
        case 11:
            if (lbl_80385E0C.b0 != 0 && lbl_80385E0C.b3 == 0) {
                fn_8007017C(lbl_80385DCC, b, 0, lbl_80387DE8);
            }
            break;
        case 8:
            fn_8007017C(lbl_80385DCC, b, 0, lbl_80385E04);
            break;
        case 0:
            if (lbl_80385DF4 > lbl_80387EE4) {
                fn_8007017C(lbl_80385DCC, b, 0, lbl_80385DF4);
            }
            break;
        case 21:
            fn_8008AD38(lbl_80387F14);
            fn_8007017C(lbl_80385DCC, b, 0, lbl_80385DFC.a);
            fn_8008ABB4();
            break;
        case 22:
            fn_8008AD38(lbl_80387F14);
            fn_8007017C(lbl_80385DCC, b, 0, lbl_80385DFC.b);
            fn_8008ABB4();
            break;
        }
        break;
    }
}
