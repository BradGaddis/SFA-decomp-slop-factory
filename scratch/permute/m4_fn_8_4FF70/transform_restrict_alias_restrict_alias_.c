#include "types.h"

typedef struct CNode CNode;
typedef struct CIf CIf;
typedef struct CVtbl CVtbl;
typedef struct CCtx CCtx;

struct CVtbl {
    u8 pad00[0x14];
    void (*f14)(void *); /* 0x14 */
    u8 pad18[0x10];
    void *(*f28)(void);  /* 0x28 */
};

struct CIf {
    CVtbl *vt; /* 0x00 */
};

struct CNode {
    u8 pad00[0x10];
    CIf *f10;         /* 0x10 */
    u8 pad14[0x04];
    CNode *f18;       /* 0x18 */
    u8 pad1C[0x0C];
    CNode *f28;       /* 0x28 */
    u8 pad2C[0x7C];
    CNode *f0A8;      /* 0xA8 */
    u8 padAC[0x04];
    CNode *f0B0;      /* 0xB0 */
    u8 padB4[0x54];
    s32 f108;         /* 0x108 */
    s32 f10C;         /* 0x10C */
    CIf *f110;        /* 0x110 */
};

struct CCtx {
    s32 f00; /* 0x00 */
    u8 f04;  /* 0x04 */
};

extern void fn_8_4FF70(CNode *, CCtx *);
extern CNode *fn_8_50394(CNode *);
extern void fn_8_26A4(CNode *, u32);
extern void fn_8_4E9A8(CNode *, s32);
extern s32 fn_8_50290(s32 *);
extern void fn_8_50298(CNode *);
extern void fn_8_502F4(CNode *);
extern CNode *fn_8_50350(CNode *);
extern void fn_8_50358(CNode *, s8);
extern s32 fn_8_50380(CCtx *);
extern s32 fn_8_5038C(CCtx *);
extern void fn_8_261C(void *, s32, CNode *);

void fn_8_4FF70(CNode * __restrict self, CCtx * __restrict ctx) {
    CNode *self_ = self;
    CNode *n1;
    CNode *n2;
    CNode *n3;
    CNode *n4;
    s32 mode;
    s32 id;

    mode = ctx->f00;
    n1 = self_->f0A8;
    for (; n1 != NULL; n1 = n1->f18) {
        n2 = n1->f0A8;
        for (; n2 != NULL; n2 = n2->f18) {
            n3 = n2->f0A8;
            for (; n3 != NULL; n3 = n3->f18) {
                n4 = n3->f0A8;
                for (; n4 != NULL; n4 = fn_8_50394(n4)) {
                    fn_8_4FF70(n4, ctx);
                }
                if (n3->f110 != NULL) {
                    n3->f110->vt->f14(ctx);
                }
                switch (fn_8_5038C(ctx)) {
                case 5:
                    for (n4 = n3->f0B0; n4 != NULL; n4 = fn_8_50350(n4)) {
                        fn_8_50358(n4, (s8)fn_8_50380(ctx));
                    }
                    fn_8_502F4(n3);
                    break;
                case 6:
                    fn_8_50298(n3);
                    break;
                }
            }
            if (n2->f110 != NULL) {
                n2->f110->vt->f14(ctx);
            }
            switch (mode) {
            case 5:
                for (n3 = n2->f0B0; n3 != NULL; n3 = n3->f28) {
                    fn_8_26A4(n3, (u8)(s8)fn_8_50380(ctx) | 0x1000);
                }
                fn_8_4E9A8(n2, 3);
                break;
            case 6:
                fn_8_4E9A8(n2, 4);
                break;
            }
        }
        if (n1->f110 != NULL) {
            n1->f110->vt->f14(ctx);
        }
        switch (mode) {
        case 5:
            for (n2 = n1->f0B0; n2 != NULL; n2 = n2->f28) {
                fn_8_26A4(n2, ctx->f04 | 0x1000);
            }
            id = fn_8_50290(&n1->f108);
            if (id != -1) {
                fn_8_261C(n1->f10->vt->f28(), id, n1);
            }
            break;
        case 6:
            id = fn_8_50290(&n1->f10C);
            if (id != -1) {
                fn_8_261C(n1->f10->vt->f28(), id, n1);
            }
            break;
        }
    }
    if (self_->f110 != NULL) {
        self_->f110->vt->f14(ctx);
    }
    switch (ctx->f00) {
    case 5:
        for (n4 = self_->f0B0; n4 != NULL; n4 = n4->f28) {
            fn_8_26A4(n4, ctx->f04 | 0x1000);
        }
        id = self_->f108;
        if (id != -1) {
            fn_8_261C(self_->f10->vt->f28(), id, self_);
        }
        break;
    case 6:
        id = self_->f10C;
        if (id != -1) {
            fn_8_261C(self_->f10->vt->f28(), id, self_);
        }
        break;
    }
}
