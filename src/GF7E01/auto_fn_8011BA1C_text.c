#include "types.h"

typedef struct {
    f32 x, y, z;
} Vec;

typedef struct {
    u8 pad0[8];
    u16 f8;
    u8 pad1[6];
    u8 *f10;
    u8 pad2[4];
    u8 *f18;
    u8 pad3[0x18];
    s32 f34;
    u8 pad4[0x38];
    Vec v70;
    u8 pad5[4];
    f32 f80;
    f32 f84;
    u8 pad6[8];
    s32 f90;
    s32 f94;
    s32 f98;
    u8 pad6b[0x14];
    u8 fB0;
    u8 pad7[0xF];
    s8 fC0;
    s8 fC1;
    s8 fC2;
    u8 pad8[1];
    f32 fC4;
    f32 fC8;
    f32 fCC;
    f32 fD0;
    f32 fD4;
    u8 *fD8;
    u32 fDC;
    u8 fE0[0x10];
    u8 fF0[0x18];
    u8 f108[0xC];
    s8 f114;
} Obj;

typedef struct {
    s16 ang10[3];
    u8 pad0[2];
    Vec v18;
    u8 pad1[0xC];
    Vec v30;
    u8 pad2[4];
    f32 mtx[9];
} Frame;

#define ang10 ((s16 *) (sp + 0x00))
#define v18 ((Vec *) (sp + 0x08))
#define v30 ((Vec *) (sp + 0x20))
#define mtx ((f32 *) (sp + 0x30))

extern f32 lbl_80385B08;
extern f32 lbl_8038A6D8;
extern f32 lbl_8038A70C;
extern f32 lbl_8038A718;
extern f32 lbl_8038A71C;
extern f32 lbl_8038A720;
extern f32 lbl_8038A724;
extern u8 lbl_802B2900[];

extern void fn_8003CFD0(void *, void *);
extern void fn_8001DA20(s32, Vec *);
extern void fn_8015E8A8(Vec *, Vec *, Vec *);
extern f32 fn_8015ECE4(Vec *);
extern void fn_8001295C(f32 *, s16 *, s32);
extern void fn_800131C4(Vec *, Vec *, f32 *);
extern void fn_8009145C(s32, Vec *, s32, s32, f32);
extern void fn_8008C92C(f32 *, f32 *, f32 *, f32 *, void *, s32, s32);
extern void fn_80067A14(s32);
extern void fn_800679D4(s32);

void fn_8011BA1C(Obj *p) {
    u8 sp[0x60] __attribute__((aligned(16)));
    u8 *ref;
    u8 *cur;
    s32 st;
    s32 rst;
    f32 s;
    f32 f1;
    f32 f2;
    f32 f4;
    u8 t;

    ref = p->fD8;
    cur = p->f10;
    if (ref != cur || p->fDC != *(u32 *) cur) {
        fn_8003CFD0(lbl_802B2900, p);
        return;
    }
    if (p->fB0 >> 7 & 1) {
        s = lbl_8038A718;
    } else {
        s = lbl_8038A71C;
    }
    p->fC1 = 0;
    if (p->fB0 >> 7 & 1) {
        p->fC2 = ref[0xC2];
        rst = ((s8 *) ref)[0xC0];
        switch (rst) {
        case 0:
            p->fC1 = -1;
            break;
        case 2:
            p->fC0 = p->fC2 == 1 ? 1 : 3;
            break;
        case 3:
            p->fC0 = p->fC2 == 1 ? 1 : 3;
            break;
        case 1:
            p->fC0 = 0;
            break;
        }
    } else {
        fn_8001DA20(0, v30);
        fn_8015E8A8(v30, v30, &p->v70);
        if (fn_8015ECE4(v30) < p->fC4) {
            t = 1;
        } else {
            t = 0;
        }
        p->fC2 = t;
        if (p->fC2 != 0) {
            if (p->fC0 != 2) {
                p->fC0 = 1;
            }
        } else if (p->fC0 != 0) {
            p->fC0 = 3;
        }
    }
    st = p->fC0;
    switch (st) {
    case 1:
        f2 = lbl_8038A6D8;
        f1 = lbl_8038A720 * (s * lbl_80385B08);
        p->fD0 = p->fD4 * f1 + p->fD0;
        if (p->fD0 > f2) {
            p->fD0 = f2;
            p->fC0 = 2;
            if (p->f114 == 0) {
                fn_8009145C(0x2B, &p->v70, 0, 0, lbl_8038A70C);
                p->f114 = 1;
            }
        }
        goto shared;
    case 3:
        if (p->f8 != 0) {
            s8 *o = (s8 *) p->f18;
            if (o[0xC0] != 0) {
                goto done;
            }
        }
        f4 = -s;
        f1 = lbl_8038A724 * (s * lbl_80385B08);
        p->fD0 = p->fD0 - p->fD4 * f1;
        if (p->fD0 < f4) {
            p->fD0 = f4;
            p->fC0 = 0;
        }
        p->f114 = 0;
        goto shared;
    case 0:
        if (!(p->fB0 >> 7 & 1)) {
            p->fC1 = -1;
        }
        goto done;
    default:
        goto done;
    }
shared:
    if (p->fB0 >> 7 & 1) {
        p->f84 = p->fD0;
    } else {
        (*ang10) = (s16) p->f90;
        *(ang10 + 1) = (s16) p->f94;
        *(ang10 + 2) = (s16) p->f98;
        fn_8001295C(mtx, ang10, 4);
        f1 = lbl_8038A6D8;
        v18->x = f1;
        v18->y = p->fD0;
        v18->z = f1;
        fn_800131C4(v18, v18, mtx);
        p->f80 = p->fC8 + v18->x;
        p->f84 = p->fCC + v18->y;
    }
done:
    fn_8008C92C(&p->f80, (f32 *) p->fF0, (f32 *) p->f108, (f32 *) p->fE0, p, 6, 0);
    if (p->f34 >= 0) {
        if (p->fC1 != 0) {
            fn_80067A14(p->f34);
        } else {
            fn_800679D4(p->f34);
        }
    }
}
