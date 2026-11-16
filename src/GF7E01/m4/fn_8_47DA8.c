#include "types.h"

typedef struct Node {
    struct Node *left;
    struct Node *right;
    u8 _08[4];
    u32 key;
} Node;

typedef struct Pair {
    u32 key;
    u32 val;
} Pair;

typedef struct Cont {
    u8 _00[0x20];
    u8 f20[4];
    u32 f24;
    u32 *f28;
    u32 f2C;
    Node *f30;
} Cont;

extern u8 lbl_8_data_A40[];

u8 *fn_8_47CCC(u8 *, u32 *);
u8 *fn_801EF850(u32, u32, u32, u32, u32);
void fn_8_4E02C(void);
void fn_8_47F5C(void *, void *);
void fn_8_3B7DC(void *, u32 *, u32, s32 *);
void fn_8_4A1C4(void *, u32 *, u32 *, u32);
u8 *fn_8_4DA48(void *, void *, s32, s32, void *);

void fn_8_47DA8(u8 *arg0, u8 *self, u32 arg2)
{
    u32 spC;
    s32 sp8;
    u32 sp10[2];
    u8 *c;
    Cont *k;
    Node *n;
    Node *p;
    Node *found;
    Pair *cell;
    s32 d1;
    s32 d2;
    u32 t;
    u32 lim;
    u8 *base;

    base = lbl_8_data_A40;
    spC = *(u32 *) (self + 0x14);
    if (spC == 0) {
        return;
    }
    c = (u8 *) fn_801EF850(*(u32 *) (fn_8_47CCC(arg0 + 0x150, &spC) + 0x10), 0,
                           (u32) (base + 0x964), (u32) (base + 0x5B0), 0);
    k = (Cont *) c;
    t = (arg2 < k->f24) ? k->f28[arg2] : 0;
    if (t != 0) {
        fn_8_4E02C();
    }
    fn_8_47F5C(k, self);
    if (arg2 >= k->f24) {
        sp8 = 0;
        lim = arg2 + 1;
        if (lim > k->f24) {
            fn_8_3B7DC(k->f20, k->f28 + k->f24, lim - k->f24, &sp8);
        } else if (lim < k->f24) {
            fn_8_4A1C4(k->f20, k->f28 + lim, k->f28 + k->f24, k->f24);
        }
    }
    k->f28[arg2] = (u32) self;
    d1 = 1;
    p = (Node *) &k->f30;
    d2 = d1;
    found = 0;
    n = k->f30;
    while (n != 0) {
        p = n;
        if ((u32) self < n->key) {
            n = n->left;
            d1 = 1;
        } else {
            d1 = 0;
            found = n;
            n = n->right;
            d2 = d1;
        }
    }
    if (found != 0 && found->key >= (u32) self) {
        cell = (Pair *) ((u8 *) found + 0xC);
    } else {
        sp10[0] = (u32) self;
        sp10[1] = *(u32 *) (base + 0x1BEC);
        cell = (Pair *) (fn_8_4DA48(&k->f2C, p, d1, d2, sp10) + 0xC);
    }
    cell->val = arg2;
}
