#include "types.h"

typedef struct { f32 x, y, z; } Vec3;
typedef struct { f32 m[12]; } Mtx;
typedef struct { Vec3 v; f32 r; } Sample;
typedef struct { s16 f00, f02, f04, f06; } Entry;
typedef struct { s16 f00, f02, f04; } Shorts;

typedef struct {
    u8 pad0[0x24C];
    f32 y[8];
    f32 z[8];
    s16 p[8];
} Tbl;
__declspec(section ".data") extern Tbl lbl_8022A2D0;
__declspec(section ".data") extern f32 lbl_802BD0B0[];
__declspec(section ".data") extern s16 lbl_802BD0D8[];
extern f32* lbl_80385190;
extern u8* lbl_80385DD0;
extern u32 lbl_80385DCC;
extern s32 lbl_80385DE4;
extern s16 lbl_80385E2C;
extern const f32 lbl_80387DE8;
extern const f32 lbl_80387DEC;
extern f64 __fabs(f64);

extern void fn_80013160(void* o, void* v, void* m);
extern void fn_80013454(void* d, void* s, void* m);
extern void fn_800139B8(void* a, void* b, s32 c, void* d);
extern void fn_8001475C(void* d, void* s, void* m);
extern void fn_80014E84(void* a, void* b, s32 c, void* d);
extern void fn_80016D70(u32 a, void* b, f32 c);
extern u32 fn_80160E14(u32 a, s32 b, void* c);
extern void fn_8016106C(u32 a, u32 b);
extern void fn_801775E4(void);
extern void fn_80177604(void);
extern void fn_8007017C(u32 a, u32 b, void* c, f32 d);

#define tblY (lbl_8022A2D0.y)
#define tblZ (lbl_8022A2D0.z)
#define tblP (lbl_8022A2D0.p)

void fn_8006B1EC(s32 arg0, s32 arg1) {
    f32 out[16] __attribute__((aligned(16)));
    Mtx mtxi;
    Mtx m;
    Vec3 t;
    Vec3 v;
    Sample w;
    Vec3 d;
    Shorts h;
#define H (h)
#define D (d)
#define W (w)
#define V (t)
#define VIN (v)
#define M (m)
#define MTXI (mtxi)
#define OUT (out)

#define EMIT(DI, BI, TI, IV)                                     \
    H.f04 = (s16)(lbl_802BD0D8[DI] + pp[TI] * (IV));             \
    V.z = pz[TI] * (f32)(IV) + (lbl_802BD0B0[BI] + py[TI]);      \
    fn_80014E84(&OUT, &H, 0, &V);                                \
    fn_8007017C(lbl_80385DCC, arg1, &OUT, lbl_80387DE8)
#define EMITM(DI, BI, TI, IV)                                    \
    H.f04 = (s16)(lbl_802BD0D8[DI] + tblP[TI] * (IV));           \
    V.z = tblZ[TI] * (f32)(IV) + (lbl_802BD0B0[BI] + tblY[TI]);  \
    fn_80014E84(&OUT, &H, 0, &V);                                \
    fn_8007017C(lbl_80385DCC, arg1, &OUT, lbl_80387DE8)

    Entry *e;
    u8 *p;
    f32 *py, *pz;
    s16 *pp;
    s32 i, j;
    s32 r0;
    f32 rr;
    f64 fz, f4, f3;

    py = lbl_8022A2D0.y;
    pz = lbl_8022A2D0.z;
    pp = lbl_8022A2D0.p;

    switch (arg0) {
    case 3:
        break;
    case 1:
        if (arg1 != 2) {
            return;
        }
        H.f04 = 0;
        V.x = lbl_80387DEC;
        V.y = lbl_80387DEC;
        V.z = lbl_80387DEC;
        H.f00 = 0;
        H.f02 = 0;
        H.f04 = (s16)(-lbl_80385DE4 >> 3);
        fn_800139B8(&MTXI, &H, 0, &V);
        if (lbl_80385DD0 != NULL) {
            e = (Entry*)(*(u32*)lbl_80385DD0 + arg1 * 8);
            fn_8001475C(&M, &MTXI, *(void**)lbl_80385DD0);
            if ((e->f06 & lbl_80385E2C) == 0) {
                if (e->f04 != 1) {
                    M.m[9] = lbl_80385190[0];
                    M.m[10] = lbl_80387DEC;
                    M.m[11] = lbl_80385190[2];
                } else {
                    M.m[9] = lbl_80385190[0];
                    M.m[10] = lbl_80385190[1];
                    M.m[11] = lbl_80385190[2];
                }
                for (i = e->f00; i <= e->f02; i++) {
                    if (fn_80160E14((u32)i, -1, &W) != 0) {
                        fn_80013454(&VIN, &W, &M);
                        p = (u8*)lbl_80385190 + 0x2C;
                        D.x = VIN.x - *(f32*)(p + 0x24);
                        D.y = VIN.y - *(f32*)(p + 0x28);
                        D.z = VIN.z - *(f32*)(p + 0x2C);
                        rr = W.r;
                        fn_80013160(&D, &D, p);
                        if (D.z > rr) {
                            r0 = 0;
                        } else {
                            fz = __fabs(D.z);
                            f4 = *(f32*)((u8*)lbl_80385190 + 0x94);
                            f3 = *(f32*)((u8*)lbl_80385190 + 0x98);
                            if (f3 * __fabs(D.x) > rr + fz * f4 ||
                                f3 * __fabs(D.y) > (f64)*(f32*)((u8*)lbl_80385190 + 0x20) * (f4 * fz) + rr) {
                                r0 = 0;
                            } else {
                                r0 = 1;
                            }
                        }
                        if (r0 != 0) {
                            fn_8016106C((u32)i, 3);
                            fn_80016D70((u32)i, &M, lbl_80387DE8);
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
        V.x = lbl_80387DEC;
        V.y = lbl_80387DEC;
        V.z = lbl_80387DEC;
        i = 0;
        H.f00 = i;
        H.f02 = i;
        H.f04 = i;
        switch (arg1) {
        case 11:
            for (i = -1; i < 3; i++) {
                EMITM(0, 0, 0, i);
            }
            break;
        case 12:
            EMITM(0, 0, 1, i);
            break;
        case 13:
            EMITM(0, 0, 2, i);
            break;
        case 3:
        case 4:
        case 5:
        case 6:
            V.x = lbl_80387DEC;
            V.y = lbl_80387DEC;
            V.z = lbl_80387DEC;
            H.f00 = 0;
            H.f02 = 0;
            H.f04 = 0;
            for (i = 0; i < 8; i++) {
                if ((i & 3) == (arg1 - 3)) {
                    EMIT(1, 1, 4, i);
                }
            }
            break;
        case 7:
        case 8:
        case 9:
        case 10:
            V.x = lbl_80387DEC;
            V.y = lbl_80387DEC;
            V.z = lbl_80387DEC;
            H.f00 = 0;
            H.f02 = 0;
            H.f04 = 0;
            for (i = 0; i < 8; i++) {
                if ((i & 3) == (arg1 - 7)) {
                    EMIT(1, 1, 4, i);
                }
            }
            break;
        case 1:
        case 2:
            V.x = lbl_80387DEC;
            V.y = lbl_80387DEC;
            V.z = lbl_80387DEC;
            H.f00 = 0;
            H.f02 = 0;
            H.f04 = 0;
            for (j = 0; j < 2; j++) {
                EMIT(2, 2, 5, j);
            }
            break;
        case 0:
            V.x = lbl_80387DEC;
            V.y = lbl_80387DEC;
            V.z = lbl_80387DEC;
            H.f00 = 0;
            H.f02 = 0;
            H.f04 = 0;
            for (j = 0; j < 2; j++) {
                EMIT(3, 3, 6, j);
            }
            break;
        case 14:
            for (i = 0; i < 3; i++) {
                for (j = 0; j < 16; j++) {
                    if (j < 8 && (j & 2)) {
                        EMIT(4, 4, 7, i * 16 + j);
                    }
                }
            }
            break;
        }
        break;
    }
}
