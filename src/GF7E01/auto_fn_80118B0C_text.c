#include "types.h"

typedef struct {
    f32 x, y, z;
} Vec;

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
    u32 v[7];
} T7;

typedef struct {
    u32 v[3];
} T3;

typedef struct {
    u8 pad0[0x34];
    s32 f34;
    u8 pad1[0x48];
    f32 f80;
    f32 f84;
    f32 f88;
    u8 pad2[0x34];
    u32 fC0;
    u32 fC4;
    u8 pad3[8];
    f32 fD0;
    f32 fD4;
    f32 fD8;
    f32 fDC;
    u32 fE0;
    s32 fE4;
    f32 fE8;
    f32 fEC;
    f32 fF0;
    f32 fF4;
    f32 fF8;
    u8 fFC;
    u8 pad4;
    s8 fFE;
    u8 pad5;
    f32 f100;
    f32 f104;
    f32 f108;
    f32 f10C;
    f32 f110;
} Obj;

#define SP10 (*(u32 *) (sp + 0x00))
#define SP14 (*(u32 *) (sp + 0x04))
#define SP18 (*(u32 *) (sp + 0x08))
#define SP1C (*(u16 *) (sp + 0x0C))
#define SP28 (*(u32 *) (sp + 0x18))
#define SP2C (*(u32 *) (sp + 0x1C))
#define SP30 (*(u32 *) (sp + 0x20))
#define SP34 (*(u32 *) (sp + 0x24))
#define SP38 (*(u32 *) (sp + 0x28))
#define SP3C (*(u32 *) (sp + 0x2C))
#define SP40 (*(u32 *) (sp + 0x30))
#define SP44 (*(u32 *) (sp + 0x34))
#define SP48 ((u32 *) (sp + 0x38))
#define V60 ((Vec *) (sp + 0x50))
#define L1 ((S1 *) (sp + 0x100))
#define L2 ((S2 *) (sp + 0x160))
#define TA ((T7 *) (sp + 0x60))

extern f32 lbl_80385B08;
extern f32 lbl_8038A5D4;
extern f32 lbl_8038A5D8;
extern f64 lbl_8038A5E0;
extern f32 lbl_8038A5E8;
extern f32 lbl_8038A5F8;
extern f32 lbl_8038A600;
extern f32 lbl_8038A608;
extern f32 lbl_8038A618;
extern f32 lbl_8038A668;
extern f32 lbl_8038A66C;
extern s32 lbl_8038A5C0;
extern u16 lbl_8038A5C4;
extern s32 lbl_8038A5C8;
extern u32 lbl_80386444;
extern s8 lbl_80386448;
extern u8 lbl_80215AB0[];
extern u8 lbl_80215ABC[];
extern u8 lbl_802A3050[];
extern u8 lbl_802B2900[];

extern f32 fn_8015ECE4(Vec *);
extern void fn_8015E904(Vec *, Vec *);
extern f32 fn_8015ECBC(Vec *, Vec *);
extern f32 fn_80063274(f32 *, Vec *, f32 *, Obj *, s32, f32, f32);
extern void fn_8009145C(s32, Vec *, s32, s32, f32);
extern void fn_800CDEF4(s32, s32, s32, Vec *, s32, s32, f32);
extern s32 fn_80025264(S1 *);
extern u32 fn_80065284(Vec *, s16 *, Obj *, s32, f32);
extern void fn_80025960(S1 *, S2 *);
extern void fn_8003CFD0(void *, void *);
extern void fn_800D335C(void *, void *, Obj *, s32, void *, void *, s32, s32, f32);
extern void fn_800D2EF8(void *, void *);
extern void fn_800D32DC(void *, s32, f32, f32);
extern void fn_800D1834(void *, void *, s32);
extern void fn_800D31D8(void *, s32);

void fn_80118B0C(Obj *p) {
    u8 sp[0x180] __attribute__((aligned(16)));
    f32 f31;
    f32 rate;
    f32 t;
    f32 k;
    u32 e0;
    u32 e4;
    u32 idx;
    u8 ok;
    Vec *vp;

    p->fD4 = p->fD4 - p->fDC * (lbl_8038A5E8 * ((lbl_8038A618 * lbl_80385B08) * lbl_80385B08));
    p->f80 = p->f80 + p->fD0;
    p->f84 = p->f84 + p->fD4;
    p->f88 = p->f88 + p->fD8;
    if (p->fFC & 1) {
        V60->x = p->f80 - p->fF0;
        V60->y = p->f84 - p->fF4;
        V60->z = p->f88 - p->fF8;
        f31 = fn_8015ECE4((Vec *) V60);
        fn_8015E904((Vec *) V60, (Vec *) V60);
        if (f31 < lbl_8038A608) {
            f31 = lbl_8038A608;
        }
        rate = fn_80063274(&p->fF0, (Vec *) V60, &p->f100, p, 0xF, lbl_8038A5D4, f31);
        if (rate > lbl_8038A5D8) {
            V60->x = p->f108 * rate;
            V60->y = p->f10C * rate;
            V60->z = p->f110 * rate;
            p->f80 = p->f80 + V60->x;
            p->f84 = p->f84 + V60->y;
            p->f88 = p->f88 + V60->z;
            if (p->f34 < 0) {
                t = lbl_8038A668 * fn_8015ECBC((Vec *) &p->f108, (Vec *) &p->fD0);
                V60->x = p->f108 * t;
                V60->y = p->f10C * t;
                V60->z = p->f110 * t;
                p->fD0 = p->fD0 + V60->x;
                p->fD4 = p->fD4 + V60->y;
                p->fD8 = p->fD8 + V60->z;
                k = lbl_8038A5E8;
                p->fD0 = k * p->fD0;
                p->fD4 = k * p->fD4;
                p->fD8 = k * p->fD8;
                goto L18E6C;
            }
            e0 = p->fE0;
            e4 = p->fE4;
            fn_8009145C(0x8E, (Vec *) &p->f80, 0, 0, lbl_8038A5D4);
            fn_800CDEF4(0, e4, 0, (Vec *) &p->f80, 0, 1, lbl_8038A5D4);
            L1->f0 = (u8 *) p;
            L1->f24 = 0xF70;
            L1->f20 = 1;
            L1->f28 = (s16) e4;
            L1->f2A = (u8) e0;
            L1->f4 = p->f80;
            L1->f8 = p->f84;
            L1->fC = p->f88;
            L1->f10 = (f32) * (s16 *) (lbl_802A3050 + (u16) e4 * 0x28 + 6);
            vp = (Vec *) &L1->f4;
            if (fn_80025264((S1 *) L1) == 0) {
                L1->f2C = -1;
                L1->f5C = NULL;
                fn_80065284(vp, &L1->f2C, p, 0x1FF, L1->f10);
                if (L1->f5C != NULL) {
                    L2->f0 = (u32) L1->f5C;
                    L2->f4 = L1->f58;
                    L2->f8 = L1->v40.x;
                    L2->fC = L1->v40.y;
                    L2->f10 = L1->v40.z;
                    L2->f14 = L1->v34.x;
                    L2->f18 = L1->v34.y;
                    L2->f1C = L1->v34.z;
                    L2->f20 = (u8) L1->f32;
                    fn_80025960((S1 *) L1, (S2 *) L2);
                }
            }
            fn_8003CFD0(lbl_802B2900, p);
            return;
        }
L18E6C:
        p->fF0 = p->f80;
        p->fF4 = p->f84;
        p->fF8 = p->f88;
    }
    p->fFC = p->fFC + 1;
    if (p->f34 < 0) {
        p->fE8 = p->fE8 - lbl_80385B08;
        if (p->fE8 <= lbl_8038A5D8) {
            e0 = p->fE0;
            e4 = p->fE4;
            fn_8009145C(0x81, (Vec *) &p->f80, 0, 0, lbl_8038A5D4);
            fn_800CDEF4(0, e4, 0, (Vec *) &p->f80, 0, 1, lbl_8038A5D4);
            L1->f0 = (u8 *) p;
            L1->f24 = 0xF70;
            L1->f20 = 1;
            L1->f28 = (s16) e4;
            L1->f2A = (u8) e0;
            L1->f4 = p->f80;
            L1->f8 = p->f84;
            L1->fC = p->f88;
            L1->f10 = (f32) * (s16 *) (lbl_802A3050 + (u16) e4 * 0x28 + 6);
            vp = (Vec *) &L1->f4;
            if (fn_80025264((S1 *) L1) == 0) {
                L1->f2C = -1;
                L1->f5C = NULL;
                fn_80065284(vp, &L1->f2C, p, 0x1FF, L1->f10);
                if (L1->f5C != NULL) {
                    L2->f0 = (u32) L1->f5C;
                    L2->f4 = L1->f58;
                    L2->f8 = L1->v40.x;
                    L2->fC = L1->v40.y;
                    L2->f10 = L1->v40.z;
                    L2->f14 = L1->v34.x;
                    L2->f18 = L1->v34.y;
                    L2->f1C = L1->v34.z;
                    L2->f20 = (u8) L1->f32;
                    fn_80025960((S1 *) L1, (S2 *) L2);
                }
            }
            fn_8003CFD0(lbl_802B2900, p);
            return;
        }
    } else {
        ok = 0;
        if (p->fC0 != 0) {
            if (*(u32 *) p->fC0 == p->fC4) {
                ok = 1;
            }
        }
        if (!ok) {
        p->fEC = p->fEC - lbl_80385B08;
        if (p->fEC < lbl_8038A5D8) {
            if (p->fFE == 1) {
                SP18 = lbl_8038A5C0;
                SP1C = lbl_8038A5C4;
                *(T3 *) (sp + 0x38) = *(T3 *) lbl_80215AB0;
                fn_800D335C(sp + 0x10, &p->fC0, p, 0x16A, SP48, sp + 0x08, 0, 1, lbl_8038A5D4);
                SP28 = p->fC0;
                SP2C = p->fC4;
                fn_800D2EF8(sp + 0x18, (u8 *) p + 0x40);
                SP30 = p->fC0;
                SP34 = p->fC4;
                fn_800D32DC(sp + 0x20, 1, lbl_8038A5D8, lbl_8038A5F8);
                if (p->fE4 == 0xA) {
                    *TA = *(T7 *) lbl_80215ABC;
                    if (lbl_80386448 == 0) {
                        lbl_80386444 = 0;
                        lbl_80386448 = 1;
                    }
                    idx = (lbl_80386444 + 1) % 7;
                    lbl_80386444 = idx;
                    SP10 = TA->v[idx];
                    SP38 = p->fC0;
                    SP3C = p->fC4;
                    fn_800D1834(sp + 0x28, sp + 0x00, -1);
                } else {
                    SP14 = lbl_8038A5C8;
                    SP40 = p->fC0;
                    SP44 = p->fC4;
                    fn_800D1834(sp + 0x30, sp + 0x04, -1);
                }
            }
            p->fEC = lbl_8038A600;
        }
        } else {
        p->fEC = p->fEC - lbl_80385B08;
        if (p->fEC < lbl_8038A5D8) {
            if (p->fFE == 1) {
                fn_800D31D8(&p->fC0, 1);
                p->fFE = 0;
            }
            p->fEC = lbl_8038A5D8;
        }
        }
    }
    if (p->f84 < lbl_8038A66C) {
        fn_8003CFD0(lbl_802B2900, p);
    }
}
