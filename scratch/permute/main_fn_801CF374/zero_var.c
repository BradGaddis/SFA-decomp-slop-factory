#include "types.h"

typedef struct {
    u32 u0;
    u32 u1;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
} Buf;

typedef struct {
    u32 u0;
    u32 u1;
    u32 u2;
    s32 fC;
} Buf2;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    u8 pad0[4];
    u64 d10;
    u64 d18;
    s32 f20;
    u8 pad1[8];
    s32 f2c;
    s32 f30;
} Mgr;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    u8 pad0[4];
    u64 d18;
    u64 d20;
    s32 f28;
    s32 f2c;
} Dest;

typedef struct {
    u8 pad0[0x08];
    s32 f08;
    u8 pad1[0x918];
    s32 f924;
    s32 f928;
    u8 pad2[4];
    s32 f930;
    s32 f934;
    u8 pad3[0x124];
    s32 fa5c;
    u8 pad4[0x418];
    u64 de78;
    u64 de80;
    u8 pad5[0x10EC];
    Mgr *f1f74;
    u32 f1f78;
    s32 f1f7c;
    s32 f1f80;
    s32 f1f84;
    s32 f1f88;
    u8 pad6[0x153C];
    u32 f34c8;
} Game;

extern void fn_801B209C(s32 id, Buf *out, s32 idx);
extern void fn_801B2148(s32 id, Buf2 *out);
extern s32 fn_801CCA08(Game *g, s32 v);
extern void fn_801CCA18(Game *g, s32 v, s32 on);
extern s32 fn_801CCB4C(Game *g, s32 v);
extern s32 fn_801D946C(Game *g, s32 v);
extern s32 fn_801DB178(Game *g, s32 v);
extern void fn_801D950C(Game *g, s32 v, s32 on);

void fn_801CF374(Game *g)
{
    Buf b1;
    Buf2 b2;
    Buf b3;
    s32 i;
    s32 maxB;
    s32 maxA;
    s32 id;
    Mgr *mgr;
    Dest *dest;
    s32 v;
    s32 lim;
    s32 a;
    s32 b;
    s32 c;
    u32 t;

    { s32 zero = 0; maxA = zero; maxB = zero; i = zero; }
    mgr = g->f1f74;
    id = mgr->f0;
    for (i = 0; i < 3; i++) {
        fn_801B209C(id, &b1, i);
        maxA = (maxA > b1.f8) ? maxA : b1.f8;
        maxB = (maxB > b1.fC) ? maxB : b1.fC;
    }
    mgr->f8 = maxA;
    mgr->f4 = maxB;

    a = fn_801CCA08(g, g->f1f84);
    b = fn_801CCA08(g, g->f1f80);
    c = fn_801CCA08(g, g->f1f88);
    if ((a | b | c) != 1) {
        if (fn_801CCA08(g, g->f1f7c) == 1) {
            v = g->f08;
            dest = (Dest *)((u8 *)g + g->f1f7c * 0x74);
            lim = g->fa5c;
            if (v <= 0) {
                v = *(s32 *)((u8 *)dest + 0x1324);
            }
            if (v <= 0) {
                v = lim;
            }
            if (v < lim) {
                lim = v;
            }
            if (fn_801CCB4C(g, 0) >= lim) {
                fn_801CCA18(g, g->f1f84, 1);
                fn_801CCA18(g, g->f1f80, 1);
                fn_801CCA18(g, g->f1f88, 1);
            }
        }
    }

    mgr = g->f1f74;
    id = mgr->f0;
    fn_801B2148(id, &b2);
    if (b2.fC != -1 && b2.fC > 0) {
        g->f924 = b2.fC;
    }
    fn_801B209C(id, &b3, 1);
    if (b3.f10 != -1) {
        g->f928 = b3.f10;
    }
    if (g->f930 == -1) {
        g->f930 = mgr->f8;
    }
    if (g->f934 == -1) {
        g->f934 = mgr->f4;
    }

    mgr = g->f1f74;
    if (fn_801D946C(g, 6) && fn_801D946C(g, 0x50) && !fn_801CCB4C(g, 2)
        && mgr->f8 == 0 && fn_801DB178(g, 6)) {
        fn_801D950C(g, 6, 0);
    }
    if (fn_801D946C(g, 5) && fn_801D946C(g, 0x4F) && !fn_801CCB4C(g, 1)
        && mgr->f4 == 0 && fn_801DB178(g, 7)) {
        fn_801D950C(g, 5, 0);
    }

    if (g->f34c8 == 0) {
        t = 0;
    } else if (g->f1f74->f20 > 0) {
        t = 0;
    } else {
        t = g->f34c8 + 0x8A0;
    }

    if (t != 0) {
        mgr = g->f1f74;
        if (mgr->d18 != 0x7FFFFFFFFFFFFFFFULL) {
            dest = (Dest *)t;
            g->de80 = mgr->d18 - dest->d20;
            if (dest->f0 == 0) {
                dest->f4 = g->f924 * 0x32;
                dest->f8 = g->f928;
                dest->fC = mgr->f4;
                dest->f10 = mgr->f8;
                dest->d18 = g->de78;
                dest->d20 = mgr->d10;
                dest->f28 = mgr->f2c;
                dest->f2c = mgr->f30;
            }
        }
    }
}