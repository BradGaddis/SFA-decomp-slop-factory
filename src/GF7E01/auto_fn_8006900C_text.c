#include "types.h"

typedef struct {
    f32 x, y, z;
} Vec3;

typedef struct {
    u8 pad0[0x30];
    f32 x, y, z;
} L;

__declspec(section ".data") extern u8 lbl_8022A2D0[];
extern u8 **lbl_80385DD0;
extern f32 *lbl_80385190;
extern const f32 lbl_80387DE8;
extern const f32 lbl_80387E14;
extern const f32 lbl_80387E5C;
extern const f32 lbl_80387E60;
extern const f32 lbl_80387E64;
extern const f32 lbl_80387E68;
extern const f32 lbl_80387E6C;

extern void fn_80014E84(void *, void *, s32, void *);
extern void fn_80015A30(L *, s32);
extern void fn_8015D214(L *);
extern void fn_8016106C(s32, s32);
extern void fn_801621B0(s32, f32);
extern void fn_80177604(void);
extern void fn_801775E4(void);
extern void fn_8008D454(void *, void *, f32 *, f32, f32, f32);
extern void fn_8001295C(void *, void *, s32);
extern void fn_80095C00(void *, void *, void *, void *, f32, f32, f32, f32);

#define TAIL(P)                                                              \
    fn_8015D214((L *)&L4);                                                        \
    fn_8016106C(P[0], 3);                                                    \
    fn_801621B0(P[0], lbl_80387E5C);                                         \
    if ((P[3] & 0x10) == 0) {                                                \
        fn_80177604();                                                       \
        fn_801775E4();                                                       \
    }

void fn_8006900C(s32 a, s32 b) {
    u8 sp_frame[0x110] __attribute__((aligned(16)));
#define L4 (*(volatile L *) (sp_frame + 0xd0))
#define L3 (*(volatile L *) (sp_frame + 0x60))
#define L2 (*(volatile L *) (sp_frame + 0x20))
#define B5 (*(u8 *) (sp_frame + 0x00))
#define O1 (*(u8 *) (sp_frame + 0xa0))
#define O2 (*(u8 *) (sp_frame + 0xb8))
    u8 *table;
    s16 *p;
    u8 *g;
    f32 *q;
    u8 *q8;
    u8 *d8;
    u8 *a8;
    f32 tx, ty, tz;

    table = (u8 *) &lbl_8022A2D0;
    switch (a) {
    case 1:
        switch (b) {
        case 4:
            if (lbl_80385DD0 == 0) {
                break;
            }
            g = *lbl_80385DD0;
            p = (s16 *) (g + b * 8);
            d8 = table + 0x2d0;
            if (d8) {
                fn_80014E84((void *)&L4, table + 0x2d0, 0, table + 0x2ac);
            } else {
                fn_80015A30((L *)&L4, b);
                {
                    u8 *t = table + 0x2ac;
                    f32 tx = *(f32 *)(table + 0x2ac);
                    f32 ty = *(f32 *)(t + 4);
                    f32 tz = *(f32 *)(t + 8);
                    L4.x = tx;
                    L4.y = ty;
                    L4.z = tz;
                }
            }
            switch (p[2]) {
            case 0: {
                f32 tx = L4.x;
                f32 tz = L4.z;
                L4.x = lbl_80385190[0] * lbl_80387E14 + tx;
                L4.z = lbl_80385190[2] * lbl_80387E14 + tz;
                break;
            }
            case 1: {
                f32 tx = L4.x;
                f32 ty = L4.y;
                f32 tz = L4.z;
                L4.x = lbl_80385190[0] * lbl_80387E14 + tx;
                L4.y = lbl_80385190[1] * lbl_80387E14 + ty;
                L4.z = lbl_80385190[2] * lbl_80387E14 + tz;
                break;
            }
            }
            TAIL(p)
            break;
        case 5:
            if (lbl_80385DD0 == 0) {
                break;
            }
            g = *lbl_80385DD0;
            p = (s16 *) (g + b * 8);
            q8 = table + 0x2ac;
            ((Vec3 *) (sp_frame + 0x08))->x =
                lbl_80385190[0] * lbl_80387E14 + ((f32 *) q8)[0];
            ((Vec3 *) (sp_frame + 0x08))->y =
                lbl_80385190[1] * lbl_80387E14 + ((f32 *) q8)[1];
            ((Vec3 *) (sp_frame + 0x08))->z =
                lbl_80385190[2] * lbl_80387E14 + ((f32 *) q8)[2];
            fn_8008D454(sp_frame + 0x00, table + 0x2ac, lbl_80385190,
                        lbl_80385190[2], lbl_80385190[1], lbl_80387E14);
            fn_8001295C(&O1, sp_frame + 0x00, 0);
            fn_80095C00(sp_frame + 0x08, table + 0x2f0, &O2, table + 0x300,
                        lbl_80387E60, lbl_80387E64, lbl_80387E68, lbl_80387E14);
            break;
        case 3:
            if (lbl_80385DD0 == 0) {
                break;
            }
            g = *lbl_80385DD0;
            a8 = table + 0x2d0;
            p = (s16 *) (g + b * 8);
            d8 = a8 + 6;
            if (d8) {
                fn_80014E84((void *)&L3, d8, 0, (u8 *)a8 - 0x18);
            } else {
                fn_80015A30((L *)&L3, b);
                tx = *(f32 *)(table + 0x2ac + 0xc);
                ty = *(f32 *)(table + 0x2ac + 0x10);
                tz = *(f32 *)(table + 0x2ac + 0x14);
                L3.x = tx;
                L3.y = ty;
                L3.z = tz;
            }
            switch (p[2]) {
            case 0: {
                f32 tx = L3.x;
                f32 tz = L3.z;
                L3.x = lbl_80385190[0] * lbl_80387E6C + tx;
                L3.z = lbl_80385190[2] * lbl_80387E6C + tz;
                break;
            }
            case 1: {
                f32 tx = L3.x;
                f32 ty = L3.y;
                f32 tz = L3.z;
                L3.x = lbl_80385190[0] * lbl_80387E6C + tx;
                L3.y = lbl_80385190[1] * lbl_80387E6C + ty;
                L3.z = lbl_80385190[2] * lbl_80387E6C + tz;
                break;
            }
            }
            fn_8015D214((L *)&L3);
            fn_8016106C(p[0], 3);
            fn_801621B0(p[0], lbl_80387E5C);
            if ((p[3] & 0x10) == 0) {
                fn_80177604();
                fn_801775E4();
            }
            break;
        case 2:
            if (lbl_80385DD0 == 0) {
                break;
            }
            g = *lbl_80385DD0;
            a8 = table + 0x2d0;
            p = (s16 *) (g + b * 8);
            d8 = a8 + 12;
            if (d8) {
                fn_80014E84((void *)&L2, d8, 0, (u8 *)a8 - 0xc);
            } else {
                fn_80015A30((L *)&L2, b);
                {
                    u8 *t = table + 0x2ac;
                    f32 tx = *(f32 *)(t + 0x18);
                    f32 ty = *(f32 *)(t + 0x1c);
                    f32 tz = *(f32 *)(t + 0x20);
                    L2.x = tx;
                    L2.y = ty;
                    L2.z = tz;
                }
            }
            switch (p[2]) {
            case 0: {
                f32 tx = L2.x;
                f32 tz = L2.z;
                L2.x = lbl_80385190[0] * lbl_80387DE8 + tx;
                L2.z = lbl_80385190[2] * lbl_80387DE8 + tz;
                break;
            }
            case 1: {
                f32 tx = L2.x;
                f32 ty = L2.y;
                f32 tz = L2.z;
                L2.x = lbl_80385190[0] * lbl_80387DE8 + tx;
                L2.y = lbl_80385190[1] * lbl_80387DE8 + ty;
                L2.z = lbl_80385190[2] * lbl_80387DE8 + tz;
                break;
            }
            }
            fn_8015D214((L *)&L2);
            fn_8016106C(p[0], 3);
            fn_801621B0(p[0], lbl_80387E5C);
            if ((p[3] & 0x10) == 0) {
                fn_80177604();
                fn_801775E4();
            }
            break;
        }

    case 2:
        break;
    case 3:
        break;
    }
}
