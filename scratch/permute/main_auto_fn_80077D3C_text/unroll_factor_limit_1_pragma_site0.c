#pragma ppc_unroll_factor_limit 1
#include "types.h"

typedef struct Pair {
    s16 a;
    s16 b;
} Pair;

extern u8 lbl_802A2B60[];
extern u8 lbl_8022BB20[];
extern f32 lbl_80388178;
extern f32 lbl_8038817C;
extern f32 lbl_803881AC;
extern f32 lbl_803881B0;

extern void fn_80014538(u8 *, u8 *, u8 *);
extern void fn_800134B4(u8 *, u8 *, u8 *);
extern void fn_80011CCC(u8 *, u8 *);
extern void fn_8015D214(u8 *);
extern void fn_80160D18(s32, f32, f32);
extern void fn_801621B0(s32, f32);
extern void fn_80162250(s32, s32, f32, f32);

void fn_80077D3C(u8 *arg0, f32 arg1)
{
    u8 bufA[48] __attribute__((aligned(16)));
    u8 bufB[64];
    u8 *base;
    Pair *t;
    u8 *p;
    f32 f1;
    f32 f2;
    f32 f31;

    base = lbl_8022BB20;
    t = (Pair *) (base + 0x338);
    if ((u8) lbl_802A2B60[0x13D] != 0) {
        t = (Pair *) (base + 0x320);
    }
    p = *(u8 **) (arg0 + 0x104);
    if (p != 0) {
        s32 m = (*(s16 *) (p + 0x210)) >> 1;

        if (m >= 0 && m < 4) {
            f32 (*q)[8] = (f32 (*)[8]) (base + 0x3B0);
            s32 s = (s8) arg0[0x1FB];

            f1 = q[s][m * 2];
            f2 = q[s][m * 2 + 1];
        } else {
            f1 = f2 = lbl_80388178;
        }
        f31 = *(f32 *) (p + 0x214);
    } else {
        f2 = f1 = f31 = lbl_80388178;
    }
    fn_80160D18(0, f1, f2);
    if (t[(s8) arg0[0x1FB]].a == 0) {
        return;
    }
    {
        u8 *q = *(u8 **) (arg0 + 0x32C);

        fn_80014538(bufA, q + 0x198, q + 0x858);
        fn_800134B4(bufA, bufA, arg0 + 0x2A4);
        fn_80011CCC(bufB, bufA);
        fn_8015D214(bufB);
        if (f31 < lbl_8038817C) {
            fn_801621B0(t[(s8) arg0[0x1FB]].a, lbl_803881AC * arg1);
        } else if (f31 <= lbl_803881B0) {
            fn_80162250(t[(s8) arg0[0x1FB]].a, t[(s8) arg0[0x1FB]].b, f31,
                        lbl_803881AC * arg1);
        } else {
            fn_801621B0(t[(s8) arg0[0x1FB]].b, lbl_803881AC * arg1);
        }
        fn_80160D18(0, lbl_80388178, lbl_80388178);
    }
}
