#include "types.h"

typedef struct { f32 x, y, z; } Vec;

typedef struct {
    u8 pad[0x38C];
    u8 *f38C;
    u32 f390;
} Sub108;

typedef struct {
    u8 pad[8];
    f32 f8;
    f32 fC;
    f32 f10;
    f32 f14;
    f32 f18;
} T5751C;

typedef struct {
    u32 f0;
    f32 f4;
    f32 f8;
    f32 fC;
    f32 f10;
    f32 f14;
    f32 f18;
    f32 f1C;
    u8 f20;
    u8 pad[3];
} S2;

typedef struct {
    u8 *f0;
    f32 f4;
    f32 f8;
    f32 fC;
    f32 f10;
    u8 pad0[8];
    u8 *f1C;
    u8 f20;
    u8 pad1[3];
    s32 f24;
    s16 f28;
    u8 f2A;
    u8 pad2;
    s16 f2C;
    u8 pad3[4];
    s16 f32;
    Vec v34;
    Vec v40;
    u8 pad4[0xC];
    f32 f58;
    u8 *f5C;
} S1;

typedef struct {
    S1 loc1;
    S2 loc2;
} Frame;

typedef struct {
    f32 mtx[9];
    u8 buf94[0x34];
    f32 mtx2[9];
} MB;

typedef struct {
    u8 pad0[0x70];
    f32 f70;
    f32 f74;
    f32 f78;
    u8 padA[4];
    f32 f80;
    f32 f84;
    f32 f88;
    u8 padB[4];
    s32 f90;
    s32 f94;
    s32 f98;
    u8 pad1[0x42];
    s16 fde;
    u8 pad2[0x10];
    f32 f0;
    u8 f4;
    u8 f5;
    u8 pad3[0x0A];
    f32 f100;
    s32 f104;
    Sub108 *f108;
    u32 f10C;
    f32 f110;
    u8 pad4[0x0C];
    Vec v120;
    s8 f12C;
    s8 f12D;
    u8 pad5[2];
    f32 f130;
    f32 f134;
    f32 f138;
    f32 f13C;
    f32 f140;
    u8 pad6[0x20];
    u8 f164[8];
    u8 pad7[0x04];
    u8 f170[0x40];
    f32 f1B0;
    f32 f1B4;
    f32 f1B8;
    u8 f1BC;
    s8 f1BD;
} Obj;

typedef struct {
    u32 f0;
    f32 f4;
    f32 f8;
    f32 fC;
    f32 f10;
    f32 f14;
    f32 f18;
    u8 pad[8];
    s32 f24;
    s16 f28;
    u8 f2A;
} Box;

extern f32 lbl_80385B00;
extern f32 lbl_80385B08;
extern const f32 lbl_8038A5D4;
extern const f32 lbl_8038A5D8;
extern const f64 lbl_8038A5E0;
extern const f32 lbl_8038A5E8;
extern const f32 lbl_8038A5EC;
extern const f32 lbl_8038A5F0;
extern const f32 lbl_8038A5F4;
extern const f32 lbl_8038A5F8;
extern const f32 lbl_8038A5FC;
extern f32 lbl_8038A600;
extern f32 lbl_8038A604;
extern f32 lbl_8038A608;
extern const f32 lbl_8038A60C;
extern const f32 lbl_8038A610;
extern const f32 lbl_8038A614;

extern Vec lbl_80215B00;
extern u8 lbl_8029A8B0[];
extern u8 lbl_802A2B60[];
extern u8 lbl_802A3050[];
extern u8 lbl_802B2900[];
extern Box lbl_802DD390;

extern void fn_8001295C(f32 *, s16 *, s32);
extern void fn_800131C4(Vec *, Vec *, f32 *);
extern u32 fn_80024FD4(Box *, s32);
extern s32 fn_80025264(S1 *);
extern void fn_80025960(S1 *, S2 *);
extern void fn_8003CFD0(void *, void *);
extern void fn_80043144(s32, Obj *, f32);
extern void *fn_8005751C(void);
extern f32 fn_80063274(f32 *, Vec *, f32 *, Obj *, s32, f32, f32);
extern u32 fn_80065284(Vec *, s16 *, Obj *, s32, f32);
extern f32 fn_80066520(Vec *, u8 *, s32, u32);
extern s32 fn_8006F280(Vec *, s32);
extern f32 fn_80076554(s32, f32, f32);
extern void fn_8008C92C(f32 *, f32 *, f32 *, f32 *, Obj *, s32, s32, f32);
extern void fn_80091020(s32);
extern void fn_8009145C(s32, Vec *, s32, s32, f32, f32);
extern void fn_800CB6B0(u8 *, u8 *, Obj *, Vec *, s16, s32, s32, s32, f32, f32, f32);
extern void fn_800CDEF4(s32, s32, s32, Vec *, s32, s32, f32);
extern f32 fn_800FE798(s32, s32, f32, f32, f32);
extern void fn_80123F20(s32 *, Vec *);
extern f32 fn_8015ECE4(Vec *);
extern void fn_8015E904(Vec *, Vec *);

void fn_80116490(Obj *p) {
    Frame f;
    MB mb;
    Vec v60 __attribute__((aligned(16)));
    Vec v4C;
    Vec v40;
    Vec v34;
    Vec v28;
    s16 ang20[3];
    u8 buf18[8];
    s16 ang10[3];

    if (p->f4 & 0x40) {
        if (p->f4 & 0x20) {
            u8 idx;
            s32 b;
            u16 ub;

            if (p->fde <= 0) {
                idx = p->f5;
            } else {
                idx = p->f12C;
            }
            b = p->f12D;
            fn_8009145C(0x82, (Vec *) &p->f80, 0, 0, lbl_8038A5D4, lbl_8038A5D8);
            fn_800CDEF4(0, b, 0, (Vec *) &p->f80, 0, 1, lbl_8038A5D4);
            ub = (u16) b;
            f.loc1.f28 = (s16) b;
            f.loc1.f0 = (u8 *) p;
            f.loc1.f24 = 0xF70;
            f.loc1.f20 = 1;
            f.loc1.f2A = idx;
            f.loc1.f4 = p->f80;
            f.loc1.f8 = p->f84;
            f.loc1.fC = p->f88;
            f.loc1.f10 = (f32) * (s16 *) (lbl_802A3050 + ub * 0x28 + 6);
            if (fn_80025264(&f.loc1) == 0) {
                f.loc1.f2C = -1;
                f.loc1.f5C = NULL;
                fn_80065284((Vec *) &f.loc1.f4, &f.loc1.f2C, p, 0x1FF, f.loc1.f10);
                if (f.loc1.f5C != NULL) {
                    f.loc2.f0 = (u32) f.loc1.f5C;
                    f.loc2.f8 = f.loc1.v40.x;
                    f.loc2.fC = f.loc1.v40.y;
                    f.loc2.f10 = f.loc1.v40.z;
                    f.loc2.f14 = f.loc1.v34.x;
                    f.loc2.f18 = f.loc1.v34.y;
                    f.loc2.f1C = f.loc1.v34.z;
                    f.loc2.f4 = f.loc1.f58;
                    f.loc2.f20 = f.loc1.f32;
                    fn_80025960(&f.loc1, &f.loc2);
                }
            }
            p->f0 = lbl_8038A5D8;
            p->f4 &= ~0x30;
            if (p->f104 >= 0) {
                fn_80091020(p->f104);
                p->f104 = -1;
            }
        } else {
            p->f0 = p->f0 + lbl_80385B08;
            if (p->f0 > lbl_8038A5E8) {
                fn_8003CFD0(&lbl_802B2900, p);
                return;
            }
        }
    } else {
        v60.x = lbl_8038A5EC * p->v120.x;
        v60.y = lbl_8038A5EC * p->v120.y;
        v60.z = lbl_8038A5EC * p->v120.z;
        fn_80123F20(&p->f90, &v60);
        if (!(p->f4 & 1)) {
            Sub108 *ref;
            Sub108 *ref2;
            s32 chk;
            u32 ok;
            s8 prev;

            ref = p->f108;
            if (!(ref != NULL && * (u32 *) ref == p->f10C)) {
                ref = NULL;
            }
            if (ref == NULL) {
                goto Lflags;
            }
            if (!(p->f100 > lbl_8038A5D8)) {
                goto Lflags;
            }
            prev = p->f1BD;
            if (p->f12C > 4) {
                ok = 0;
            } else {
                u8 *e = lbl_8029A8B0 + p->f12C * 0x98;
                if (*(u32 *) (e + 0x10) & 0x100) {
                    ok = 1;
                    goto Lok;
                } else {
                    f32 a5A = (f32) * (s16 *) (e + 0x5A) * lbl_8038A5F0;
                    f32 f5 = (f32) * (s16 *) (e + 0x5C) * lbl_8038A5F0;
                    if (lbl_802A2B60[p->f12C * 7 + 0x122] != 0) {
                        f5 *= lbl_8038A5EC;
                    }
                    p->f94 = p->f94 - (s32) (lbl_8038A5F4 *
                        ((lbl_8038A5F8 * a5A * lbl_80385B00) / lbl_8038A5FC));
                    chk = (s32) (lbl_8038A5F4 * ((lbl_8038A5F8 * f5 * lbl_80385B00) / lbl_8038A5FC));
                    if (chk > 0 && prev == 0) {
                        if (p->f90 > -0x3800) {
                            p->f90 = p->f90 - chk;
                        }
                    } else if (chk < 0) {
                        if (p->f90 < 0x3800) {
                            p->f90 = p->f90 - chk;
                        }
                    }
                    ang10[0] = (s16) p->f90;
                    ang10[1] = (s16) p->f94;
                    ang10[2] = (s16) p->f98;
                    fn_8001295C(mb.mtx, ang10, 0);
                    v28 = lbl_80215B00;
                    fn_800131C4(&v28, &v28, mb.mtx);
                    ok = 0;
                    p->v120.x = v28.x;
                    p->v120.y = v28.y;
                    p->v120.z = v28.z;
                }
            }
Lok:
            if (ok != 0) {
Lflags:
                p->f4 |= 0x60;
                goto L16AC4;
            }
            ref2 = p->f108;
            if (!(ref2 != NULL && * (u32 *) ref2 == p->f10C)) {
                ref2 = NULL;
            }
            {
                u8 *r5 = ref2->f38C;
                if (!(r5 != NULL && * (u32 *) r5 == ref2->f390)) {
                    r5 = NULL;
                }
                if (r5 == NULL || *(s16 *) (lbl_802A2B60 + p->f12C * 0x48 + 0x18) == 0) {
                    p->f4 |= 1;
                    p->f0 = lbl_8038A600;
                    goto L16AC4;
                }
            }
            {
                T5751C *t = (T5751C *) fn_8005751C();
                f32 f1;
                u32 r0;

                f1 = fn_8015ECE4((Vec *) &p->f80);
                if (f1 > t->f8 || fn_8006F280((Vec *) &p->f80, 0) < 0) {
                    r0 = 0;
                } else if (lbl_802A2B60[0x13E] == 4) {
                    if (lbl_8038A604 >= (p->f80 * p->f80 + p->f88 * p->f88)) {
                        r0 = 1;
                    } else if (p->f84 < t->f10) {
                        r0 = 0;
                    } else if (p->f84 < fn_80076554(0, p->f80, p->f88)) {
                        r0 = 0;
                    } else {
                        r0 = 1;
                    }
                } else if (lbl_802A2B60[0x13E] == 0xA) {
                    if (p->f84 < t->f18 || p->f84 < fn_80076554(0, p->f80, p->f88)) {
                        r0 = 0;
                    } else {
                        r0 = 1;
                    }
                } else {
                    if (p->f84 < t->f10 || p->f84 < fn_80076554(0, p->f80, p->f88)) {
                        r0 = 0;
                    } else {
                        r0 = 1;
                    }
                }
                if (r0 == 0) {
                    p->f4 |= 1;
                    p->f0 = lbl_8038A5D8;
                    fn_80043144(p->f12C, p, lbl_8038A600);
                }
            }
        }
L16AC4:
        {
            T5751C *t = (T5751C *) fn_8005751C();

            if (p->f84 >= t->fC) {
                p->f90 = (s32) ((f32) p->f90 - lbl_8038A5F4 * lbl_80385B08);
                if (p->f90 > 0) {
                    p->f1BD = 1;
                } else {
                    p->f1BD = 0;
                }
                if (p->f90 < -0x3800) {
                    p->f90 = -0x3800;
                }
            }
        }
        ang20[0] = (s16) p->f90;
        ang20[1] = (s16) p->f94;
        ang20[2] = (s16) p->f98;
        fn_8001295C(mb.mtx2, ang20, 0);
        v4C = lbl_80215B00;
        fn_800131C4(&v4C, &v4C, mb.mtx2);
        p->v120.x = v4C.x;
        p->v120.y = v4C.y;
        p->v120.z = v4C.z;
        v60.x = lbl_8038A5EC * p->v120.x;
        v60.y = lbl_8038A5EC * p->v120.y;
        v60.z = lbl_8038A5EC * p->v120.z;
        fn_80123F20(&p->f90, &v60);
        {
            f32 rate = p->f110 * lbl_80385B08;
            f32 dx = p->v120.x * rate;
            f32 dy = p->v120.y * rate;
            f32 dz = p->v120.z * rate;

            p->f80 = p->f80 + dx;
            p->f84 = p->f84 + dy;
            p->f88 = p->f88 + dz;
        }
        if (p->f1BC & 1) {
            f32 len;
            f32 rad;
            u32 r0;

            v34.x = p->f80 - p->f1B0;
            v34.y = p->f84 - p->f1B4;
            v34.z = p->f88 - p->f1B8;
            len = fn_8015ECE4(&v34);
            fn_8015E904(&v34, &v34);
            if (len < lbl_8038A608) {
                len = lbl_8038A608;
            }
            rad = fn_80063274(&p->f1B0, &v34, &p->f130, p, 0x10, lbl_8038A5E8, len);
            if (rad > lbl_8038A5D8) {
                f32 dy;
                f32 dz;

                v34.x = p->f138 * rad;
                v34.y = p->f13C * rad;
                v34.z = p->f140 * rad;
                p->f80 = p->f80 + v34.x;
                dy = p->f84 + v34.y;
                p->f84 = dy;
                dz = p->f88 + v34.z;
                p->f88 = dz;
                r0 = 1;
            } else {
                f32 f1;
                f32 f2;
                f32 f3;

                lbl_802DD390.f28 = 0xB;
                lbl_802DD390.f2A = 6;
                lbl_802DD390.f24 = 0x170;
                lbl_802DD390.f0 = (u32) p;
                lbl_802DD390.f4 = p->f1B0;
                lbl_802DD390.f8 = p->f1B4;
                lbl_802DD390.fC = p->f1B8;
                v34.x = p->f80 - lbl_802DD390.f4;
                f1 = p->f80 + v34.x;
                v34.y = p->f84 - lbl_802DD390.f8;
                f2 = p->f84 + v34.y;
                v34.z = p->f88 - lbl_802DD390.fC;
                lbl_802DD390.f14 = f2;
                lbl_802DD390.f10 = f1;
                f3 = p->f88 + v34.z;
                lbl_802DD390.f18 = f3;
                if (fn_80024FD4(&lbl_802DD390, 0x1000) != 0) {
                    r0 = 1;
                } else {
                    f32 ret;
                    s32 cond;

                    v40.x = p->f70;
                    v40.y = p->f74;
                    v40.z = p->f78;
                    len = lbl_8038A60C * (f32) * (s16 *) (lbl_802A3050 + p->f12D * 0x28);
                    ret = fn_80066520(&v40, mb.buf94, 0, 0x7FF);
                    v40.y = ret;
                    cond = (p->f74 - ret) > lbl_8038A610;
                    fn_800CB6B0(buf18, p->f164, p, &v40, *(s16 *) (mb.buf94 + 6), cond, 1, 0,
                                len, lbl_8038A614, p->f74);
                    r0 = 0;
                }
            }
            if (r0 != 0) {
                p->f4 |= 0x60;
            }
            p->f1B0 = p->f80;
            p->f1B4 = p->f84;
            p->f1B8 = p->f88;
        }
        p->f1BC = p->f1BC + 1;
        p->f100 = p->f100 - lbl_80385B08;
        p->f94 = p->f94 + 0x8000;
        p->f90 = p->f90 * -1;
        fn_8008C92C(&p->f80, (f32 *) (p->f170 + 0x10), (f32 *) (p->f170 + 0x28),
                    (f32 *) p->f170, p, 6, 0, p->f100);
        fn_800FE798(p->f12C, p->f94, p->f80, p->f84, p->f88);
        goto tail;
    }
tail:
    if (p->f4 & 1) {
        p->f0 = p->f0 + lbl_80385B08;
        if (p->f0 > lbl_8038A5D4) {
            p->f4 &= ~0x11;
            p->f4 |= 0x40;
        }
    }
}
