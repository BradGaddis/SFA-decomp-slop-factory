#include "types.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec;

typedef struct {
    s16 f00;
    s16 f02;
    s16 f04;
    s16 f06;
    u8 f08[0xC];
    f32 f14;
    f32 f18;
    f32 f1C;
    u8 f20[0xC];
    f32 f2C;
    s32 f30;
} Out;

typedef struct {
    u32 f00;
    u32 f04;
    u32 f08;
    s32 f0C;
    u8 pad10[8];
    s16 f18;
    u8 pad1A[6];
    s16 f20;
    u8 pad22[2];
} Entry;

extern u8 lbl_802B2CD0[];
extern s16 lbl_80385D80;
extern s32 lbl_80385D88;
extern s16 lbl_80385D98;
extern const f32 lbl_80387DA4;
extern const f32 lbl_80387DB4;

extern void fn_80016560(s32, s32, s32);
extern void fn_80016388(s32, s32);
extern f32 fn_80062224(s32, void *, void *, s32, s32, s32, f32, f32);
extern void fn_80067098(s32, s32, void *);
extern void fn_80066F38(void *, s32);

f32 fn_80061F84(Vec *arg0, Vec *arg1, Out *arg2, s32 arg3, s32 arg4, f32 f1, f32 f2) {
    f32 rem;
    f32 prog;
    f32 zero;
    f32 r;
    f32 t;
    s16 *p;
    s32 i;
    s32 best;
    s32 best2;
    u8 *base;
    s16 s;
    s16 v;
    s16 w;
    u8 *q;

    base = lbl_802B2CD0 + 0x55A0;
    fn_80016560(3, 1, -0xF01);
    rem = f2;
    prog = lbl_80387DB4;
    zero = lbl_80387DA4;
    p = (s16 *) base;
    best = -1;
    best2 = -1;
    for (i = 0; i < lbl_80385D80; i++) {
        r = fn_80062224(*p, arg0, arg1, 0, arg3, arg4, f1, rem);
        if (r >= zero) {
            rem -= r;
            best = *p;
            best2 = lbl_80385D88;
            prog = f2 - rem;
        }
        p++;
    }
    if (arg2 != NULL) {
        Entry *ep = (Entry *) (base - 0x4D00);
        arg2->f00 = best;
        arg2->f04 = best2;
        if (best < 0 || best >= 0x200 || ep[best].f00 == 0) {
            w = -1;
        } else {
            w = ep[best].f20;
        }
        arg2->f02 = w;
        if (best < 0 || best >= 0x200) {
            v = lbl_80385D98;
        } else {
            s = ep[best].f18;
            if (s < 0 || s >= 0x2D0) {
                v = lbl_80385D98;
            } else {
                q = ((u8 **) (base + 0x260))[s];
                if (q == NULL) {
                    v = lbl_80385D98;
                } else if (best2 < 0 || best2 >= *(s16 *) (q + 0x20)) {
                    v = lbl_80385D98;
                } else {
                    v = *(s8 *) (*(u32 *) (q + 0x50) + (best2 << 4) + 8);
                }
            }
        }
        arg2->f06 = v;
        fn_80067098(best, best2, arg2->f08);
        if (prog >= lbl_80387DA4) {
            t = f2 - prog;
            arg2->f14 = t * arg1->x + arg0->x;
            arg2->f18 = t * arg1->y + arg0->y;
            arg2->f1C = t * arg1->z + arg0->z;
        }
        arg2->f2C = prog;
        fn_80066F38(arg2->f20, best);
        if (best < 0 || best >= 0x200 || ep[best].f00 == 0) {
            arg2->f30 = 0;
        } else {
            arg2->f30 = ep[best].f0C;
        }
    }
    fn_80016388(3, 1);
    return prog;
}
