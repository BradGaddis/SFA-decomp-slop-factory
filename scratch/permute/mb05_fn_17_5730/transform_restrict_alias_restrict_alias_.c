#include "types.h"

typedef struct {
    u8 pad00[6];
    u16 f06;
    u8 pad08[0x10 - 0x08];
    u8 *f10;
    u8 pad14[0x20 - 0x14];
    void *f20;
    void *f24;
    void *f28;
    void *f2C;
    u8 pad30[0x80 - 0x30];
    f32 f80;
    f32 f84;
    f32 f88;
    u32 f8C;
    u32 f90;
    u32 f94;
    u32 f98;
    u8 pad9C[0xA8 - 0x9C];
    u32 fA8;
    u8 padAC[0xB0 - 0xAC];
    union {
        u8 fB0;
        struct {
            u8 top : 1;
            u8 rest : 7;
        } bf;
    } uB0;
    u8 padB1[0xC4 - 0xB1];
    void *fC4;
    u16 fC8;
    u8 padCA[2];
    u8 fCC;
    u8 padCD[0xDC - 0xCD];
    u16 fDC;
    u8 padDE[0xE4 - 0xDE];
    u16 fE4;
    u8 padE6[0x100 - 0xE6];
    volatile u8 *f100;
    u32 f104;
    u32 f108;
    u32 f10C;
    union {
        u32 w;
        f32 f;
    } u110;
} Obj;

typedef struct {
    u8 pad00[0x64];
    s32 f64;
    s32 f68;
    f32 f6C;
    f32 f70;
    f32 f74;
    s32 f78;
    s32 f7C;
    f32 f80;
    f32 f84;
    f32 f88;
    s32 f8C;
    s32 f90;
    f32 f94;
    f32 f98;
    f32 f9C;
    s32 fA0;
    s32 fA4;
    f32 fA8;
    f32 fAC;
    f32 fB0;
    s32 fB4;
    s32 fB8;
    f32 fBC;
    f32 fC0;
    f32 fC4;
    s32 fC8;
    s32 fCC;
    f32 fD0;
    f32 fD4;
    f32 fD8;
} Data;

extern u8 lbl_802B2900[];
extern u8 lbl_17_data_E8[];
__declspec(section ".rodata") extern const f32 lbl_17_rodata_C0;
extern f32 lbl_17_rodata_E0;
extern f32 lbl_17_rodata_E4;
extern f32 lbl_17_rodata_E8;

extern u8 *fn_8003D1D4(u8 *, void *, s32, s32);
extern void fn_8002010C(u8 *, s32, s32);
extern s32 fn_80067D2C(s32, u8 *, s32, u8 *, s32);
extern void fn_17_6910(Obj *, s32);
extern void fn_17_5F78(void);
extern void fn_17_5FB8(void);
extern void fn_17_624C(void);
extern void fn_17_628C(void);
extern void fn_17_6448(void);
extern void fn_17_7FD4(void);
extern void fn_17_B4B4(void);
extern void fn_17_B500(void);
extern void fn_17_B548(void);
extern void fn_8003D75C(void);

#define INIT_OBJ(o, L, F0, F1, F2, S)                                         \
    fn_8002010C((u8 *) (o), 4, 0);                                            \
    (o)->fE4 = 0;                                                             \
    (o)->fC4 = fn_17_B500;                                                    \
    (o)->f24 = fn_8003D75C;                                                   \
    (o)->f2C = fn_17_B4B4;                                                    \
    d = (Data *) lbl_17_data_E8;                                              \
    if (d->L >= 0) {                                                          \
        (o)->fA8 = d->L;                                                      \
    } else {                                                                  \
        (o)->fA8 = 0;                                                         \
        (o)->f2C = 0;                                                         \
        (o)->f06 &= 0xFFFE;                                                   \
    }                                                                         \
    (o)->f80 = d->F0;                                                         \
    (o)->f84 = d->F1;                                                         \
    (o)->f88 = d->F2;                                                         \
    (o)->f98 = 0;                                                             \
    (o)->f94 = 0;                                                             \
    (o)->f90 = 0;                                                             \
    (o)->uB0.bf.top = 1;                                                      \
    if (d->S >= 0) {                                                          \
        (o)->fDC = (u16) fn_80067D2C(d->S, (u8 *) (o), 0, (u8 *) (o) + 0x40, 0x1801); \
        (o)->fC8 |= 0x2000;                                                   \
        (o)->f28 = fn_17_B548;                                                \
    }                                                                         \
    (o)->fCC = 7

void fn_17_5730(Obj * __restrict arg0, s32 arg1) {
    Obj *self = arg0;
    Obj *a;
    u32 t98;
    Obj *b;
    Obj *c;
    Obj *e;
    Obj *f;
    Obj *g;
    Data *d;

    a = (Obj *) fn_8003D1D4(lbl_802B2900, self, -1, 0x110);
    if (a != 0) {
        INIT_OBJ(a, f64, f6C, f70, f74, f68);
    }
    if (a != 0) {
        t98 = (u32) (s32) ((lbl_17_rodata_E0 * (lbl_17_rodata_E4 * (f32) arg1)) / lbl_17_rodata_E8);
        a->f104 = *(u32 *) (self->f10 + 0xC8);
        a->f100 = self->f10;
        a->f108 = 0;
        a->f10C = arg1;
        a->f98 = t98;

        b = (Obj *) fn_8003D1D4(lbl_802B2900, a, -1, 0x120);
        if (b != 0) {
            INIT_OBJ(b, f78, f80, f84, f88, f7C);
        }
        if (b != 0) {
            b->f100 = *(u8 **) (a->f10 + 0x10);
            b->f104 = *(u32 *) (b->f100 + 0xC8);
            b->f108 = 0;
            b->f10C = arg1;
            b->u110.f = lbl_17_rodata_C0;
            b->f20 = fn_17_628C;
            b->f2C = fn_17_624C;
        }

        c = (Obj *) fn_8003D1D4(lbl_802B2900, a, -1, 0x120);
        if (c != 0) {
            INIT_OBJ(c, f8C, f94, f98, f9C, f90);
        }
        if (c != 0) {
            c->f100 = *(u8 **) (a->f10 + 0x10);
            c->f104 = *(u32 *) (c->f100 + 0xC8);
            c->f108 = 0;
            c->f10C = arg1;
            c->u110.w = 0;
            c->f20 = fn_17_5FB8;
            c->f2C = fn_17_5F78;
        }

        e = (Obj *) fn_8003D1D4(lbl_802B2900, a, -1, 0x120);
        if (e != 0) {
            INIT_OBJ(e, fA0, fA8, fAC, fB0, fA4);
        }
        if (e != 0) {
            e->f100 = *(u8 **) (a->f10 + 0x10);
            e->f104 = *(u32 *) (e->f100 + 0xC8);
            e->f108 = 0;
            e->f10C = arg1;
            e->u110.w = 1;
            e->f20 = fn_17_5FB8;
            e->f2C = fn_17_5F78;
        }

        f = (Obj *) fn_8003D1D4(lbl_802B2900, a, -1, 0x120);
        if (f != 0) {
            INIT_OBJ(f, fB4, fBC, fC0, fC4, fB8);
        }
        if (f != 0) {
            f->f100 = *(u8 **) (*(u8 **) (f->f10 + 0x10) + 0x10);
            f->f104 = *(u32 *) (f->f100 + 0xC8);
            f->f108 = 0;
            f->f10C = arg1;
            f->f20 = fn_17_6448;
        }

        fn_17_6910(a, arg1);

        g = (Obj *) fn_8003D1D4(lbl_802B2900, a, -1, 0x120);
        if (g != 0) {
            INIT_OBJ(g, fC8, fD0, fD4, fD8, fCC);
        }
        if (g != 0) {
            g->f100 = *(u8 **) (a->f10 + 0x10);
            g->f104 = *(u32 *) (g->f100 + 0xC8);
            g->f108 = 0;
            g->f10C = arg1;
            g->f20 = fn_17_7FD4;
            g->f2C = 0;
        }
    }
}
