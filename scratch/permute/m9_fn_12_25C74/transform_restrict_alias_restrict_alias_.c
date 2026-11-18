#include "types.h"

typedef struct { u32 a; u32 b; } Pair;
typedef struct { s16 a; s16 b; u16 c; } Rot3;
typedef struct {
    u8 pad_000[0x16C];
    void *f16C;
    void *f170;
    void *f174;
    void *f178;
    void *f17C;
    void *f180;
    void *f184;
    void *f188;
    void *f18C;
    void *f190;
    void *f194;
} Head;

extern u8 lbl_802A2B60;
extern u8 lbl_12_data_D68;
typedef struct { u8 pad[0x174]; u8 f174; } W34;
extern W34 lbl_80230734;
extern Pair lbl_80386170;
extern u8 lbl_802B2900;
extern f32 lbl_12_bss_2D4[3];
extern u32 lbl_80385AFC;
extern Rot3 lbl_12_rodata_CF8;
extern f32 lbl_12_rodata_D4C[1];
extern const f32 lbl_12_rodata_D54[1];
extern f32 lbl_12_rodata_D58;
extern const f64 lbl_12_rodata_D60;
extern const f64 lbl_12_rodata_D68;
extern f32 lbl_12_rodata_D74;
extern f32 lbl_12_rodata_D80;
extern f32 lbl_12_rodata_D9C;
extern f32 lbl_12_rodata_DA0;
extern f32 lbl_12_rodata_DA4;
extern f32 lbl_12_rodata_DC0;
extern f32 lbl_12_rodata_E44;
extern f32 lbl_12_rodata_E4C[1];
extern f32 lbl_12_rodata_E8C;
extern f32 lbl_12_rodata_E94;
extern u8 lbl_12_rodata_EC0;
extern f32 lbl_12_rodata_EC4;
extern f32 lbl_12_rodata_ECC;
extern f32 lbl_12_rodata_EBC;

extern void fn_12_23460();
extern void fn_12_23464();
extern void fn_12_23468();

extern void fn_800940CC(void *, void *, void *);
extern void fn_80094654(void *, f32);
extern void fn_8001475C(void *, void *);
extern void fn_800134B4(void *, void *, void *);
extern void fn_800135E8(void *, void *, s32, s32);
extern void fn_80013454(void *, void *, void *);
extern void fn_80014E84(void *, void *, s32, void *);
extern void fn_800D335C(void *, void *, void *, s32, void *, void *, s32, s32, f32);
extern void fn_800D2EF8(void *, void *);
extern void fn_800D32DC(void *, s32, f32, f32);
extern void fn_800D24DC(void *);
extern void fn_800D245C(void *);
extern void fn_800D2E78(void *, void *);
extern void fn_800D21CC(void *, s32);
extern void fn_800E8808(void *);
extern u8 *fn_8003D1D4(void *, void *, s32, s32);
extern void fn_800131C4(void *, void *, void *);
extern void fn_800139B8(void *, void *, s32, void *);
extern void fn_80011CCC(void *, void *);
extern void fn_8001F670(void *, s32);
extern s16 fn_8015F1BC(f32, f32);
extern s16 fn_80091E9C(s32, s32, s32, s32, f32, f32);
extern s16 fn_80091020(s32, f32);
extern s32 fn_80015AFC(s32);
extern void fn_800969D0(s32, void *);
extern void fn_8003CFD0(void *, void *);
extern void fn_8001FDE0(void *);
extern void fn_8008A6F4(void *, f32);

#define F32o(b, o) (*(f32 *) ((u8 *) (b) + (o)))
#define S16o(b, o) (*(s16 *) ((u8 *) (b) + (o)))
#define U16o(b, o) (*(u16 *) ((u8 *) (b) + (o)))
#define U32o(b, o) (*(u32 *) ((u8 *) (b) + (o)))
#define U8o(b, o) (*(u8 *) ((u8 *) (b) + (o)))
#define S8o(b, o) (*(s8 *) ((u8 *) (b) + (o)))
#define PP(b, o) (*(void **) ((u8 *) (b) + (o)))

void fn_12_25C74(u8 * __restrict p) {
    u8 *self = p;
    Head *hp = (Head *) self;
    f32 __attribute__((aligned(16))) vv[3];
    f32 ww[3];
    s16 ss[3];
    Pair m98, m90, m88, m78, m70, m68, m58, m50, m48, m18, m20, m28, m30;
    Rot3 rot;
    Rot3 r08;
    u8 *q;
    u8 *tbl;
    u8 *o;
    s32 i;
    u8 flag;
    f32 xx;
    f64 d;
    u32 bufA[2], bufB[2], bufC[2], bufD[2], bufE[2], bufF[2];
    void *keep;

    keep = 0;
    (void) keep;
    q = (u8 *) PP(self, 0x10);
    tbl = &lbl_12_data_D68;
    if ((U16o(&lbl_802A2B60, 0x14A) & 0x100) == 0) {
        o = (u8 *) PP(self, 0x194);
        PP(self, 0x194) = PP(self, 0x190);
        PP(self, 0x190) = PP(self, 0x18C);
        PP(self, 0x18C) = PP(self, 0x188);
        PP(self, 0x188) = PP(self, 0x184);
        PP(self, 0x184) = PP(self, 0x180);
        PP(self, 0x180) = PP(self, 0x17C);
        PP(self, 0x17C) = PP(self, 0x178);
        PP(self, 0x178) = PP(self, 0x174);
        PP(self, 0x174) = PP(self, 0x16C);
        PP(self, 0x16C) = o;
        if (hp->f16C != 0) {
            U32o(hp->f16C, 0x2D8) = (u32) &hp->f16C;
        }
        if (hp->f174 != 0) {
            U32o(hp->f174, 0x2D8) = (u32) &hp->f174;
        }
        if (hp->f178 != 0) {
            U32o(hp->f178, 0x2D8) = (u32) &hp->f178;
        }
        if (hp->f17C != 0) {
            U32o(hp->f17C, 0x2D8) = (u32) &hp->f17C;
        }
        if (hp->f180 != 0) {
            U32o(hp->f180, 0x2D8) = (u32) &hp->f180;
        }
        if (hp->f184 != 0) {
            U32o(hp->f184, 0x2D8) = (u32) &hp->f184;
        }
        if (hp->f188 != 0) {
            U32o(hp->f188, 0x2D8) = (u32) &hp->f188;
        }
        if (hp->f18C != 0) {
            U32o(hp->f18C, 0x2D8) = (u32) &hp->f18C;
        }
        if (hp->f190 != 0) {
            U32o(hp->f190, 0x2D8) = (u32) &hp->f190;
        }
        if (hp->f194 != 0) {
            U32o(hp->f194, 0x2D8) = (u32) &hp->f194;
        }

        if (S16o(self, 0x198) < 9) {
            S16o(self, 0x198) = (s16) (S16o(self, 0x198) + 1);
        }
        if (PP(self, 0x16C) != 0) {
            fn_800940CC((u8 *) PP(self, 0x16C) + 0x38, self + 0x144, &lbl_80230734.f174);
            fn_80094654(self + 0x144, lbl_12_rodata_D54[0]);
        }
        F32o(self, 0x100) = F32o(q, 0x118);
        F32o(self, 0x104) = F32o(q, 0x11C);
        F32o(self, 0x108) = F32o(q, 0x120);
        S16o(self, 0x10C) = S16o(q, 0x130);
        S16o(self, 0x10E) = S16o(q, 0x132);
        S16o(self, 0x110) = S16o(q, 0x134);
        fn_8001475C(self + 0x114, q + 0x144);
        for (i = 0; i < 0xE; i++) {
            fn_800134B4((u8 *) hp->f170 + i * 0x30 + 0x38,
                        (u8 *) hp->f16C + i * 0x30 + 0x38, self + 0x114);
        }
        ss[0] = 0;
        ss[1] = 0;
        ss[2] = 0;
        fn_800135E8((u8 *) PP(self, 0x170) + 0x278, ss, 0, 0);
        fn_80013454(vv, tbl + 0xB0, (u8 *) PP(self, 0x170) + 0x278);
        F32o(self, 0x80) = vv[0];
        F32o(self, 0x84) = vv[1];
        F32o(self, 0x88) = vv[2];
        U32o(self, 0x90) = (u32) ss[0];
        U32o(self, 0x94) = (u32) ss[1];
        U32o(self, 0x98) = (u32) ss[2];
        fn_80014E84(self + 0x40, ss, 0, vv);
        switch (S16o(self, 0x19A)) {
        case 0:
            S16o(self, 0x1D2) = 1;
            break;
        case 1:
            S16o(self, 0x1D2) = 1;
            if (S16o(self, 0x19C) != 0) {
                fn_800D335C(&bufA, &lbl_80386170, q, 0x26E, 0, 0, 0, 1, lbl_12_rodata_D58);
                m98 = lbl_80386170;
                fn_800D2EF8(&m98, q + 0x40);
                m90 = lbl_80386170;
                fn_800D32DC(&m90, 0, lbl_12_rodata_D54[0], lbl_12_rodata_D4C[0]);
                m88 = lbl_80386170;
                fn_800D24DC(&m88);
            }
            if (S8o(self, 0x165) != 0) {
                S16o(self, 0x19A) = 2;
                S16o(self, 0x19C) = 1;
            }
            break;
        case 2:
            S16o(self, 0x1D2) = 0;
            break;
        case 7:
            S16o(self, 0x1D2) = 1;
            if (S16o(self, 0x19C) != 0) {
                fn_800D335C(&bufB, &lbl_80386170, q, 0x26F, 0, 0, 0, 1, lbl_12_rodata_DA0);
                m78 = lbl_80386170;
                fn_800D2EF8(&m78, q + 0x40);
                m70 = lbl_80386170;
                fn_800D32DC(&m70, 0, lbl_12_rodata_D4C[0], lbl_12_rodata_D4C[0]);
                m68 = lbl_80386170;
                fn_800D24DC(&m68);
            }
            if (S8o(self, 0x165) != 0) {
                S16o(self, 0x19A) = 0;
                S16o(self, 0x19C) = 1;
            }
            break;
        case 3:
            S16o(self, 0x1D2) = 1;
            if (S16o(self, 0x14A) == 4) {
                S16o(self, 0x19A) = 2;
                S16o(self, 0x19C) = 1;
            }
            break;
        case 4:
            S16o(self, 0x1D2) = 0;
            if (S16o(self, 0x14A) == 7) {
                o = (u8 *) U32o(self, 0x1A0);
                if ((s32) o <= 0) {
                    fn_80013454(vv, tbl + 0x200, (u8 *) PP(self, 0x170) + 0x248);
                    fn_800131C4(ww, tbl + 0x20C, (u8 *) PP(self, 0x170) + 0x248);
                    o = fn_8003D1D4(&lbl_802B2900, self, -1, 0x400);
                    if (o != 0) {
                        S16o(o, 0x0E) = 0x110;
                        U32o(o, 0x1C) = (u32) &lbl_12_rodata_EC0;
                        U32o(o, 0x20) = (u32) &fn_12_23468;
                        U16o(o, 0x06) = (u16) (U16o(o, 0x06) | 1);
                        U32o(o, 0x2C) = (u32) &fn_12_23464;
                        U32o(o, 0x28) = (u32) &fn_12_23460;
                        U32o(o, 0x108) = 0xB400;
                        F32o(o, 0x10C) = lbl_12_rodata_D54[0];
                        F32o(o, 0xC0) = vv[0];
                        F32o(o, 0xC4) = vv[1];
                        F32o(o, 0xC8) = vv[2];
                        F32o(o, 0xCC) = ww[0] * lbl_12_rodata_E4C[0];
                        F32o(o, 0xD0) = ww[1] * lbl_12_rodata_E4C[0];
                        F32o(o, 0xD4) = ww[2] * lbl_12_rodata_E4C[0];
                        r08.a = 0;
                        r08.b = 0;
                        r08.c = 0;
                        fn_800139B8(o + 0xD8, &r08, 0, o + 0xC0);
                        F32o(o, 0x80) = F32o(o, 0xC0);
                        F32o(o, 0x84) = F32o(o, 0xC4);
                        F32o(o, 0x88) = F32o(o, 0xC8);
                        U32o(o, 0x90) = (u32) r08.a;
                        U32o(o, 0x94) = (u32) r08.b;
                        U32o(o, 0x98) = (u32) r08.c;
                        fn_80011CCC(o + 0x40, o + 0xD8);
                        fn_800D335C(&bufC, &lbl_80386170, o, 0x272, 0, 0, 0, 1, lbl_12_rodata_EC4);
                        m18 = lbl_80386170;
                        fn_800D2EF8(&m18, o + 0x40);
                        m20 = lbl_80386170;
                        fn_800D245C(&m20);
                        m28 = lbl_80386170;
                        fn_800E8808(&m28);
                    }
                    flag = 0;
                    if ((PP(self, 0x1D8) != 0) && (U32o(PP(self, 0x1D8), 0) == U32o(self, 0x1DC))) {
                        flag = 1;
                    }
                    if (!flag) {
                        fn_800D335C(&bufD, self + 0x1D8, self, 0xF3, tbl + 0x200, 0, 0, 1, lbl_12_rodata_D9C);
                        m58.a = U32o(self, 0x1D8);
                        m58.b = U32o(self, 0x1DC);
                        fn_800D2E78(&m58, (u8 *) PP(self, 0x170) + 0x248);
                        m50.a = U32o(self, 0x1D8);
                        m50.b = U32o(self, 0x1DC);
                        fn_800D245C(&m50);
                    }
                    m48.a = U32o(self, 0x1D8);
                    m48.b = U32o(self, 0x1DC);
                    fn_800D32DC(&m48, 0, lbl_12_rodata_ECC, lbl_12_rodata_D74);
                    U32o(self, 0x1A0) = 0x400;
                } else {
                    U32o(self, 0x1A0) = (u32) o - lbl_80385AFC;
                }
            }
            if (S16o(self, 0x14A) == 4) {
                S16o(self, 0x19A) = 2;
                S16o(self, 0x19C) = 1;
            }
            break;
        case 5:
            S16o(self, 0x1D2) = 0;
            break;
        case 6:
            S16o(self, 0x1D2) = 0;
            if (S8o(self, 0x165) != 0) {
                S16o(self, 0x19A) = 2;
                S16o(self, 0x19C) = 1;
            }
            break;
        case 8:
            S16o(self, 0x1D2) = 1;
            break;
        case 9:
            S16o(self, 0x1D2) = 1;
            if (fn_80015AFC(0) < 0x14) {
                o = (u8 *) ((fn_80015AFC(0) * 0xE) >> 8);
                fn_800D335C(&bufF, 0, 0, 0x234,
                            (u8 *) PP(self, 0x170) + ((s32) o * 0x30 + 0x5C), 0, 0, 1,
                            lbl_12_rodata_DC0 * (f32) fn_80015AFC(0) + lbl_12_rodata_D80);
            }
            break;
        }
        if (U32o(self, 0x1AC) != 0) {
            S16o(self, 0x1D2) = 1;
        }
        if (S16o(self, 0x1D2) == 0) {
            S16o(self, 0xC8) = 0x4820;
            U16o(self, 0x06) = (u16) (U16o(self, 0x06) | 2);
        } else {
            S16o(self, 0xC8) = 0;
            U16o(self, 0x06) = (u16) (U16o(self, 0x06) & 0xFFFD);
        }
        if (S16o(self, 0xDE) > 0) {
            fn_80013454(vv, tbl + 0x200, (u8 *) PP(self, 0x170) + 0x248);
            fn_8008A6F4(vv, lbl_12_rodata_E44);
        }
        if (S16o(self, 0x19A) == 3) {
            s16 *tab = (s16 *) (tbl + 0x224);
            s32 ix = S16o(self, 0x19E) * 4;
            f32 f = F32o(self, 0x15C);
            if (((f > (f32) tab[ix]) && (f < (f32) tab[ix + 1])) ||
                ((f > (f32) tab[ix + 2]) && (f < (f32) tab[ix + 3]))) {
                vv[0] = lbl_12_bss_2D4[0] - F32o(self, 0x80);
                vv[1] = lbl_12_bss_2D4[1] - F32o(self, 0x84);
                vv[2] = lbl_12_bss_2D4[2] - F32o(self, 0x88);
                if ((vv[0] * vv[0]) + (vv[1] * vv[1]) < lbl_12_rodata_E8C) {
                    fn_8001F670(PP(self, 0x10), 0xA0);
                    rot = lbl_12_rodata_CF8;
                    xx = (vv[0] * vv[0]) + (vv[2] * vv[2]);
                    if (xx == lbl_12_rodata_D58) {
                        d = lbl_12_rodata_D68;
                    } else {
                        d = (f64) xx * __frsqrte((f64) xx);
                    }
                    rot.a = (s16) (-fn_8015F1BC(-vv[1], (f32) d));
                    rot.b = fn_8015F1BC(-vv[0], -vv[2]);
                    fn_800D335C(&bufE, &lbl_80386170, 0, 0x140, lbl_12_bss_2D4, &rot, 4, 1,
                                lbl_12_rodata_E94);
                    m30 = lbl_80386170;
                    fn_800D21CC(&m30, 0);
                }
            }
        }
        if ((S16o(self, 0x19A) == 4) && (S16o(self, 0x14A) == 7)) {
            if (S16o(self, 0x1D4) < 0) {
                S16o(self, 0x1D4) = fn_80091E9C(0x1D, 0, 0, 0, lbl_12_rodata_D54[0], lbl_12_rodata_D58);
            }
        } else {
            S16o(self, 0x1D4) = fn_80091020(S16o(self, 0x1D4), lbl_12_rodata_DA4);
        }
        S16o(self, 0x19C) = 0;
        o = (u8 *) U32o(self, 0x1A8);
        if ((s32) o > 0) {
            U32o(self, 0x1A8) = (u32) o - lbl_80385AFC;
            if ((s32) U32o(self, 0x1A8) <= 0) {
                U32o(self, 0x1A8) = 0;
            }
        }
        U32o(self, 0x1A4) = U32o(self, 0x1A4) + lbl_80385AFC;
        fn_8001FDE0(self);
        if (S16o(q, 0x174) == 0xD) {
            for (i = 0; i < 0xE; i++) {
                if (fn_80015AFC(0) < 0x40) {
                    fn_800969D0(0x18, (u8 *) PP(self, 0x170) + (i * 0x30 + 0x5C));
                }
            }
            fn_8003CFD0(&lbl_802B2900, self);
        }
    }
}
