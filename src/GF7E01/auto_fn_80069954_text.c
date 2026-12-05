#include "types.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec;

typedef struct {
    u8 pad[0x2AC];
    Vec v;              /* 0x2AC */
    u8 pad2[0x18];      /* 0x2B8..0x2D0 */
    u8 d2d0[0x30];      /* 0x2D0..0x300 */
    u8 d300[0x20];      /* 0x300 */
} State;

typedef struct {
    s16 a;
    s16 unk2;
    s16 b;
    s16 d;
} Elem;

typedef struct {
    Elem *p;
} Root;

typedef struct {
    u8 loc10[8];        /* 0x10 */
    u8 loc18[8];        /* 0x18 */
    u8 vec6[0x10];      /* 0x20 */
    u8 obj3[0x3C];      /* 0x30 */
    u8 pad1[4];         /* 0x6C */
    u8 obj4[0x3C];      /* 0x70 */
    u8 pad2[4];         /* 0xAC */
    u8 locB0[0x18];     /* 0xB0 */
    u8 locC8[0x18];     /* 0xC8 */
    u8 obj5[0x3C];      /* 0xE0 */
    u8 pad3[4];         /* 0x11C */
    u8 buf120[0x30];    /* 0x120 */
} Frame;

#define OBJVEC(o) ((Vec *)((o) + 0x30))

__declspec(section ".data") extern State lbl_8022A2D0;
extern Root *lbl_80385DD0;
extern f32 *lbl_80385190;
extern const f32 lbl_80387DE8;
extern const f32 lbl_80387E14;
extern const f32 lbl_80387E58;
extern const f32 lbl_80387E60;
extern const f32 lbl_80387E64;
extern const f32 lbl_80387E68;
extern const f32 lbl_80387E5C;
extern const f32 lbl_80387E6C;

extern void fn_8008D454(void *);
extern void fn_800139B8(void *, void *, s32, s32);
extern void fn_80016E6C(s32, void *);
extern void fn_80014E84(void *, void *, s32, void *);
extern void fn_80015A30(void *);
extern void fn_8001295C(void *, void *, s32);
extern void fn_80095C00(void *, void *, void *, void *, f32, f32, f32, f32);
extern void fn_8015D214(void *);
extern void fn_8016106C(s32, s32);
extern void fn_801621B0(s32, f32);
extern void fn_80177604();
extern void fn_801775E4();

void fn_80069954(s32 arg0, s32 arg1) {
    Frame f __attribute__((aligned(16)));
    Elem *elem;
    State *st = &lbl_8022A2D0;
    u8 *src;
    u8 *qp;
    Vec *vec;
    s32 idx;

    switch (arg0) {
    case 1:
    switch (arg1) {
    case 2:
        if (lbl_80385DD0 == 0) {
            return;
        }
        st = (State *)lbl_80385DD0->p;
        idx = arg1 * 8;
        fn_8008D454(f.loc18);
        *(s16 *)f.loc18 += 0x8000;
        fn_800139B8(f.buf120, f.loc18, 0, 0);
        *(f32 *)&f.buf120[0x24] = lbl_80385190[0] - lbl_80387E58 * *(f32 *)&f.buf120[0x18];
        *(f32 *)&f.buf120[0x28] = lbl_80385190[1] - lbl_80387E58 * *(f32 *)&f.buf120[0x1C];
        *(f32 *)&f.buf120[0x2C] = lbl_80385190[2] - lbl_80387E58 * *(f32 *)&f.buf120[0x20];
        fn_8016106C(*(s16 *)((u8 *)st + idx), 3);
        fn_80016E6C(*(s16 *)((u8 *)st + idx), f.buf120);
        return;

    case 5:
        if (lbl_80385DD0 == 0) {
            return;
        }
        elem = &lbl_80385DD0->p[arg1];
        src = (u8 *)&st->v;
        qp = st->d2d0;
        if (qp) {
            fn_80014E84(f.obj5, qp, 0, src);
        } else {
            fn_80015A30(f.obj5);
            vec = OBJVEC(f.obj5);
            vec->x = *(f32 *)src;
            vec->y = *(f32 *)(src + 4);
            vec->z = *(f32 *)(src + 8);
        }
        switch (elem->b) {
        case 0:
            vec = OBJVEC(f.obj5);
            vec->x += lbl_80385190[0] * lbl_80387E14;
            vec->z += lbl_80385190[2] * lbl_80387E14;
            break;
        case 1:
            vec = OBJVEC(f.obj5);
            vec->x += lbl_80385190[0] * lbl_80387E14;
            vec->y += lbl_80385190[1] * lbl_80387E14;
            vec->z += lbl_80385190[2] * lbl_80387E14;
            break;
        }
        fn_8015D214(f.obj5);
        fn_8016106C(elem->a, 3);
        fn_801621B0(elem->a, lbl_80387E5C);
        if (!(elem->d & 0x10)) {
            fn_80177604();
            fn_801775E4();
        }
        return;

    case 6:
        if (lbl_80385DD0 == 0) {
            return;
        }
        src = (u8 *)&st->v;
        vec = (Vec *)f.vec6;
        vec->x = lbl_80385190[0] * lbl_80387E14 + *(f32 *)src;
        vec->y = lbl_80385190[1] * lbl_80387E14 + *(f32 *)(src + 4);
        vec->z = lbl_80385190[2] * lbl_80387E14 + *(f32 *)(src + 8);
        fn_8008D454(f.loc10);
        fn_8001295C(f.locB0, f.loc10, 0);
        fn_80095C00(f.vec6, st->d2d0 + 0x20, f.locC8, st->d300,
                    lbl_80387E60, lbl_80387E64, lbl_80387E68, lbl_80387E14);
        return;
    case 4:
        if (lbl_80385DD0 == 0) {
            return;
        }
        elem = &lbl_80385DD0->p[arg1];
        src = (u8 *)&st->v;
        qp = st->d2d0 + 6;
        if (qp) {
            fn_80014E84(f.obj4, qp, 0, src + 0xC);
        } else {
            fn_80015A30(f.obj4);
            vec = OBJVEC(f.obj4);
            vec->x = *(f32 *)(src + 0xC);
            vec->y = *(f32 *)(src + 0x10);
            vec->z = *(f32 *)(src + 0x14);
        }
        switch (elem->b) {
        case 0:
            vec = OBJVEC(f.obj4);
            vec->x += lbl_80385190[0] * lbl_80387E6C;
            vec->z += lbl_80385190[2] * lbl_80387E6C;
            break;
        case 1:
            vec = OBJVEC(f.obj4);
            vec->x += lbl_80385190[0] * lbl_80387E6C;
            vec->y += lbl_80385190[1] * lbl_80387E6C;
            vec->z += lbl_80385190[2] * lbl_80387E6C;
            break;
        }
        fn_8015D214(f.obj4);
        fn_8016106C(elem->a, 3);
        fn_801621B0(elem->a, lbl_80387E5C);
        if (!(elem->d & 0x10)) {
            fn_80177604();
            fn_801775E4();
        }
        return;

    case 3:
        if (lbl_80385DD0 == 0) {
            return;
        }
        elem = &lbl_80385DD0->p[arg1];
        src = (u8 *)&st->v;
        qp = st->d2d0 + 0xC;
        if (qp) {
            fn_80014E84(f.obj3, qp, 0, src + 0x18);
        } else {
            fn_80015A30(f.obj3);
            vec = OBJVEC(f.obj3);
            vec->x = *(f32 *)(src + 0x18);
            vec->y = *(f32 *)(src + 0x1C);
            vec->z = *(f32 *)(src + 0x20);
        }
        switch (elem->b) {
        case 0:
            vec = OBJVEC(f.obj3);
            vec->x += lbl_80385190[0] * lbl_80387DE8;
            vec->z += lbl_80385190[2] * lbl_80387DE8;
            break;
        case 1:
            vec = OBJVEC(f.obj3);
            vec->x += lbl_80385190[0] * lbl_80387DE8;
            vec->y += lbl_80385190[1] * lbl_80387DE8;
            vec->z += lbl_80385190[2] * lbl_80387DE8;
            break;
        }
        fn_8015D214(f.obj3);
        fn_8016106C(elem->a, 3);
        fn_801621B0(elem->a, lbl_80387E5C);
        if (!(elem->d & 0x10)) {
            fn_80177604();
            fn_801775E4();
        }
        return;

    }
    }
}
