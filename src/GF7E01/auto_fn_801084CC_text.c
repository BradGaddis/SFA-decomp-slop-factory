#include "types.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Vec4;

typedef struct {
    u8 pad00[0x10];
    Vec3 a[4];
    u8 pad40[0x10];
    f32 t[4];
    Vec3 b[4];
    u8 flag[4];
    u8 pad94[0x0C];
} Slot;

typedef struct {
    u8 pad00[0x40];
    Vec3 f40;
    u8 pad4C[0x14];
    f32 f60;
    f32 f64;
    u32 f68;
    f32 f6C;
    f32 quat[4];
    u8 pad80[0x10];
    Vec3 f90;
    u8 pad9C[0x14];
    f32 fB0;
    f32 fB4;
    u32 fB8;
    u8 padBC[0x10];
    f32 fCC;
    u8 padD0[0x10];
    Slot slot[4];
} Obj;

extern s32 lbl_80385B14;
extern f32 lbl_80385B08;
extern f32 lbl_80389FE8;
extern f32 lbl_80389FF0;
extern f32 lbl_80389FF4;
extern f32 lbl_80389FF8;
extern f32 lbl_80389FFC;
extern f32 lbl_8038A000;
extern Vec4 lbl_8025EAC0[];
extern f32 lbl_802D7DF8[];

extern void fn_80176FD8(f32 *, f32 *, f32 *, f32 *, f32 *, f32 *);
extern void fn_8015D1C4(void);
extern s32 fn_8015EB54(void *, void *);
extern u32 fn_8015F1BC(f32, f32);
extern void fn_800FAF2C(void *, void *, void *, void *);
extern void fn_8016F89C(void *);

void fn_801084CC(Obj *o) {
    Slot *slot;
    s32 k;
    s32 i;
    f32 x;
    f32 y;
    f32 w;
    f32 h;
    f32 u0;
    f32 u1;
    f32 sv1;
    f32 sv0;
    Vec3 v __attribute__((aligned(16)));
    f32 s;
    u32 ang;

    k = lbl_80385B14;
    slot = (Slot *) ((u8 *) o + k * 0xA0 + 0xE0);
    if (k >= 4) {
        return;
    }
    fn_80176FD8(&x, &y, &w, &h, &u0, &u1);
    for (i = 0; i < 4; i++) {
        if (i == k) {
            continue;
        }
        if (slot->t[i] == lbl_80389FE8) {
            continue;
        }
        if (slot->t[i] == lbl_80389FF0) {
            fn_8015D1C4();
            fn_8015EB54(&v, &slot->a[i]);
            if ((x <= v.x) && (v.x <= x + w) && (y <= v.y) && (v.y <= y + h)
                && (slot->flag[i] == 0)) {
                slot->t[i] = lbl_80389FE8;
                continue;
            }
        }
        slot->t[i] = slot->t[i] - lbl_80385B08;
        slot->t[i] = (slot->t[i] <= lbl_80389FE8) ? lbl_80389FE8 : slot->t[i];
        s = (slot->t[i] <= lbl_80389FF4) ? slot->t[i] / lbl_80389FF4 : lbl_80389FF0;
        o->f40.x = lbl_80389FF8 + slot->b[i].x;
        o->f40.y = lbl_80389FFC + slot->b[i].y * lbl_802D7DF8[k];
        o->f40.z = lbl_8038A000;
        ang = fn_8015F1BC(slot->b[i].y, slot->b[i].x);
        o->f68 = (ang & 0xFFFF) + 0x6000;
        o->quat[0] = lbl_8025EAC0[i].x;
        o->quat[1] = lbl_8025EAC0[i].y;
        o->quat[2] = lbl_8025EAC0[i].z;
        o->quat[3] = lbl_8025EAC0[i].w;
        o->quat[3] = o->quat[3] * s;
        o->f90.x = lbl_80389FF8 + slot->b[i].x;
        o->f90.y = lbl_80389FFC + slot->b[i].y * lbl_802D7DF8[k];
        o->f90.z = lbl_8038A000;
        ang = fn_8015F1BC(slot->b[i].y, slot->b[i].x);
        o->fB8 = (ang & 0xFFFF) + 0x6000;
        o->fCC = s;
        {
            f32 zz = lbl_80389FF0;

            sv0 = zz;
            sv1 = zz;
            o->f60 = zz;
            o->f64 = zz;
        }
        fn_800FAF2C(&o->f40, &o->f40.y, &sv1, &sv0);
        fn_800FAF2C(&o->f90, &o->f90.y, &sv1, &sv0);
        o->f60 = o->f60 * sv1;
        o->f64 = o->f64 * sv0;
        o->fB0 = o->f60;
        o->fB4 = o->f64;
        fn_8016F89C(&o->f40);
        fn_8016F89C(&o->f90);
    }
}
