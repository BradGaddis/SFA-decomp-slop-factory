#pragma ppc_unroll_factor_limit 1
#include "types.h"

typedef struct Sub Sub;

struct Sub {
    void **vtbl;
};

typedef struct {
    s32 x;
    s32 y;
} Pair;

typedef struct {
    u8 unk0;
    s8 f1;
    s8 f2;
    s8 f3;
    Sub *sub;
    s32 f8;
    s32 fc;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1c;
    s32 f20;
    s32 f24;
    s32 f28;
    s32 f2c;
    s32 f30;
    u32 f34;
    void (*f38)(s32);
    s32 f3c;
    s32 f40;
    s8 f44;
    u8 pad[3];
    s8 f48;
    u8 pad2[0xf];
    s32 f58;
    u32 f5c;
} St;

extern s32 fn_801A7298(s32);
extern void fn_801AB624(void);
extern void fn_801AB594(void);
extern void fn_801AA83C(s32 *, s32, void *, void *);
extern void fn_801A7528(s32, s32, s32);
extern s32 fn_801A7468(s32, s32, s32);
__declspec(section ".data") extern s32 lbl_8034FC10;
__declspec(section ".data") extern s32 lbl_8034FC14;

void fn_801A1274(St *st) {
    Sub *sub;
    s32 m;
    Pair sp18;
    Pair sp10;
    Pair sp8;
    u32 n;
    s32 t;
    s32 x;
    s32 y;
    s32 u;
    s32 i;

    sub = st->sub;
    m = fn_801A7298(st->f8);
    fn_801AB624();
    if (st->f2 == 1) {
        if (m == 1) {
            st->f2 = 0;
            fn_801AB594();
            n = st->f20 << 11;
            fn_801AA83C(&st->f24, n, &sp18, &sp10);
            ((void (*)(Sub *, s32, Pair *)) sub->vtbl[8])(sub, 1, &sp18);
            ((void (*)(Sub *, s32, Pair *)) sub->vtbl[7])(sub, 0, &sp10);
            st->f58 += st->f20;
            st->f34 += n;
            st->f24 = 0;
            st->f28 = 0;
            if (st->f58 == st->f30) {
                if (st->f38 != NULL) {
                    st->f38(st->f3c);
                }
            }
            if (st->f58 >= st->f14) {
                st->f1 = 3;
            } else if ((st->f34 >> 11) >= st->f5c && st->f5c < 0xFFFFF) {
                st->f1 = 3;
            }
            st->f3 = 0;
            return;
        }
        if (m == 3) {
            st->f2 = 0;
            fn_801AB594();
            ((void (*)(Sub *, s32, Pair *)) sub->vtbl[7])(sub, 0, (Pair *) &st->f24);
            st->f24 = 0;
            st->f28 = 0;
            if (lbl_8034FC10 >= 0) {
                if (st->f3 >= lbl_8034FC10) {
                    st->f1 = 4;
                    return;
                }
                st->f3 = st->f3 + 1;
            }
        } else {
            fn_801AB594();
        }
    } else {
        st->f2 = 1;
        st->f24 = 0;
        st->f28 = 0;
        fn_801AB594();
        if (st->f44 == 1 || st->f48 == 1) {
            st->f2 = 0;
            return;
        }
        if (st->f14 == 0) {
            st->f2 = 0;
            st->f20 = 0;
            st->f1 = 3;
            return;
        }
        if (sub == NULL || sub->vtbl == NULL) {
            st->f2 = 0;
            lbl_8034FC14++;
            return;
        }
        if ((s32) (st->f40 - ((s32 (*)(Sub *, s32)) sub->vtbl[9])(sub, 0)) >= st->f1c) {
            st->f2 = 0;
            return;
        }
        ((void (*)(Sub *, s32, s32, Pair *)) sub->vtbl[6])(sub, 0, st->f18, &sp8);
        i = st->f58;
        t = sp8.y / 2048;
        x = st->f30 - i;
        if (t < x) {
            x = t;
        }
        y = st->f14 - i;
        if (x < y) {
            y = x;
        }
        u = st->f2c;
        if (y < u) {
            u = y;
        }
        fn_801A7528(st->f8, st->fc + i, 0);
        t = st->f5c - (s32) st->f34 / 2048;
        if (u < t) {
            t = u;
        }
        st->f20 = fn_801A7468(st->f8, t, sp8.x);
        st->f24 = sp8.x;
        st->f28 = sp8.y;
        if (st->f20 <= 0) {
            ((void (*)(Sub *, s32, Pair *)) sub->vtbl[7])(sub, 0, (Pair *) &st->f24);
            st->f24 = 0;
            st->f28 = 0;
            st->f2 = 0;
            if (fn_801A7298(st->f8) == 3 && lbl_8034FC10 >= 0) {
                if (st->f3 >= lbl_8034FC10) {
                    st->f1 = 4;
                    return;
                }
                st->f3 = st->f3 + 1;
            }
        }
    }
}
