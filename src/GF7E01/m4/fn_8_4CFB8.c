#include "types.h"

typedef struct Blk Blk;
struct Blk {
    Blk *prev;
    Blk *next;
    u32 idx;
    s32 pool;
};

typedef struct TNode TNode;
struct TNode {
    TNode *f0;
    TNode *f4;
    u32 f8;
    u8 sub[0xC];
};

typedef struct Ref Ref;
struct Ref {
    u32 count;
    u32 pad;
};
typedef struct Sub6 {
    u32 w0;
    u32 w1;
    u32 w2;
    u32 w3;
    u32 w4;
    struct Ref *rc;
} Sub6;

typedef struct Tree Tree;
struct Tree {
    u32 count;
    TNode *f4;
    u32 f8pad;
    TNode *f8;
};

extern void fn_801F7510(const char *a, ...);
extern void fn_801F75F0(const char *fmt, ...);
extern void fn_8_4DD3C(TNode *n, TNode *p);
extern char __files[];
extern void abort(void);
extern char lbl_8_rodata_ED0[];
extern char lbl_8_rodata_2A0[];
extern char lbl_8_rodata_2D0[];
extern u32 lbl_8_bss_10[];
extern s32 lbl_8_bss_14;
extern u32 lbl_8_bss_18[];
extern u32 lbl_8_bss_1C[];
extern u32 lbl_8_bss_20;
extern u32 lbl_8_bss_24[];
extern void *volatile lbl_8_bss_28;
extern void *lbl_8_bss_2C;
extern u32 lbl_8_bss_30[];
extern u32 lbl_8_bss_34;

TNode *fn_8_4CFB8(Tree *t, TNode *parent, u32 flag1, u32 flag2, u32 v) {
    s32 idx;
    Blk *blk;
    u32 req;
    u32 shift;
    u32 off;
    Blk *arr;
    u32 need;
    u32 nreq;
    Blk *scan;
    u32 rem;
    u32 sz;
    u32 aligned;
    u32 diff;
    u32 m;
    TNode *node;

    if (t->count > 0xFFFFFFFEu) {
        fn_801F7510(__files + 0xA0, lbl_8_rodata_ED0);
        abort();
    }
    req = 0x24;
    shift = lbl_8_bss_30[0];
    m = (req - 1) >> shift;
    if (m == 0) {
        idx = 0;
    } else {
        idx = 31 - __cntlzw(m);
        if (idx >= (s32)lbl_8_bss_34) {
            idx = -1;
        }
    }
    if (idx != -1) {
        off = idx << 2;
        arr = (Blk *)lbl_8_bss_24[0];
        blk = *(Blk **)((u8 *)arr + off);
        if (blk != 0) {
            if ((u32)blk < lbl_8_bss_10[0]) {
                goto oob;
            }
            if ((u32)blk >= lbl_8_bss_10[0] + lbl_8_bss_14) {
oob:
                fn_801F75F0(lbl_8_rodata_2A0);
                node = 0;
                goto out_label;
            }
            *(Blk **)((u8 *)arr + off) = blk->prev;
            goto got;
        }
    }
    blk = (Blk *)lbl_8_bss_18[0];
    need = (req + 0xf) & ~0xfu;
    if (idx != -1) {
        need = 1u << (shift + idx + 1);
    }
    nreq = need + 0x10;
    if (nreq > lbl_8_bss_1C[0]) {
        scan = (Blk *)lbl_8_bss_28;
        while (scan != 0) {
            sz = scan->idx;
            aligned = (sz + 0xf) & ~0xfu;
            diff = aligned + 0x10 - nreq;
            if (diff == 0) {
                if (scan->next != 0) {
                    scan->next->prev = scan->prev;
                }
                if (scan->prev != 0) {
                    scan->prev->next = scan->next;
                }
                if (lbl_8_bss_28 == scan) {
                    lbl_8_bss_28 = scan->prev;
                }
                break;
            }
            if (diff > 0x10) {
                scan->idx = sz - nreq;
                scan = (Blk *)((u8 *)scan + diff);
                break;
            }
            scan = scan->prev;
        }
        blk = scan;
        if (blk != 0) {
            goto got;
        }
        fn_801F75F0(lbl_8_rodata_2D0, req);
        node = 0;
        goto out_label;
    }
    rem = lbl_8_bss_1C[0] - nreq;
    lbl_8_bss_1C[0] = rem;
    lbl_8_bss_18[0] += nreq;
    if (rem < lbl_8_bss_20) {
        lbl_8_bss_20 = rem;
    }
got:
    if (idx == -1) {
        blk->idx = req;
    } else {
        blk->idx = idx;
    }
    blk->next = 0;
    if (lbl_8_bss_2C != 0) {
        ((Blk *)lbl_8_bss_2C)->next = blk;
    }
    node = (TNode *)((u8 *)blk + 0x10);
    blk->prev = (Blk *)lbl_8_bss_2C;
    lbl_8_bss_2C = blk;
    blk->pool = 0;
out_label:
    {
        Sub6 *dst = (Sub6 *)((u8 *)node + 0xC);
        if (dst != 0) {
            *dst = *(Sub6 *)v;
            if (dst->rc != 0) {
                dst->rc->count = dst->rc->count + 1;
            }
        }
    }
    node->f4 = 0;
    node->f0 = 0;
    node->f8 = (node->f8 & 1) | (u32)parent;
    if (flag1 & 0xff) {
        parent->f0 = node;
    } else {
        parent->f4 = node;
    }
    t->count = t->count + 1;
    fn_8_4DD3C(node, t->f4);
    if (flag2 & 0xff) {
        t->f8 = node;
    }
    return node;
}
