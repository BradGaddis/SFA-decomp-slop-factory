#include "types.h"

typedef struct { f32 x; f32 y; f32 z; } Vec3;
typedef struct { s16 x; s16 y; s16 z; } Vec3s;

typedef struct {
    u8 pad000[6];
    u16 f6;
    u8 pad008[0x20 - 0x8];
    void (*fn20)(void);
    u8 pad024[0x2C - 0x24];
    void (*fn2C)(void);
    u8 pad030[0x38 - 0x30];
    Vec3 pos1[5];
    Vec3 pos2[5];
    Vec3 dir[5];
    Vec3s vals[5];
    u8 pad10A[0x114 - 0x10A];
    void *p114;
    f32 f118;
    s32 i11C;
    s8 b120;
    s8 b121;
    s8 b122;
    u8 pad123[0x128 - 0x123];
    void *p128;
    s32 i12C;
} Obj;

extern u8 lbl_8025FF90[];
extern u8 lbl_802B2900[];
extern s8 lbl_802A2B60[];
extern const f32 lbl_8038A7E8;
extern const f32 lbl_8038A7EC;
extern const f32 lbl_8038A7F0;
extern const f32 lbl_8038A7F4;
extern const f32 lbl_8038A7F8;
extern const f32 lbl_8038A7FC;
extern const f32 lbl_8038A800;
extern const f32 lbl_8038A804;
extern const f32 lbl_8038A808;
extern u32 lbl_8038B700;
extern u16 lbl_8038B704;

extern void *fn_80114BE8(void);
extern Obj *fn_8003D1D4(void *, void *, s32, s32);
extern u32 fn_80015AB8(s32);
extern void fn_8001295C(void *, void *, s32);
extern void fn_800131C4(void *, void *, void *);
extern void fn_801225EC(void);
extern void fn_80121FD8(void);
extern void fn_801223CC(void);

extern Obj *fn_80121C0C(Vec3 *arg0, Vec3 *arg1, s32 arg2) {
    void *t;
    Obj *o;
    Vec3s sp8;
    f32 sp10[12];
    f32 f31;
    s32 i;
    s32 n;
    u8 *base;
    u8 *q;
    u8 *v;

    base = lbl_8025FF90;
    t = fn_80114BE8();
    if (t == 0) {
        return 0;
    }
    o = fn_8003D1D4(lbl_802B2900, t, -1, 0x130);
    if (o != 0) {
    o->fn2C = fn_801225EC;
    o->f6 |= 1;
    o->i11C = -1;

    switch ((s8) arg2) {
    default:
        o->f118 = lbl_8038A7E8;
        o->p114 = base + 0x10;
        o->i11C = *(s32 *) base;
        o->b120 = 0;
        o->b121 = 0;
        o->b122 = (s8) arg2;
        f31 = lbl_8038A7EC;
        break;
    case 1:
        o->f118 = lbl_8038A7E8;
        o->p114 = base + 0x10;
        o->b122 = (s8) arg2;
        f31 = lbl_8038A7EC;
        break;
    case 2:
        o->f118 = lbl_8038A7F0;
        o->p114 = base + 0x20;
        o->b122 = (s8) arg2;
        f31 = lbl_8038A7EC;
        break;
    case 3:
        o->f118 = lbl_8038A7F4;
        o->p114 = base + 0x30;
        o->i11C = *(s32 *) base;
        o->b120 = 0;
        o->b121 = 0;
        o->b122 = (s8) arg2;
        f31 = lbl_8038A7F8;
        break;
    case 4:
        i = 0;
        goto tail1;
    case 5:
        i = 4;
        goto tail1;
    case 6:
        i = 8;
    tail1:
        o->f118 = lbl_8038A7F4;
        o->p114 = (u8 *) (base + 0x40) + i * 4;
        o->b122 = (s8) arg2;
        f31 = lbl_8038A7F8;
        break;
    case 7:
        i = 0;
        goto tail2;
    case 8:
        i = 4;
        goto tail2;
    case 9:
        i = 8;
    tail2:
        o->f118 = lbl_8038A7F4;
        o->p114 = (u8 *) (base + 0x70) + i * 4;
        o->i11C = *(s32 *) base;
        o->b120 = 0;
        o->b121 = 0;
        o->b122 = (s8) arg2;
        f31 = lbl_8038A7F8;
        break;
    case 15:
        o->f118 = lbl_8038A7F4;
        o->p114 = base + 0xA0;
        o->i11C = *(s32 *) base;
        o->b120 = 0;
        o->b121 = 0;
        o->b122 = (s8) arg2;
        f31 = lbl_8038A7FC;
        break;
    case 20:
        o->f118 = lbl_8038A7F4;
        o->p114 = base + 0xB0;
        o->i11C = *(s32 *) base;
        o->b120 = 0;
        o->b121 = 0;
        o->b122 = (s8) arg2;
        f31 = lbl_8038A800;
        break;
    case 10:
        o->f118 = lbl_8038A804;
        o->p114 = base + 0xC0;
        o->b122 = (s8) arg2;
        f31 = lbl_8038A800;
        break;
    case 11:
        o->f118 = lbl_8038A7F4;
        o->p114 = base + 0xD0;
        o->b122 = (s8) arg2;
        f31 = lbl_8038A808;
        break;
    case 21:
        o->f118 = lbl_8038A7F4;
        o->p114 = base + 0xE0;
        o->b122 = (s8) arg2;
        f31 = lbl_8038A800;
        break;
    case 22:
        o->f118 = lbl_8038A7F4;
        o->p114 = base + 0xF0;
        o->b122 = (s8) arg2;
        f31 = lbl_8038A800;
        break;
    }

    q = (u8 *) o;
    v = (u8 *) o;
    for (n = 0; n < 5; n++) {
        *(f32 *) (q + 0x38) = arg0->x;
        *(f32 *) (q + 0x3C) = arg0->y;
        *(f32 *) (q + 0x40) = arg0->z;
        *(f32 *) (q + 0x74) = arg0->x;
        *(f32 *) (q + 0x78) = arg0->y;
        *(f32 *) (q + 0x7C) = arg0->z;
        *(f32 *) (q + 0xB0) = arg1->x * f31;
        *(f32 *) (q + 0xB4) = arg1->y * f31;
        *(f32 *) (q + 0xB8) = arg1->z * f31;
        *(u32 *) &sp8 = lbl_8038B700;
        *(u16 *) ((u8 *) &sp8 + 4) = lbl_8038B704;
        sp8.x = (s16) fn_80015AB8(1);
        sp8.y = (s16) fn_80015AB8(3);
        sp8.z = (s16) fn_80015AB8(2);
        *(s16 *) (v + 0xEC) = sp8.x;
        *(s16 *) (v + 0xEE) = sp8.y;
        *(s16 *) (v + 0xF0) = sp8.z;
        fn_8001295C(sp10, &sp8, 4);
        fn_800131C4(q + 0xB0, q + 0xB0, sp10);
        q += 0xC;
        v += 6;
    }

    if (lbl_802A2B60[0x13C] == 2) {
        o->fn20 = fn_80121FD8;
    } else {
        o->fn20 = fn_801223CC;
    }
    o->p128 = t;
    o->i12C = *(s32 *) t;
    }
    return o;
}
