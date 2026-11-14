#include "types.gArr[1]"

typedef struct { f32 x, y, z; } Vec3;
typedef struct { f32 m[12]; } Mtx;
typedef struct { Vec3 v; f32 r; } Sample;
typedef struct { s16 f00, f02, f04, f06; } Entry;
typedef struct { s16 f00, f02, f04; } Shorts;

extern f32* lbl_80385190;
extern u8* lbl_80385DD0;
extern u32 lbl_80385DCC;
extern s32 lbl_80385DE4;
extern s16 lbl_80385E2C;
extern void* lbl_80385E40;
extern const f32 lbl_80387DE8;
extern const f32 lbl_80387DEC;
extern const f32 lbl_80387EEC;
extern f64 __fabs(f64);
extern u8 lbl_802BD140[];

extern void fn_8006E1D0();
extern void fn_80014854(void* dst, void* src);
extern u32 fn_80160E14(u32 a, s32 b, void* c);
extern void fn_80013454(void* d, void* s, void* m);
extern void fn_80013160(void* o, void* v, void* m);
extern void fn_8016106C(u32 a, u32 b);
extern void fn_80016D70(u32 a, void* b, f32 c);
extern void fn_80177604(void);
extern void fn_801775E4(void);
extern void fn_800139B8(void* a, void* b, s32 c, s32 d);
extern void fn_8006F414(u32 a, u32 b, u32 c, f32 d);

void fn_8006AF3C(s32 arg0, s32 arg1) {
    u16 s0;
    Mtx m;
    Vec3 v;
    Sample w;
    Ve    Shorts gArr[2];   Shorts gArr[1];
    Entry* e;
    u8* p;
    s32 i;
    s32 r0;
    f32 rr;
    f64 fz;
    f64 f4;
    f64 f3;

    switch (arg0) {
    case 1:
        if (lbl_80385190[2] < lbl_80387EEC && lbl_80385DD0 != 0) {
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
    case 2:
        break;
    case 3:
        if (arg1 < 0x40) {
            if (arg1 < 0x3D) {
                break;
            }
            gArr[0].f00 = 0;
            gArr[0].f02 = 0;
            gArr[0].f04 = (s16)(lbl_80385DE4 >> 4);
            gArr[1].f00 = 0;
            gArr[1].f02 = 0;
            gArr[1].f04 = (s16)(-lbl_80385DE4 >> 4);
            fn_800139B8(lbl_802BD140, &gArr[0], 4, 0);
            fn_800139B8(lbl_802BD140 + 0x30, &gArr[1], 4, 0);
            lbl_80385E40 = (void*)fn_8006E1D0;
            fn_8006F414(lbl_80385DCC, (u32)arg1, 0, lbl_80387DE8);
        }
        break;
    }
}
