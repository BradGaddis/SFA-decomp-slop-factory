#include "types.h"

typedef struct {
    f32 x, y, z;
} Vec;

typedef struct {
    u8 pad00[0x34];
    s32 f34;
    u8 pad38[0x48];
    f32 f80, f84, f88;
    u8 pad8C[0x10];
    f32 f9C, fA0, fA4;
    u8 padA8[0x18];
    f32 fC0, fC4, fC8;
    s16 fCC, fCE;
    f32 fD0;
    u8 padD4[0xC];
    u8 fE0[0x40];
    u32 *f120;
    u32 f124;
} Obj;

extern u8 lbl_802B2900[];
extern f32 lbl_80385B08;
extern u8 *lbl_80387118;
extern const f32 lbl_8038711C;
extern const f32 lbl_80387120;
extern const f32 lbl_8038712C;
extern const f32 lbl_80387138;
extern const f32 lbl_8038713C;
extern const f32 lbl_80387140;
extern const f32 lbl_80387144;
extern const f32 lbl_80387148;
extern const f32 lbl_8038714C;
extern const f32 lbl_80387150;
extern const f32 lbl_80387154;
extern const f32 lbl_80387158;
extern const f32 lbl_8038715C;
extern const f64 lbl_80387160;
extern const f64 lbl_80387168;
extern const f32 lbl_80387170;
extern const f32 lbl_80387174;
extern const f32 lbl_80387178;

extern f32 fn_80020510(void *a, void *b);
extern void fn_8015E8DC(Vec *out, const Vec *v, f32 scale);
extern f32 fn_80061F84(void *a, void *b, void *c, s32 d, s32 e, f32 f, f32 g);
extern f32 fn_8015ECBC(void *a, void *b);
extern void fn_8015E874(Vec *out, Vec *a, Vec *b);
extern void fn_8015D1C4(void);
extern void fn_8015D974(void *p);
extern void fn_8015D2A4(s32 v);
extern void fn_8015D25C(void *p);
extern f64 fn_801FFD40(f64 a, f64 b);
extern f32 fn_8015EFD0(s32 v);
extern void fn_800D335C(void *out, const void *tag, void *a, u32 line, u32 b, u32 c,
                        u32 d, u32 e, f32 f);
extern void fn_800D2EF8(void *out, void *v);
extern void fn_800D32DC(void *out, u32 mode, f32 a, f32 b);
extern void fn_800D1680(void *out, u32 a, f32 f);
extern void fn_800D1834(void *out, void *p, s32 n);
extern void fn_80027C58(u32 a, void *b, u32 c, u32 d, u32 e);
extern void fn_8003CFD0(void *a, void *b);

void fn_80029AD0(Obj *p) {
    u32 sp38[2];
    u32 sp30[2];
    u32 sp28[2];
    u32 sp20[2];
    u32 sp18[2];
    u32 sp10[2];
    Vec v50 __attribute__((aligned(16)));
    Vec v40 __attribute__((aligned(16)));
    f32 sp60[14] __attribute__((aligned(16)));
    f32 f28;
    f32 f29;
    f32 f30;
    f32 f31;
    f32 f1;
    f32 f2;
    u32 r4;

    if (p->f34 == 1) {
        p->fCE = p->fCE + 1;
        if (p->fCE >= 2) {
            p->f34 = p->f34 + 1;
        }
    }
    if (p->f34 > 1) {
        f31 = p->f80;
        f30 = p->f84;
        f29 = p->f88;
        p->fC4 = p->fC4 - lbl_80387138 * lbl_80385B08 * lbl_80385B08;
        p->f80 = p->f80 + p->fC0;
        p->f84 = p->f84 + p->fC4;
        p->f88 = p->f88 + p->fC8;
        f28 = fn_80020510(&v50, &p->fC0);
        if (f28 >= lbl_8038713C) {
            fn_8015E8DC(&v40, &v50, lbl_80387140);
            v40.x = v40.x + f31;
            v40.y = v40.y + f30;
            v40.z = v40.z + f29;
            f1 = fn_80061F84(&v40, &v50, sp60, 0, 1, lbl_80387144, lbl_80387144 + f28);
        } else {
            f1 = lbl_80387148;
        }
        if (f1 > lbl_8038711C) {
            p->f80 = sp60[5];
            p->f84 = sp60[6];
            p->f88 = sp60[7];
            f2 = f28;
            if (f28 > lbl_80387120) {
                f2 = lbl_80387120;
            }
            fn_8015E8DC(&v50, &v50, -f2);
            p->f80 = p->f80 + v50.x;
            p->f84 = p->f84 + v50.y;
            p->f88 = p->f88 + v50.z;
            f2 = fn_8015ECBC((Vec *) &sp60[2], &p->fC0);
            fn_8015E8DC(&v50, (Vec *) &sp60[2], lbl_8038714C * f2);
            fn_8015E874((Vec *) &p->fC0, (Vec *) &p->fC0, &v50);
            fn_8015E8DC((Vec *) &p->fC0, (Vec *) &p->fC0, lbl_80387150);
        }
        fn_8015D1C4();
        fn_8015D974(p->fE0);
        fn_8015D2A4((s32) (lbl_80387154 * (f28 * lbl_80385B08)));
        fn_8015D25C(p->fE0);
    }
    if (p->fD0 < lbl_80387158) {
        r4 = 0;
        if (p->f120 != 0 && *p->f120 == p->f124) {
            r4 = 1;
        }
        if ((u8) r4 == 0) {
            fn_800D335C(sp38, &p->f120, p, 0x186, 0, 0, 0, 1, lbl_8038712C);
            sp30[0] = (u32) p->f120;
            sp30[1] = p->f124;
            fn_800D2EF8(sp30, &p->f80);
            sp28[0] = (u32) p->f120;
            sp28[1] = p->f124;
            fn_800D1680(sp28, 1, lbl_8038715C);
            sp20[0] = (u32) p->f120;
            sp20[1] = p->f124;
            fn_800D32DC(sp20, 1, lbl_8038711C, lbl_8038711C);
        }
        f28 = (f32) fn_801FFD40(lbl_80387160, lbl_80387168);
        f2 = (f32) fn_801FFD40(lbl_80387158 - p->fD0, lbl_80387168);
        f2 = fn_8015EFD0((s32) (lbl_80387170 * ((lbl_80387174 * f2) / f28)));
        sp10[1] = (u32) lbl_80387118;
        ((u8 *) &sp10[1])[3] = (u8) (s32) (lbl_80387178 * ((lbl_8038712C - f2) * lbl_80387150));
        sp10[0] = sp10[1];
        sp18[0] = (u32) p->f120;
        sp18[1] = p->f124;
        fn_800D1834(sp18, sp10, 1);
    }
    p->fD0 = p->fD0 - lbl_80385B08;
    if (p->fD0 <= lbl_8038711C) {
        fn_80027C58(0, &p->f80, 0xC, 0, (u16) p->fCC);
        fn_8003CFD0(lbl_802B2900, p);
    }
}
