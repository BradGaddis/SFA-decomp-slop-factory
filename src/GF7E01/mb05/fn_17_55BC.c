#include "types.h"

typedef struct {
    u8 pad00[6];
    u16 f06;
    u8 pad08[0x24 - 0x08];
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
    u8 *f100;
    u32 f104;
    u32 f108;
    u32 f10C;
} Obj;

typedef struct {
    u8 pad00[0x50];
    s32 f50;
    s32 f54;
    f32 f58;
    f32 f5C;
    f32 f60;
} Data;

extern u8 lbl_802B2900[];
extern u8 lbl_17_data_E8[];

extern u8 *fn_8003D1D4(u8 *, s32, s32, s32);
extern void fn_8002010C(u8 *, s32, s32);
extern s32 fn_80067D2C(s32, u8 *, s32, u8 *, s32);
extern void fn_17_5730(Obj *, s32);
extern void fn_17_B500(void);
extern void fn_17_B4B4(void);
extern void fn_8003D75C(void);
extern void fn_17_B548(void);

void fn_17_55BC(s32 arg0) {
    Obj *o;
    Data *d;
    s32 i;

    o = (Obj *) fn_8003D1D4(lbl_802B2900, arg0, -1, 0x110);
    if (o != 0) {
        fn_8002010C((u8 *) o, 4, 0);
        o->fE4 = 0;
        o->fC4 = fn_17_B500;
        o->f24 = fn_8003D75C;
        o->f2C = fn_17_B4B4;
        d = (Data *) lbl_17_data_E8;
        if (d->f50 >= 0) {
            o->fA8 = d->f50;
        } else {
            o->fA8 = 0;
            o->f2C = 0;
            o->f06 &= 0xFFFE;
        }
        o->f80 = d->f58;
        o->f84 = d->f5C;
        o->f88 = d->f60;
        o->f98 = 0;
        o->f94 = 0;
        o->f90 = 0;
        o->uB0.bf.top = 1;
        if (d->f54 >= 0) {
            o->fDC = (u16) fn_80067D2C(d->f54, (u8 *) o, 0, (u8 *) o + 0x40, 0x1801);
            o->fC8 |= 0x2000;
            o->f28 = fn_17_B548;
        }
        o->fCC = 7;
    }
    if (o != 0) {
        o->f100 = (u8 *) arg0;
        o->f104 = *(u32 *) (o->f100 + 0xC8);
        o->f108 = 0;
        o->f10C = 0;
        for (i = 0; i < 6; i++) {
            fn_17_5730(o, i);
        }
    }
}
