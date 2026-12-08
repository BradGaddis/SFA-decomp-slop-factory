#include "types.h"

typedef struct {
    u8 pad[8];
    void *ents;
} Root;

typedef struct {
    s16 f00;
    s16 f02;
    s16 f04;
    s16 f06;
    s16 f08;
    s16 f0A;
    u8 pad0C[2];
    u8 f0E;
    u8 f0F;
    s16 f10;
    s16 f12;
    void *f14;
    void *f18;
    void *f1C;
    u32 f20;
    f32 f24;
    f32 f28;
    f32 f2C;
} Ent;

typedef struct {
    f32 v0;
    f32 v4;
    f32 v8;
    s16 sC;
    s16 sE;
    u8 pad10[2];
    s16 s12;
    u8 pad14[0x28];
    f32 s3C;
} View;

typedef struct {
    f32 m[12];
} Mtx;

typedef struct {
    u8 d[0xD0];
} Frame;

typedef struct {
    u8 pad00[0x10];
    s16 i10[4];
    u8 pad18[8];
    f32 v20[4];
    f32 v30[3];
    u8 pad3C[4];
    Mtx m40;
    u8 pad70[0x10];
    Mtx m80;
    Mtx mB0;
    u8 padE0[0x20];
} Locals;

extern Root *lbl_80385DD0;
extern void (*lbl_80385E40)(void *, s32, void *, f32, f32);
extern u8 *lbl_80385190;
extern s32 lbl_80385194;
extern s16 lbl_80385E2C;
extern u8 *lbl_80385E3C;
extern s16 lbl_80385E68;
extern u8 lbl_802B8C60[];
extern s16 lbl_802BCFE0[];
extern f32 lbl_80385DD4;
extern f32 lbl_80385DD8;
extern f32 lbl_80385DDC;
extern const f32 lbl_80387DE8;
extern const f32 lbl_80387DEC;
extern const f32 lbl_80387DF4;
extern const f32 lbl_80387E14;
extern const f32 lbl_80387E18;
extern const f32 lbl_80387E0C;
extern const f32 lbl_80387E40;
extern const f32 lbl_80387E44;
extern const f32 lbl_80387EE4;
extern const f32 lbl_80387F00;
extern const f64 lbl_80387E50;
extern const f64 lbl_80387E20;
extern const f64 lbl_80387F08;

void fn_80014854(void *);
void fn_8001475C(void *, void *);
void fn_800139B8(void *, void *, s32, void *);
f32 fn_80013408(void *, void *);
void fn_80013454(void *, void *, void *);
void fn_800134B4(void *, void *, void *);
u32 fn_80160E14(s32, u32, void *);
void fn_8016106C(s32, s32);
void fn_80162610(u32);
s32 fn_80068ABC(void *, u32, f32, f32);
f32 fn_80068C7C(void *, u32, f32, f32);
s32 fn_8015F1BC(f32, f32, f32);
f32 fn_80068774(s32, s32, s32, s32);
void fn_8008ABF4(void *, f32, f32, f32, f32);
void fn_8008ABB4(void);
void fn_80016D70(s32, void *, f32);
void fn_80011CCC(void *, void *);
void fn_8015D214(void *);
void fn_800A22B4(u32, f32);
void fn_80177604(void);
void fn_801775E4(void);

void fn_8006F414(u32 arg0, u32 arg1, u32 arg2, f32 farg0) {
    Frame F __attribute__((aligned(16)));
#define Lv20(i) (*(f32 *)(fb + 0x20 + 4 * (i)))
#define Lv30(i) (*(f32 *)(fb + 0x30 + 4 * (i)))
#define Li10(i) (*(s16 *)(fb + 0x10 + 2 * (i)))
#define Lm80f(i) (*(f32 *)(fb + 0x80 + 4 * (i)))
#define Lm40 (fb + 0x40)
#define Lm80 (fb + 0x80)
#define LmB0 (fb + 0xB0)
    Ent *ent;
    u8 *p;
    s32 r16;
    s32 r25;
    s32 r26;
    s32 r27;
    s32 r28;
    s32 r29;
    s32 r30;
    s32 r15;
    s32 r20;
    s32 r21;
    s32 r22;
    s32 idx2;
    f32 f0;
    f32 f1;
    f32 f2;
    f32 f3;
    f32 f30;
    f32 f31;
    f32 f28;
    f32 fv;
    f64 dv;
    u8 *fb;
    s16 sv;
    s16 ang0;
    f32 *pa4;
    View *vw;
    u8 *r8p;
    s32 t;

    (void) arg0;

    if (lbl_80385DD0 == NULL) {
        lbl_80385E40 = NULL;
        return;
    }
    ent = (Ent *) ((u8 *) lbl_80385DD0->ents + (arg1 * 0x30));
    p = (u8 *) ent->f14;
    if (p == NULL) {
        lbl_80385E40 = NULL;
        return;
    }
    r16 = lbl_80385194;
    if (lbl_80385E2C & ent->f08) {
        lbl_80385E40 = NULL;
        return;
    }
    if (fn_80160E14((s32) ent->f00, -1U, (void *)(fb + 0x20)) != 0) {
        f1 = (Lv20(2) * Lv20(2)) + ((Lv20(0) * Lv20(0)) + (Lv20(1) * Lv20(1)));
        if (f1 <= (Lv20(3) * Lv20(3))) {
            if (lbl_80387DEC == f1) {
                dv = lbl_80387E50;
            } else {
                dv = (f64) f1 * __frsqrte(f1);
            }
            r26 = 1;
            Lv20(3) = (f32) ((f64) Lv20(3) + dv);
        } else {
            r26 = 0;
        }
        if (ent->f08 & 8) {
            fn_8016106C((s32) ent->f00, 3);
        }
        f1 = lbl_80385DD4;
        f2 = ent->f24;
        f0 = lbl_80387DE8;
        f30 = f1 * f2;
        if (f2 > f0) {
            f30 += lbl_80385DD8;
        }
        r27 = 0;
        t = ent->f08;
        if (t & 0x20) {
            if (t & 0x40) {
                if (r16 >= 2) {
                    r27 = 1;
                }
            } else if (r16 >= 4) {
                r27 = 3;
            } else if (r16 >= 3) {
                r27 = 1;
            }
        }
        fb = F.d - 0x10;
        pa4 = (f32 *)(fb + 0xA4);
        switch (ent->f04) {
        case 0:
            fn_80014854((void *)LmB0);
            break;
        case 1:
            Li10(0) = 0;
            Li10(1) = ((View *) lbl_80385190)->sE;
            Li10(2) = 0;
            fn_800139B8((void *)LmB0, (void *)(fb + 0x10), ((View *) lbl_80385190)->s12, NULL);
            break;
        case 2:
            Li10(0) = ((View *) lbl_80385190)->sC;
            Li10(1) = ((View *) lbl_80385190)->sE;
            Li10(2) = 0;
            fn_800139B8((void *)LmB0, (void *)(fb + 0x10), ((View *) lbl_80385190)->s12, NULL);
            break;
        case 3:
            Li10(0) = (s16) (((View *) lbl_80385190)->sC >> 1);
            Li10(1) = ((View *) lbl_80385190)->sE;
            Li10(2) = 0;
            fn_800139B8((void *)LmB0, (void *)(fb + 0x10), ((View *) lbl_80385190)->s12, NULL);
            break;
        default:
            fn_8001475C((void *)LmB0, lbl_80385190 + 0x2C);
            break;
        }
        fn_80013408((void *)Lm80, (void *)LmB0);
        fn_80162610((((u32) ent->f08 >> 1U) & 1) ^ 1);
        idx2 = arg1 * 2;
        r30 = 0;
        r15 = 0;
        r22 = 0;
loop_163:
        if (r30 < ent->f12) {
            if (ent->f20 != 0U) {
                r28 = *(s16 *) ((u8 *) ent->f20 + r22);
            } else {
                r28 = ent->f12;
            }
            if ((ent->f1C != NULL) && (fn_80068ABC((u8 *) ent->f1C + r15, arg2, ent->f24, Lv20(3)) == 0)) {
                r30 += r28;
                r15 += 0x10;
                r22 += 2;
                p += r28 * 0xC;
            } else {
                r20 = r30 * 0x30;
                r29 = 0;
                r21 = r30 * 6;
loop_161:
                if (r29 < r28) {
                    if (r30 & r27) {
                        p += 0xC;
                        r30 += 1;
                        r21 += 6;
                        r20 += 0x30;
                    } else if ((lbl_80385E3C != NULL) && (*(u8 *) (lbl_80385E3C + r30) == 0)) {
                        p += 0xC;
                        r30 += 1;
                        r21 += 6;
                        r20 += 0x30;
                    } else {
                        if (arg2 != 0) {
                            fn_80013454((void *)(fb + 0x30), p, (void *) arg2);
                        } else {
                            Lv30(0) = *(f32 *) (p + 0);
                            Lv30(1) = *(f32 *) (p + 4);
                            Lv30(2) = *(f32 *) (p + 8);
                        }
                        if (r26 != 0) {
                            f31 = fn_80068C7C((void *)(fb + 0x30), 0U, Lv20(3), f30);
                        } else {
                            f31 = lbl_80387DEC;
                        }
                        if (f31 >= lbl_80387DEC) {
                            r8p = (u8 *) ent->f18;
                            if (r8p != NULL) {
                                t = ent->f04;
                                if (t != 4) {
                                    if (t < 4) {
                                        if (t != 0) {
                                            if (t < 0) {
                                                goto block_75;
                                            }
                                            if (arg2 == 0) {
                                                Li10(0) = *(s16 *) (r8p + r21);
                                                Li10(1) = 0;
                                                Li10(2) = *(s16 *) (r8p + (r21 + 4));
                                                fn_800139B8((void *)Lm80, (void *)(fb + 0x10), 2, p);
                                                fn_800134B4((void *)Lm80, (void *)LmB0, (void *)Lm80);
                                            } else {
                                                fn_80013408((void *)Lm80, (void *)LmB0);
                                                fn_80013454((void *)(fb + 0x30), p, (void *) arg2);
                                                pa4[0] = Lv30(0);
                                                pa4[1] = Lv30(1);
                                                pa4[2] = Lv30(2);
                                            }
                                        } else {
                                            if (ent->f0A >= 0) {
                                                fn_8001475C((void *)Lm80, (u8 *) lbl_802B8C60 + (*(s16 *) ((u8 *) lbl_802BCFE0 + idx2)) * 0x30 + r20);
                                            } else {
                                                fn_800139B8((void *)Lm80, r8p + r21, 2, p);
                                            }
                                            if (arg2 != 0) {
                                                fn_800134B4((void *)Lm80, (void *)Lm80, (void *) arg2);
                                            }
                                        }
                                    } else if (t != 6) {
                                        if (t < 6) {
                                            if (arg2 == 0) {
                                                Li10(0) = *(s16 *) (r8p + r21);
                                                vw = (View *) lbl_80385190;
                                                f1 = Lv30(0);
                                                f3 = vw->v0;
                                                f2 = vw->v8;
                                                f0 = Lv30(2);
                                                ang0 = fn_8015F1BC(f3 - f1, f2 - f0, f3);
                                                sv = ang0 - vw->sE;
                                                if (sv < -0x4000) {
                                                    sv = -0x4000;
                                                } else if (sv > 0x4000) {
                                                    sv = 0x4000;
                                                }
                                                f3 = vw->s3C;
                                                Li10(1) = (s16) ((f3 * ((f32) sv * f3)) + (f32) vw->sE);
                                                Li10(2) = *(s16 *) ((u8 *) ent->f18 + (r21 + 4));
                                                fn_800139B8((void *)Lm80, (void *)(fb + 0x10), 2, p);
                                            } else {
                                                fn_80013408((void *)Lm80, (void *)LmB0);
                                                fn_80013454((void *)(fb + 0x30), p, (void *) arg2);
                                                pa4[0] = Lv30(0);
                                                pa4[1] = Lv30(1);
                                                pa4[2] = Lv30(2);
                                            }
                                        } else {
                                            goto block_75;
                                        }
                                    } else if (arg2 == 0) {
                                        vw = (View *) lbl_80385190;
                                        Li10(0) = vw->sC;
                                        f1 = Lv30(0);
                                        f3 = vw->v0;
                                        f2 = vw->v8;
                                        f0 = Lv30(2);
                                        ang0 = fn_8015F1BC(f3 - f1, f2 - f0, f3);
                                                sv = ang0 - vw->sE;
                                        if (sv < -0x4000) {
                                            sv = -0x4000;
                                        } else if (sv > 0x4000) {
                                            sv = 0x4000;
                                        }
                                        f3 = vw->s3C;
                                        Li10(2) = 0;
                                        Li10(1) = (s16) ((f3 * ((f32) sv * f3)) + (f32) vw->sE);
                                        fn_800139B8((void *)LmB0, (void *)(fb + 0x10), 4, NULL);
                                        t = (s32) ent->f18;
                                        Li10(0) = *(s16 *) ((u8 *) t + r21);
                                        Li10(1) = 0;
                                        Li10(2) = *(s16 *) ((u8 *) t + (r21 + 4));
                                        fn_800139B8((void *)Lm80, (void *)(fb + 0x10), 2, p);
                                        fn_800134B4((void *)Lm80, (void *)LmB0, (void *)Lm80);
                                    } else {
                                        fn_80013408((void *)Lm80, (void *)LmB0);
                                        fn_80013454((void *)(fb + 0x30), p, (void *) arg2);
                                        pa4[0] = Lv30(0);
                                        pa4[1] = Lv30(1);
                                        pa4[2] = Lv30(2);
                                    }
                                } else {
block_75:
                                    fn_80013408((void *)Lm80, (void *)LmB0);
                                    if (arg2 != 0) {
                                        fn_80013454((void *)(fb + 0x30), p, (void *) arg2);
                                        pa4[0] = Lv30(0);
                                        pa4[1] = Lv30(1);
                                        pa4[2] = Lv30(2);
                                    } else {
                                        pa4[0] = *(f32 *) (p + 0);
                                        pa4[1] = *(f32 *) (p + 4);
                                        pa4[2] = *(f32 *) (p + 8);
                                    }
                                }
                            } else {
                                t = ent->f04;
                                switch (t) {
                                default:
                                    if (arg2 != 0) {
                                        fn_80013454((void *)(fb + 0x30), p, (void *) arg2);
                                        pa4[0] = Lv30(0);
                                        pa4[1] = Lv30(1);
                                        pa4[2] = Lv30(2);
                                    } else {
                                        pa4[0] = *(f32 *) (p + 0);
                                        pa4[1] = *(f32 *) (p + 4);
                                        pa4[2] = *(f32 *) (p + 8);
                                    }
                                    break;
                                case 5:
                                    if (arg2 == 0) {
                                        vw = (View *) lbl_80385190;
                                        Li10(0) = 0;
                                        f1 = Lv30(0);
                                        f3 = vw->v0;
                                        f2 = vw->v8;
                                        f0 = Lv30(2);
                                        ang0 = fn_8015F1BC(f3 - f1, f2 - f0, f3);
                                                sv = ang0 - vw->sE;
                                        if (sv < -0x4000) {
                                            sv = -0x4000;
                                        } else if (sv > 0x4000) {
                                            sv = 0x4000;
                                        }
                                        f3 = vw->s3C;
                                        Li10(2) = 0;
                                        Li10(1) = (s16) ((f3 * ((f32) sv * f3)) + (f32) vw->sE);
                                        fn_800139B8((void *)Lm80, (void *)(fb + 0x10), 2, p);
                                    } else {
                                        fn_80013408((void *)Lm80, (void *)LmB0);
                                        fn_80013454((void *)(fb + 0x30), p, (void *) arg2);
                                        pa4[0] = Lv30(0);
                                        pa4[1] = Lv30(1);
                                        pa4[2] = Lv30(2);
                                    }
                                    break;
                                case 6:
                                    if (arg2 == 0) {
                                        vw = (View *) lbl_80385190;
                                        Li10(0) = vw->sC;
                                        f1 = Lv30(0);
                                        f3 = vw->v0;
                                        f2 = vw->v8;
                                        f0 = Lv30(2);
                                        ang0 = fn_8015F1BC(f3 - f1, f2 - f0, f3);
                                                sv = ang0 - vw->sE;
                                        if (sv < -0x4000) {
                                            sv = -0x4000;
                                        } else if (sv > 0x4000) {
                                            sv = 0x4000;
                                        }
                                        f3 = vw->s3C;
                                        Li10(2) = 0;
                                        Li10(1) = (s16) ((f3 * ((f32) sv * f3)) + (f32) vw->sE);
                                        fn_800139B8((void *)Lm80, (void *)(fb + 0x10), 4, p);
                                    } else {
                                        fn_80013408((void *)Lm80, (void *)LmB0);
                                        fn_80013454((void *)(fb + 0x30), p, (void *) arg2);
                                        pa4[0] = Lv30(0);
                                        pa4[1] = Lv30(1);
                                        pa4[2] = Lv30(2);
                                    }
                                    break;
                                }
                            }
                            if (r26 == 0) {
                                fn_80013454((void *)(fb + 0x30), (void *)(fb + 0x20), (void *)Lm80);
                                f31 = fn_80068C7C((void *)(fb + 0x30), 0U, Lv20(3), f30);
                            }
                            f0 = lbl_80387DEC;
                            f2 = ent->f2C;
                            if (f30 <= f0) {
                                if (f2 <= f0) {
                                    f0 = lbl_80387DE8;
                                } else {
                                    if (lbl_80385DD4 > f0) {
                                        f2 = f2 * __fres(lbl_80385DD4);
                                    } else {
                                        f2 = f2 * lbl_80387E40;
                                    }
                                    if (f31 < f2) {
                                        f0 = lbl_80387DEC;
                                    } else if (f31 < (lbl_80387DF4 + f2)) {
                                        f0 = lbl_80387E44 * (f31 - f2);
                                    } else {
                                        f0 = lbl_80387DE8;
                                    }
                                }
                            } else if (f2 <= f0) {
                                if (f31 < f0) {
                                } else if (f31 >= lbl_80387DE8) {
                                } else if (f31 >= lbl_80387E14) {
                                    f0 = lbl_80387E18 * (lbl_80387DE8 - f31);
                                } else {
                                    f0 = lbl_80387DE8;
                                }
                            } else if (f31 <= f2) {
                            } else if (f31 >= lbl_80387DE8) {
                            } else if (f31 < (lbl_80387DF4 + f2)) {
                                f0 = lbl_80387E44 * (f31 - f2);
                            } else if (f31 >= lbl_80387E14) {
                                f0 = lbl_80387E0C * (lbl_80387DE8 - f31);
                            } else {
                                f0 = lbl_80387DE8;
                            }
                            fv = fn_80068774((s32) (s8) ent->f0E, (s32) (s8) ent->f0F, (s32) ent->f10, r30);
                            f28 = farg0 * f0 * fv;
                            r25 = 0;
                            if (lbl_80385E3C != NULL) {
                                t = (s32) * (lbl_80385E3C + r30);
                                if (t > 0x80U) {
                                    fn_8008ABF4((void *)(fb + 0x80 + 0x24), lbl_80387DE8, lbl_80387DE8, lbl_80387DE8, lbl_80387F00);
                                    r25 = 1;
                                } else {
                                    f28 *= (f32) t * lbl_80387E40;
                                }
                            }
                            if (f28 > lbl_80387EE4) {
                                if (lbl_80385E40 != NULL) {
                                    lbl_80385E40(ent, r30, (void *)Lm80, f31, f28);
                                } else {
                                    f1 = ent->f28;
                                    if ((f1 > lbl_80387DEC) && (f31 >= f1)) {
                                        fn_80016D70((s32) ent->f02, (void *)Lm80, f28);
                                    } else if ((ent->f08 & 1) || (f31 >= lbl_80385DDC) || (lbl_80385E68 == 0)) {
                                        fn_80016D70((s32) ent->f00, (void *)Lm80, f28);
                                    } else {
                                        t = ent->f00;
                                        fn_80011CCC((void *)Lm40, (void *)Lm80);
                                        fn_8015D214((void *)Lm40);
                                        fn_800A22B4((u32) t, f28);
                                    }
                                }
                            }
                            if (r25 != 0) {
                                fn_8008ABB4();
                            }
                        }
                        p += 0xC;
                        r30 += 1;
                        r21 += 6;
                        r20 += 0x30;
                    }
                    r29 += 1;
                    goto loop_161;
                }
                r15 += 0x10;
                r22 += 2;
            }
            goto loop_163;
        }
        if (!(ent->f08 & 0x10)) {
            fn_80177604();
            fn_801775E4();
        }
        lbl_80385E40 = NULL;
    }
}
