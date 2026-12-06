#include "types.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec;

typedef struct Node Node;

typedef struct {
    f32 f0;
    u8 pad4[0x20];
    f32 f24;
    f32 f28;
    u8 pad2C[0x4A];
    u8 b76;
    u8 b77;
} Sub10;

typedef struct {
    u8 pad0[0x40];
    u32 w40;
    u8 pad44[0x20];
    f32 f64;
} Sub04;

struct Node {
    Node *next;
    u8 b4;
    u8 b5;
};

typedef struct {
    f32 f0;
    f32 f4;
} Arg1;

typedef struct {
    void *p0;
} Arg2;

typedef struct {
    u8 pad0[4];
    Sub04 *p4;
    u8 pad8[8];
    Sub10 *p10;
    u8 pad14[0x18];
    Node *p2C;
    void *p30;
    u8 b34;
    u8 b35;
    u8 b36;
    u8 b37;
} Obj;

extern const f32 lbl_803894B8;
extern f32 lbl_803894D0;
extern const f32 lbl_803894D4;
extern const f32 lbl_803894D8;
extern const f32 lbl_803894DC;
extern const f64 lbl_803894E0;
extern void *lbl_803861D8;
extern Obj *lbl_803861DC;
extern Sub10 *lbl_803861E0;
extern void *lbl_803861E4;

extern f64 fn_801FF45C(f64);
extern Node *fn_800D73A8(void *, u32, u8);
extern void fn_800E19C0(Node *, Arg2 *, Vec *, Vec *, f32);
extern void fn_800D6E3C(Arg1 *);


u32 fn_800D85B8(Obj *arg0, Arg1 *arg1, Arg2 *arg2, Vec *arg3, f32 f1) {
    Node *node;
    Node *res;
    f32 f0;
    f32 f2;
    f32 f3;
    f32 f4;
    f32 f5;
    f32 f6;
    f32 f7;
    f32 f8;
    f32 f25;
    f32 f26;
    f32 f27;
    f32 f28;
    f32 f29;
    f32 f30;
    f32 f31;
    u8 idx;
    u32 i;
    Vec v;

    if (arg1->f4 == lbl_803894B8) {
        return 0;
    }
    arg1->f0 += f1;
    f4 = arg1->f0;
    f2 = lbl_803894D0;
    if (f4 < f2) {
        return (u8) !(arg0->p10->f0 < f2);
    }
    f26 = f2;
    f25 = f1;
    f3 = arg0->p10->f0;
    if (f2 == f3) {
        f27 = arg0->p10->f24 * arg0->p4->f64;
        f27 = (f32) fn_801FF45C(f27);
        arg1->f4 = f27;
    } else if (f3 < f2) {
        f27 = arg0->p10->f24 * arg0->p4->f64;
        arg1->f4 = f27 * f1 + arg1->f4;
    } else {
        f0 = f4 - f1;
        f5 = arg0->p10->f24;
        f6 = arg0->p4->f64;
        f1 = arg0->p10->f28 - f5;
        f0 = f0 / f3;
        f0 = f0 * f1 + f5;
        f7 = f6 * f0;
        if (f4 >= f3) {
            f0 = f4 - f3;
            f27 = arg0->p10->f28 * f6;
            f25 = f25 - f0;
        } else {
            f0 = f4 / f3;
            f0 = f0 * f1 + f5;
            f27 = f6 * f0;
        }
        f3 = f7 + f27;
        f0 = lbl_803894D0;
        f2 = lbl_803894D4;
        f1 = arg1->f4;
        f0 = f25 * f3;
        arg1->f4 = f0 * f2 + f1;
        if (f25 != lbl_803894D0) {
            f26 = (f7 - f27) / f25;
        }
    }

    f0 = lbl_803894D8;
    f29 = f27 * f27;
    f28 = -f27;
    f31 = lbl_803894DC;
    f30 = f0 * f26;
    while (arg1->f4 >= f31) {
        arg1->f4 = arg1->f4 - f31;
        node = arg0->p2C;
        if (node != NULL && node->b4 < arg0->b36) {
            idx = node->b4;
            node->b4 = idx + 1;
            node->b5 |= 1 << idx;
        } else {
            res = fn_800D73A8((u8 *) arg0 + 0x28, arg0->p4->w40, arg0->p10->b76);
            if (res == NULL) {
                res = NULL;
                goto after_search;
            }
            res->b4 = 1;
            res->b5 = 1;
            idx = 0;
        }
        arg0->p30 = (u8 *) arg0 + 0x2C;
        arg0->b34 = idx;
        lbl_803861D8 = (void *) arg0->p4;
        lbl_803861DC = arg0;
        lbl_803861E0 = (void *) arg0->p10;

        while ((node = *(Node **) arg0->p30) != NULL) {
            for (; arg0->b34 < node->b4; arg0->b34++) {
                u8 k = arg0->b34;
                if (node->b5 & (1 << k)) {
                    lbl_803861E4 = (node->next != NULL) ? (void *) node->next : NULL;
                    res = (Node *) ((u8 *) node + arg0->b35 * k + 8);
                    goto after_search;
                }
            }
            for (i = 0; i < arg0->p10->b76; i++) {
                arg0->p30 = *(void **) arg0->p30;
            }
            arg0->b34 = 0;
        }
        res = NULL;

after_search:
        if (res != NULL) {
        f1 = lbl_803894D0;
        if (f1 == arg0->p10->f0) {
            f2 = arg1->f0;
        } else {
            if (f26 != f1) {
                f2 = f29 - f30 * arg1->f4;
                {
                    f64 r;
                    if (f2 >= lbl_803894D0) {
                        r = (f28 + ((f2 == lbl_803894D0)
                                        ? lbl_803894E0
                                        : (f64) f2 * (f64) __frsqrte(f2))) / f26;
                    } else {
                        r = lbl_803894E0;
                    }
                    f2 = (f32) r;
                }
            } else {
                if (f27 != f1) {
                    f2 = arg1->f4 / f27;
                } else {
                    volatile f32 t = f1;
                    f2 = t;
                }
            }
        }
        f8 = arg1->f0 - f2;
        v = *(Vec *) ((u8 *) arg2 + *((u8 *) arg2->p0 + 8));
        if (f25 != lbl_803894D0 && arg0->p10->b77 == 0) {
            f7 = f2 / f25;
            f0 = arg3->y;
            f5 = arg3->z;
            f3 = arg3->x;
            f4 = v.x;
            f1 = v.y;
            f6 = f0 * f7;
            f0 = v.z;
            f5 = f5 * f7;
            f3 = f3 * f7;
            f1 = f1 + f6;
            f0 = f0 + f5;
            f3 = f4 + f3;
            v.y = f1;
            v.x = f3;
            v.z = f0;
        }
        f3 = arg0->p10->f0;
        f1 = (((u8) (f3 > lbl_803894D0)) == 1)
                 ? ((f8 >= f3) ? lbl_803894DC : arg1->f0 / f3)
                 : lbl_803894D0;
        fn_800E19C0(res, arg2, &v, arg3, f1);
        arg0->b37 = arg0->b37 + 1;
        }
    }

    {
        u32 lt = (arg0->p10->f0 < lbl_803894D0);
        if (!lt && arg1->f0 >= arg0->p10->f0) {
            fn_800D6E3C(arg1);
            return 0;
        }
        return (u8) !lt;
    }
}
