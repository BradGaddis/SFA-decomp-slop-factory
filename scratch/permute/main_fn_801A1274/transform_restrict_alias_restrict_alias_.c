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

void fn_801A1274(St * __restrict st) {
    St *self = st;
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

    sub = self->sub;
    m = fn_801A7298(self->f8);
    fn_801AB624();
    if (self->f2 == 1) {
        if (m == 1) {
            self->f2 = 0;
            fn_801AB594();
            n = self->f20 << 11;
            fn_801AA83C(&self->f24, n, &sp18, &sp10);
            ((void (*)(Sub *, s32, Pair *)) sub->vtbl[8])(sub, 1, &sp18);
            ((void (*)(Sub *, s32, Pair *)) sub->vtbl[7])(sub, 0, &sp10);
            self->f58 += self->f20;
            self->f34 += n;
            self->f24 = 0;
            self->f28 = 0;
            if (self->f58 == self->f30) {
                if (self->f38 != NULL) {
                    self->f38(self->f3c);
                }
            }
            if (self->f58 >= self->f14) {
                self->f1 = 3;
            } else if ((self->f34 >> 11) >= self->f5c && self->f5c < 0xFFFFF) {
                self->f1 = 3;
            }
            self->f3 = 0;
            return;
        }
        if (m == 3) {
            self->f2 = 0;
            fn_801AB594();
            ((void (*)(Sub *, s32, Pair *)) sub->vtbl[7])(sub, 0, (Pair *) &self->f24);
            self->f24 = 0;
            self->f28 = 0;
            if (lbl_8034FC10 >= 0) {
                if (self->f3 >= lbl_8034FC10) {
                    self->f1 = 4;
                    return;
                }
                self->f3 = self->f3 + 1;
            }
        } else {
            fn_801AB594();
        }
    } else {
        self->f2 = 1;
        self->f24 = 0;
        self->f28 = 0;
        fn_801AB594();
        if (self->f44 == 1 || self->f48 == 1) {
            self->f2 = 0;
            return;
        }
        if (self->f14 == 0) {
            self->f2 = 0;
            self->f20 = 0;
            self->f1 = 3;
            return;
        }
        if (sub == NULL || sub->vtbl == NULL) {
            self->f2 = 0;
            lbl_8034FC14++;
            return;
        }
        if ((s32) (self->f40 - ((s32 (*)(Sub *, s32)) sub->vtbl[9])(sub, 0)) >= self->f1c) {
            self->f2 = 0;
            return;
        }
        ((void (*)(Sub *, s32, s32, Pair *)) sub->vtbl[6])(sub, 0, self->f18, &sp8);
        i = self->f58;
        t = sp8.y / 2048;
        x = self->f30 - i;
        if (t < x) {
            x = t;
        }
        y = self->f14 - i;
        if (x < y) {
            y = x;
        }
        u = self->f2c;
        if (y < u) {
            u = y;
        }
        fn_801A7528(self->f8, self->fc + i, 0);
        t = self->f5c - (s32) self->f34 / 2048;
        if (u < t) {
            t = u;
        }
        self->f20 = fn_801A7468(self->f8, t, sp8.x);
        self->f24 = sp8.x;
        self->f28 = sp8.y;
        if (self->f20 <= 0) {
            ((void (*)(Sub *, s32, Pair *)) sub->vtbl[7])(sub, 0, (Pair *) &self->f24);
            self->f24 = 0;
            self->f28 = 0;
            self->f2 = 0;
            if (fn_801A7298(self->f8) == 3 && lbl_8034FC10 >= 0) {
                if (self->f3 >= lbl_8034FC10) {
                    self->f1 = 4;
                    return;
                }
                self->f3 = self->f3 + 1;
            }
        }
    }
}
