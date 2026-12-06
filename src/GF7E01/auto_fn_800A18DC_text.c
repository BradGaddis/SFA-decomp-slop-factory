#include "types.h"

typedef struct {
    f32 f00;
    f32 f04;
    u8  pad08[0x10];
    f32 f18;
    f32 f1c;
    f32 f20;
    f32 f24;
    u8  pad28[8];
    f32 f30;
    f32 f34;
    f32 f38;
    f32 f3c;
    u32 w40;
    u32 w44;
} Emit;

typedef struct {
    u8  pad0000[0x166C];
    f32 f166C[4];
    s32 s167C[4];
    s32 s168C[4];
    f32 f169C[4];
    f32 f16AC[4];
} Z;

extern u8   lbl_80248A80[];
extern Z    lbl_802CFF30;
extern u8  *lbl_80385B10;
extern s32  lbl_80385B14;
extern f32 lbl_8038600C;
extern f32 lbl_80386010;
extern f32 lbl_80388B38;
extern f32 lbl_80388B5C;
extern f32 lbl_80388B64;
extern f32 lbl_80388B68;
extern f32 lbl_80388B6C;
extern f32 lbl_80388B70;
extern f32 lbl_80388B74;
extern f32 lbl_80388B78;
extern f32 lbl_80388B7C;
extern f32 lbl_80388B80;
extern f32 lbl_80388B84;
extern f32 lbl_80388B88;
extern f32 lbl_80388B8C;
extern f32 lbl_80388B90;
extern f32 lbl_80388B94;
extern f32 lbl_80388B98;
extern f32 lbl_80388B9C;
extern f32 lbl_80388BA0;
extern f32 lbl_80388BA4;
extern f32 lbl_80388BA8;
extern f32 lbl_80388BAC;

extern void fn_8008D478(void *, void *, void *, s32, s32);
extern void fn_8015E874(void *, void *, u8 *);
extern void fn_8015D1C4(void);
extern void fn_80176FD8(void *, void *, f32 *, f32 *, s32, s32);
extern void fn_8015EB54(void *, void *);
extern void fn_8016F89C(void *);

void fn_800A18DC(void) {
    u8    sp[0x50] __attribute__((aligned(16)));
    Emit *e;
    Z    *z;
    f32  *zc;
    s32  *za;
    s32  *zb;
    u8   *vec;
    f32  *pb;
    f32  *pc;
    f32   A, B, C;
    f32   P, Q;
    f32   W, H, K;
    f32   t27, t28, t29, t30;
    f32   dist, scl;
    f32   w0, w1, w2;
    u8   *ctx;
    s32   n, idx, ia, ib;

    z = &lbl_802CFF30;
    ctx = lbl_80248A80;
    if (lbl_80385B10 != 0) {
        n = lbl_80385B14;
        idx = ((u32)n >= 4u) ? 0 : n;
        fn_8008D478(sp + 0x40, sp + 0x10, sp + 0x00, 4, n);
        *(f32 *)(ctx + 0xA0) = lbl_80388B64 * *(f32 *)(sp + 0x00);
        vec = ctx + 0xA0;
        *(f32 *)(vec + 4) = lbl_80388B64 * *(f32 *)(sp + 0x04);
        *(f32 *)(vec + 8) = lbl_80388B64 * *(f32 *)(sp + 0x08);
        fn_8015E874(sp + 0x1C, vec, lbl_80385B10 + 0x40);
        zc = z->f166C;
        za = z->s167C;
        zb = z->s168C;
        pb = z->f169C + idx;
        pc = z->f16AC + idx;
        fn_80176FD8(pb, pc, &lbl_8038600C, &lbl_80386010, 0, 0);
        fn_8015D1C4();
        fn_8015EB54(sp + 0x30, sp + 0x1C);
        A = *(f32 *)(sp + 0x30);
        B = *(f32 *)(sp + 0x34);
        C = *(f32 *)(sp + 0x38);
        P = *pb;
        Q = *pc;
        W = lbl_8038600C;
        H = lbl_80386010;
        if (A < P || A >= P + W || B < Q || B >= Q + H || C >= lbl_80388B38) {
            za = z->s167C;
            za[idx] = -1;
            return;
        }
        ia = (s32)A;
        ib = (s32)B;
        K = lbl_80388B68;
        t27 = H * K;
        t28 = W * K;
        t29 = (B - Q) - t27;
        t30 = (A - P) - t28;
        za[idx] = (s16)ia;
        dist = t30 * t30 + t29 * t29;
        if (dist > lbl_80388B6C) {
            dist = lbl_80388B6C;
        }
        zb[idx] = (s16)ib;
        scl = lbl_80388B70 * ((lbl_80388B6C - dist) / lbl_80388B6C);
        e = (Emit *)(ctx + 0x50);
        w0 = *(f32 *)(ctx + 0x10);
        w1 = *(f32 *)(ctx + 0x14);
        w2 = *(f32 *)(ctx + 0x18);

        e->f1c = lbl_80388B74;
        e->f18 = lbl_80388B74;
        e->f24 = lbl_80388B78;
        e->f20 = lbl_80388B78;
        e->f30 = w0;
        e->f34 = w1;
        e->f38 = w2;
        e->f3c = zc[idx];
        *(f32 *)(ctx + 0x50) = t28 + (t30 + P);
        e->f04 = t27 + (t29 + Q);
        e->w44 = 0x100007FF;
        e->w40 = 0x02020304;
        fn_8016F89C(e);

        P = *pb;
        Q = *pc;
        e->f1c = lbl_80388B7C;
        e->f18 = lbl_80388B7C;
        e->f24 = lbl_80388B80;
        e->f20 = lbl_80388B80;
        e->f30 = lbl_80388B84;
        e->f34 = lbl_80388B70;
        e->f38 = lbl_80388B70;
        e->f3c = lbl_80388B88 * zc[idx];
        *(f32 *)(ctx + 0x50) = t28 + (t30 + P);
        e->f04 = t27 + (t29 + Q);
        e->w44 = 0x100007FC;
        e->w40 = 0x02020304;
        fn_8016F89C(e);

        P = *pb;
        Q = *pc;
        e->f24 = lbl_80388B68;
        e->f20 = lbl_80388B68;
        e->f30 = lbl_80388B38;
        e->f34 = lbl_80388B88;
        e->f38 = lbl_80388B38;
        e->f3c = lbl_80388B70 * (scl * zc[idx]);
        *(f32 *)(ctx + 0x50) = t28 + (lbl_80388B70 * t30 + P);
        e->f04 = t27 + (lbl_80388B70 * t29 + Q);
        e->w44 = 0x100007FE;
        fn_8016F89C(e);

        P = *pb;
        Q = *pc;
        e->f24 = lbl_80388B5C;
        e->f20 = lbl_80388B5C;
        e->f30 = lbl_80388B8C;
        e->f34 = lbl_80388B5C;
        e->f38 = lbl_80388B38;
        e->f3c = lbl_80388B5C * (scl * zc[idx]);
        *(f32 *)(ctx + 0x50) = t28 + (lbl_80388B90 * t30 + P);
        e->f04 = t27 + (lbl_80388B90 * t29 + Q);
        e->w44 = 0x100007FE;
        fn_8016F89C(e);

        P = *pb;
        Q = *pc;
        e->f24 = lbl_80388B68;
        e->f20 = lbl_80388B68;
        e->f30 = lbl_80388B38;
        e->f34 = lbl_80388B5C;
        e->f38 = lbl_80388B70;
        e->f3c = scl * zc[idx];
        *(f32 *)(ctx + 0x50) = t28 + (lbl_80388B94 * t30 + P);
        e->f04 = t27 + (lbl_80388B94 * t29 + Q);
        e->w44 = 0x100007FD;
        fn_8016F89C(e);

        P = *pb;
        Q = *pc;
        e->f24 = lbl_80388B98;
        e->f20 = lbl_80388B98;
        e->f30 = lbl_80388B38;
        e->f34 = lbl_80388B5C;
        e->f38 = lbl_80388B88;
        e->f3c = scl * zc[idx];
        *(f32 *)(ctx + 0x50) = t28 + (lbl_80388B9C * t30 + P);
        e->f04 = t27 + (lbl_80388B9C * t29 + Q);
        e->w44 = 0x100007FE;
        fn_8016F89C(e);

        P = *pb;
        Q = *pc;
        e->f24 = lbl_80388BA0;
        e->f20 = lbl_80388BA0;
        e->f30 = lbl_80388B88;
        e->f34 = lbl_80388B38;
        e->f38 = lbl_80388B88;
        e->f3c = lbl_80388B68 * (scl * zc[idx]);
        *(f32 *)(ctx + 0x50) = t28 + (lbl_80388BA4 * t30 + P);
        e->f04 = t27 + (lbl_80388BA4 * t29 + Q);
        e->w44 = 0x100007FE;
        fn_8016F89C(e);

        P = *pb;
        Q = *pc;
        e->f24 = lbl_80388BA8;
        e->f20 = lbl_80388BA8;
        e->f30 = lbl_80388B88;
        e->f34 = lbl_80388B38;
        e->f38 = lbl_80388B8C;
        e->f3c = lbl_80388B70 * (scl * zc[idx]);
        *(f32 *)(ctx + 0x50) = t28 + (lbl_80388BAC * t30 + P);
        e->f04 = t27 + (lbl_80388BAC * t29 + Q);
        e->w44 = 0x100007FC;
        fn_8016F89C(e);
    }
}
