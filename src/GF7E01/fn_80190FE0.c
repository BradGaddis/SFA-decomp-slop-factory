#include "types.h"

extern s32 fn_8018A130(u32, u8 *);
extern u8 *fn_8018A20C(u32);
extern void fn_8014A9E0(u8 *);
extern void fn_80149C6C(u8 *);
extern void fn_8014AEC0(u8 *);
extern void fn_8014BA50(u8 *);
extern void fn_80146830(s32, u8 *);
extern void fn_8014683C(s32, u8 *);
extern void fn_8014AB0C();
extern void fn_80149DA0();
extern void fn_8014B268();
extern void fn_8014B5B8();
extern u8 lbl_80333AB8[];
extern s32 lbl_80386B38[2];

typedef struct { u8 pad[0x13C]; u8 flag; f32 v[5]; } Sub0;
typedef struct { u8 pad[0x1C4]; u8 flag; f32 v[6]; } Sub1;
typedef struct { u8 pad[0x90]; s32 v[3]; } Sub2;
typedef struct { u8 pad[0x3C]; s32 v[9]; } Sub3;

s32 fn_80190FE0(void) {
    u8 sp[0x90];
    s32 ret;
    u8 *base;
    u8 *p;
    s32 k;

    base = lbl_80333AB8;
    ret = fn_8018A130(1, sp + 0x48);
    if (ret < 0) {
        return ret;
    }
    p = fn_8018A20C(*(u8 *) (sp + 0x50));
    k = *(s32 *) (p + 8);
    switch (k) {
    case 0: {
        Sub0 *q = (Sub0 *) (base);
        q->flag = 0;
        q->v[0] = *(f32 *) (p + 0xC);
        q->v[1] = *(f32 *) (p + 0x10);
        q->v[2] = *(f32 *) (p + 0x14);
        q->v[3] = *(f32 *) (p + 0x18);
        q->v[4] = *(f32 *) (p + 0x1C);
        fn_8014A9E0((u8 *) q);
        fn_80146830((s32) fn_8014AB0C, (u8 *) (base));
        lbl_80386B38[0] = 0;
        break;
    }
    case 1: {
        Sub1 *q = (Sub1 *) (base + 0x154);
        q->flag = 0;
        q->v[0] = *(f32 *) (p + 0xC);
        q->v[1] = *(f32 *) (p + 0x10);
        q->v[2] = *(f32 *) (p + 0x14);
        q->v[3] = *(f32 *) (p + 0x18);
        q->v[4] = *(f32 *) (p + 0x1C);
        q->v[5] = *(f32 *) (p + 0x20);
        fn_80149C6C((u8 *) q);
        fn_80146830((s32) fn_80149DA0, (u8 *) (base + 0x154));
        lbl_80386B38[0] = 1;
        break;
    }
    default:
        fn_80146830(0, 0);
        lbl_80386B38[0] = -1;
        break;
    }
    ret = fn_8018A130(2, sp);
    if (ret < 0) {
        return ret;
    }
    p = fn_8018A20C(*(u8 *) (sp + 0x8));
    k = *(s32 *) (p + 8);
    switch (k) {
    case 2: {
        Sub2 *q = (Sub2 *) (base + 0x334);
        q->v[0] = *(s32 *) (p + 0xC);
        q->v[1] = *(s32 *) (p + 0x10);
        q->v[2] = *(s32 *) (p + 0x14);
        fn_8014AEC0((u8 *) q);
        fn_8014683C((s32) fn_8014B268, (u8 *) (base + 0x334));
        lbl_80386B38[1] = 2;
        break;
    }
    case 3: {
        Sub3 *q = (Sub3 *) (base + 0x3D0);
        q->v[0] = *(s32 *) (p + 0xC);
        q->v[1] = *(s32 *) (p + 0x10);
        q->v[2] = *(s32 *) (p + 0x14);
        q->v[3] = *(s32 *) (p + 0x18);
        q->v[4] = *(s32 *) (p + 0x1C);
        q->v[5] = *(s32 *) (p + 0x20);
        q->v[6] = *(s32 *) (p + 0x24);
        q->v[7] = *(s32 *) (p + 0x28);
        q->v[8] = *(s32 *) (p + 0x2C);
        fn_8014BA50((u8 *) q);
        fn_8014683C((s32) fn_8014B5B8, (u8 *) (base + 0x3D0));
        lbl_80386B38[1] = 3;
        break;
    }
    default:
        fn_8014683C(0, 0);
        lbl_80386B38[1] = -1;
        break;
    }
    return 0;
}
