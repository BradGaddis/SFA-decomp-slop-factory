#pragma ppc_unroll_factor_limit 1
#include "types.h"

typedef struct { f32 x, y, z; } Vec3;
typedef struct { f32 m[12]; } Mtx;
typedef struct { Vec3 v; f32 r; } Sample;
typedef struct { s16 f00, f02, f04, f06; } Entry;

extern f32* lbl_80385190;
extern u8* lbl_80385DD0;
extern u32 lbl_80385DCC;
extern u32 lbl_80385DE4;
extern s16 lbl_80385E2C;
extern const f32 lbl_80387DE8;
extern const f32 lbl_80387DEC;
extern const f32 lbl_80387DF0;
extern const f64 lbl_80387E20;
extern const f32 lbl_80387E7C;
extern f32 lbl_80387E80;
extern const f32 lbl_80387EDC;
extern const f32 lbl_80387EE0;
extern const f32 lbl_80387EE4;
extern f32 lbl_80387EE8;
extern f64 __fabs(f64);

extern void fn_80073D24(u32 a, u32 b);
extern void fn_80014854(void* dst, void* src);
extern u32 fn_80160E14(u32 a, s32 b, void* c);
extern void fn_80013454(void* d, void* s, void* m);
extern void fn_80013160(void* o, void* v, void* m);
extern void fn_8016106C(u32 a, u32 b);
extern void fn_80016D70(u32 a, void* b, f32 c);
extern void fn_80177604(void);
extern void fn_801775E4(void);
extern void fn_80160D18(u32 a, f32 b, f32 c);
extern void fn_8007017C(u32 a, u32 b, u32 c, f32 d);
extern f32 fn_8015F068(u32 a);
extern void fn_80162250(u32 a, u32 b, f32 c, f32 d);

void fn_8006ABE0(s32 arg0, s32 arg1) {
    Mtx m;
    Vec3 v;
    Sample w;
    Vec3 d;
    Entry* e;
    u8* p;
    s32 i;
    s32 r0;
    f32 rr;
    f64 fz;
    f64 f4;
    f64 f3;
    f32 t;

    switch (arg0) {
    case 1:
        switch (arg1) {
        case 2:
            if (lbl_80385DD0 != 0 && (*(s16*)(*(u32*)lbl_80385DD0 + arg1 * 8 + 6) & lbl_80385E2C) == 0) {
                fn_80073D24(lbl_80385DCC, 0);
            }
            return;
        case 5:
            if (lbl_80385190[6] > lbl_80387EDC && lbl_80385190[2] < lbl_80387EE0 && lbl_80385DD0 != 0) {
                e = (Entry*)(*(u32*)lbl_80385DD0 + arg1 * 8);
                fn_80014854(&m, *(void**)lbl_80385DD0);
                if ((e->f06 & lbl_80385E2C) == 0) {
                    if (e->f04 != 1) {
                        m.m[9] = lbl_80385190[0];
                        m.m[10] = lbl_80387DEC;
                        m.m[11] = lbl_80385190[2];
                    } else {
                        m.m[9] = lbl_80385190[0];
                        m.m[10] = lbl_80385190[1];
                        m.m[11] = lbl_80385190[2];
                    }
                    for (i = e->f00; i <= e->f02; i++) {
                        if (fn_80160E14((u32)i, -1, &w) != 0) {
                            fn_80013454(&v, &w, &m);
                            p = (u8*)lbl_80385190 + 0x2C;
                            d.x = v.x - *(f32*)(p + 0x24);
                            d.y = v.y - *(f32*)(p + 0x28);
                            d.z = v.z - *(f32*)(p + 0x2C);
                            rr = w.r;
                            fn_80013160(&d, &d, p);
                            if (d.z > rr) {
                                r0 = 0;
                            } else {
                                fz = __fabs(d.z);
                                f4 = *(f32*)((u8*)lbl_80385190 + 0x94);
                                f3 = *(f32*)((u8*)lbl_80385190 + 0x98);
                                if (f3 * __fabs(d.x) > rr + fz * f4) {
                                    r0 = 0;
                                } else if (f3 * __fabs(d.y) > (f64)*(f32*)((u8*)lbl_80385190 + 0x20) * (f4 * fz) + rr) {
                                    r0 = 0;
                                } else {
                                    r0 = 1;
                                }
                            }
                            if (r0 != 0) {
                                fn_8016106C((u32)i, 3);
                                fn_80016D70((u32)i, &m, lbl_80387DE8);
                            }
                        }
                        if ((e->f06 & 0x10) == 0) {
                            fn_80177604();
                            fn_801775E4();
                        }
                    }
                    return;
                }
            }
            break;
        }
        break;
    case 2:
        switch (arg1) {
        case 1:
        case 42:
            fn_80160D18(1, (f32)((lbl_80385DE4 >> 11) & 7) * lbl_80387E7C,
                        (f32)((s32)((lbl_80385DE4 >> 11) & 0x1F) >> 3) * lbl_80387E80);
            fn_8007017C(lbl_80385DCC, (u32)arg1, 0, lbl_80387DE8);
            return;
        case 5:
            t = lbl_80387EE4 * fn_8015F068((u32)(s32)(lbl_80387EE8 * (f32)lbl_80385DE4)) + lbl_80387DF0;
            fn_80162250(0x18CE, 0x18CF, t, lbl_80387DE8 - t);
            break;
        }
        break;
    }
}
