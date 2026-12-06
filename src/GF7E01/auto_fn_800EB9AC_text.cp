#define fn_800EB9AC__FP4SObjPfPsUiP5SQuadPUif fn_800EB9AC
#include "types.h"

typedef struct {
    u8 a;
    u8 b;
    u8 c;
    u8 d;
} SQuad;

typedef struct {
    u8 pad00[0x3A];
    u8 f3A;
    u8 f3B;
    u8 f3C;
    u8 pad3D[0x0B];
    u8 f48;
    u8 f49;
    u8 f4A;
    u8 f4B;
    u8 f4C;
    u8 f4D;
    u8 f4E;
    u8 f4F;
} SObj;

extern s32 lbl_80215148[3];
extern s32 lbl_8038B6D0;
extern u16 lbl_8038B6D4;
extern f32 lbl_80389800;

#define TBL(o, f) ((o)->f ? (u8 *) (o) + (((u32) (o)->f * 4) & 0x3FC) : (u8 *) 0)
#define SRCV(p, v) (p ? p : (f32 *) (v))
#define SRCS(q, s) (q ? q : (s))

u32 fn_800EB9AC(SObj *o, f32 *p, s16 *q, u32 a3, SQuad *b4, u32 *a5, f32 f1) {
    s16 s[3];
    s32 v[3];
    u8 *t;
    s32 i;
    s32 n;

    if (o->f48 != 0) {
        t = (u8 *) o + (((u32) o->f48 * 4) & 0x3FC);
    } else {
        t = (u8 *) 0;
    }
    n = o->f3B;
    for (i = 0; i < n && *t != 0; i++, t++) {
    }
    if (i == n) {
        return -1U;
    }
    o->f3C = (u8) (o->f3C + 1);
    t = TBL(o, f48);
    t[i] = 0xFF;

    if (o->f3A == 0) {
        v[0] = lbl_80215148[0];
        v[1] = lbl_80215148[1];
        v[2] = lbl_80215148[2];
        s[2] = (s16) lbl_8038B6D4;
        *(s32 *) s = lbl_8038B6D0;
        if (TBL(o, f49) != 0) {
            f32 *d = (f32 *) (TBL(o, f49) + i * 12);
            f32 f3 = SRCV(p, v)[2];
            f32 f2 = SRCV(p, v)[1];
            f32 f0 = SRCV(p, v)[0];
            d[0] = f0;
            d[1] = f2;
            d[2] = f3;
        }
        if (TBL(o, f4A) != 0) {
            s16 *d = (s16 *) (TBL(o, f4A) + i * 6);
            s16 s2 = SRCS(q, s)[2];
            s16 s1 = SRCS(q, s)[1];
            s16 s0 = SRCS(q, s)[0];
            d[0] = s0;
            d[1] = s1;
            d[2] = s2;
        }
    }
    if (TBL(o, f4B) != 0) {
        ((f32 *) TBL(o, f4B))[i] = f1;
    }
    if (TBL(o, f4C) != 0) {
        ((u32 *) TBL(o, f4C))[i] = a3;
    }
    if (TBL(o, f4D) != 0) {
        * (SQuad *) (TBL(o, f4D) + i * 4) = *b4;
    }
    if (TBL(o, f4E) != 0) {
        u32 *d = (u32 *) (TBL(o, f4E) + i * 8);
        d[0] = (u32) a5;
        d[1] = a5 ? *a5 : (u32) -1;
    }
    if (TBL(o, f4F) != 0) {
        ((f32 *) TBL(o, f4F))[i] = lbl_80389800;
    }
    return (u32) i;
}
