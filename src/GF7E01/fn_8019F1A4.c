#include "types.h"

typedef struct {
    s8 f0;
    u8 pad0[0x13];
    u32 f14;
    u8 pad1[0x70];
    u32 f88;
    u8 pad2[4];
} RecA;

typedef struct {
    s8 f0;
    u8 pad0[0xB];
} RecB;

typedef struct {
    s8 f0;
    u8 f1;
    u8 f2;
    u8 pad0;
    u32 f4;
    u32 f8;
    u32 fC;
    u8 pad1[0x18];
    u32 f28;
    u32 f2C;
    u32 f30;
    u32 f34;
    u32 f38;
    u32 f3C;
    s32 f40;
    s32 f44;
    u32 f48;
    u32 f4C;
    s32 f50;
    s32 f54;
    u32 f58;
    u32 f5C;
    s32 f60;
    u32 f64;
    u32 f68;
    u32 f6C;
    u32 f70;
    u32 f74;
    u32 f78;
    u32 f7C;
    u32 f80;
    u32 f84;
    u8 pad2[0x240];
    u16 f2C8;
    u16 f2CA;
    u16 f2CC;
    u16 f2CE;
    u8 pad3[6];
    u8 f2D6;
    u8 f2D7[0x10];
    u8 pad4[1];
    u16 f2E8;
    u16 f2EA;
    u16 f2EC;
    u8 pad5[0x0A];
} Slot;

typedef struct {
    u8 pad0[0x10];
    RecA arr1[16];
    RecB arr2[16];
    Slot slots[8];
} Glob;

extern Glob lbl_8034DA78;
extern u32 fn_8019DC00(s32, s32, s32, s32);
extern void *memset(void *, s32, u32);

s32 fn_8019F1A4(s32 n, u32 *src, u32 v) {
    Slot *s;
    s32 i;
    s32 j;
    u8 *fp;
    u8 *f1;
    u32 *dst;
    Glob *g;
    u32 v44;
    u8 *p8;
    RecB *a2;
    RecB *pb;
    RecA *pa;

    g = &lbl_8034DA78;
    p8 = (u8 *) g->slots;
    for (i = 0; i < 8; i++) {
        if (*(s8 *) p8 == 0) {
            break;
        }
        p8 += 0x2F8;
    }
    if (i == 8) {
        return 0;
    }
    s = &g->slots[i];
    s->f2 = (u8) n;
    if (n > 0) {
        dst = (u32 *) s;
        for (j = 0; j < n; j++) {
            dst[j + 1] = src[j];
        }
    }
    s->fC = v;
    s->f1 = 0;
    s->f28 = 0;
    s->f2C = 0;
    s->f30 = 0;
    s->f34 = 0x7FFF0000;
    s->f48 = fn_8019DC00(0, 0, 4, 4);
    s->f4C = 3;
    s->f58 = n;
    s->f5C = 0xAC44;
    s->f54 = 4;
    s->f50 = 0x12;
    s->f44 = ((s->f50 - 2) * 8) / s->f54;
    s->f60 = 0x7FFF0000;
    s->f64 = 0x1F4;
    s->f68 = 0;
    s->f6C = 0;
    s->f70 = 0;
    s->f74 = 0;
    s->f78 = 0;
    s->f7C = 0;
    s->f38 = 0;
    s->f3C = 0;
    s->f40 = s->f44 * ((s->f60 - 1) / s->f44 + 1);
    a2 = g->arr2;
    v44 = s->f44;
    fp = 0;
    pb = a2;
    for (i = 0; i < 16; i++) {
        fp = (u8 *) pb;
        if (pb->f0 == 0) {
            break;
        }
        pb++;
    }
    if (i >= 16) {
        fp = 0;
    }
    if (fp == 0) {
        f1 = 0;
    } else {
        pa = g->arr1;
        for (j = 0; j < 16; j++) {
            f1 = (u8 *) pa;
            if (pa->f0 == 0) {
                break;
            }
            pa++;
        }
        *(u32 *) (f1 + 0x14) = v44;
        *(u32 *) (f1 + 0x88) = (u32) fp;
        if (j < 16) {
            *(u8 *) f1 = 1;
        } else {
            f1 = 0;
        }
    }
    s->f80 = (u32) f1;
        v44 = s->f44;
    fp = 0;
    pb = a2;
    for (i = 0; i < 16; i++) {
        fp = (u8 *) pb;
        if (pb->f0 == 0) {
            break;
        }
        pb++;
    }
    if (i >= 16) {
        fp = 0;
    }
    if (fp == 0) {
        f1 = 0;
    } else {
        pa = g->arr1;
        for (j = 0; j < 16; j++) {
            f1 = (u8 *) pa;
            if (pa->f0 == 0) {
                break;
            }
            pa++;
        }
        *(u32 *) (f1 + 0x14) = v44;
        *(u32 *) (f1 + 0x88) = (u32) fp;
        if (j < 16) {
            *(u8 *) f1 = 1;
        } else {
            f1 = 0;
        }
    }
    s->f84 = (u32) f1;
    s->f2C8 = 0;
    s->f2CA = 0;
    s->f2CC = 0;
    s->f2CE = 0;
    s->f2D6 = 0;
    s->f2E8 = 0;
    s->f2EA = 0xFF80;
    s->f2EC = 0xFF80;
    memset(s->f2D7, 0, 0x10);
    s->f0 = 1;
    return (s32) s;
}
