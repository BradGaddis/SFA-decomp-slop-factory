#include "types.h"

typedef struct Blk Blk;
struct Blk {
    Blk *prev;
    Blk *next;
    u32 idx;
    s32 pool;
};

extern "C" {
extern void fn_801F75F0(const char *fmt, ...);
extern u32 lbl_8_bss_10[];
extern s32 lbl_8_bss_14;
extern u32 lbl_8_bss_18[];
extern u32 lbl_8_bss_1C[];
extern u32 lbl_8_bss_24[];
extern void *lbl_8_bss_28[];
extern void *lbl_8_bss_2C;
extern u32 lbl_8_bss_30[];
extern u32 lbl_8_bss_34;
extern char lbl_8_rodata_304[];
extern char lbl_8_rodata_330[];
extern char lbl_8_rodata_364[];
extern void fn_8_7634(void *, void *);
extern void *fn_8_4CFB8(void *, void *, int, int, void *);
}

static inline void lwfree(void *ptr)
{
    Blk *b;
    u32 idx;
    u32 size;
    u32 end;
    u32 limit;
    if (ptr == NULL) {
        return;
    }
    b = (Blk *)((u8 *)ptr - 16);
    if (((u32)b & 0xf) != 0) {
        fn_801F75F0(lbl_8_rodata_304, ptr);
        return;
    }
    if (b->pool != 0) {
        fn_801F75F0(lbl_8_rodata_330, b->pool, 0);
        return;
    }
    end = lbl_8_bss_10[0] + lbl_8_bss_14;
    if ((u32)ptr < lbl_8_bss_10[0] || (u32)ptr >= end) {
        fn_801F75F0(lbl_8_rodata_364, lbl_8_bss_10[0], ptr, end);
        return;
    }
    if (b->next != NULL) {
        b->next->prev = b->prev;
    }
    if (b->prev != NULL) {
        b->prev->next = b->next;
    }
    if ((Blk *)lbl_8_bss_2C == b) {
        lbl_8_bss_2C = b->prev;
    }
    limit = lbl_8_bss_34;
    idx = b->idx;
    size = (1u << (b->idx + lbl_8_bss_30[0] + 1)) + 16;
    if (idx >= limit) {
        size = ((idx + 0xf) & ~0xfu) + 16;
    }
    if ((Blk *)lbl_8_bss_18[0] == (Blk *)((u8 *)b + size)) {
        lbl_8_bss_18[0] = (u32)b;
        lbl_8_bss_1C[0] += size;
        return;
    }
    if (idx >= limit) {
        if (lbl_8_bss_28[0] != NULL) {
            ((Blk *)lbl_8_bss_28[0])->next = b;
        }
        b->next = (Blk *)NULL;
        b->prev = (Blk *)lbl_8_bss_28[0];
        lbl_8_bss_28[0] = b;
    } else {
        b->prev = ((Blk **)lbl_8_bss_24[0])[b->idx];
        ((Blk **)lbl_8_bss_24[0])[b->idx] = b;
    }
}

class Cmd {
public:
    virtual ~Cmd();
};

struct Pair {
    void *obj;
    u32 *ctrl;
};

struct Key {
    u32 f00;   /* 0x00 */
    s32 f04;   /* 0x04 */
    u32 f08;   /* 0x08 */
    u32 f0C;   /* 0x0C */
};

struct Node {
    Node *left;   /* 0x00 */
    Node *right;  /* 0x04 */
    u32 f08;      /* 0x08 */
    u32 f0C;      /* 0x0C */
    s32 f10;      /* 0x10 */
    u32 f14;      /* 0x14 */
    u32 f18;      /* 0x18 */
};

struct Ins {
    Key key;      /* 0x00 */
    Pair pair;    /* 0x10 */
};

static inline void pair_release(Pair *v)
{
    if (v->ctrl != 0) {
        if (--*v->ctrl == 0) {
            lwfree(v->ctrl);
            delete (Cmd *)v->obj;
        }
        v->ctrl = 0;
        v->obj = 0;
    }
}

extern "C" void *fn_8_3A884(u8 *arg0, const Key *arg1)
{
    Node *node;
    Node *parent;
    Node *result;
    Pair tmp;
    Ins ins;
    void *ret;
    int f30;
    int f29;

    node = *(Node **)(arg0 + 4);
    parent = (Node *)(arg0 + 4);
    result = 0;
    f30 = 1;
    f29 = 1;

    while (node != NULL) {
        u8 c;

        parent = node;
        if ((arg1->f04 != -1) && (node->f10 != -1)) {
            c = arg1->f04 < node->f10;
        } else if ((arg1->f04 != -1) && (node->f10 == -1)) {
            c = 1;
        } else if ((arg1->f04 == -1) && (node->f10 != -1)) {
            c = 0;
        } else {
            c = (u32)arg1->f0C < (u32)node->f18;
        }
        if (c != 0) {
            node = node->left;
            f30 = 1;
        } else {
            result = node;
            node = node->right;
            f30 = 0;
            f29 = 0;
        }
    }

    if (result != NULL) {
        u8 c;

        if ((result->f10 != -1) && (arg1->f04 != -1)) {
            c = result->f10 < arg1->f04;
        } else if ((result->f10 != -1) && (arg1->f04 == -1)) {
            c = 1;
        } else if ((result->f10 == -1) && (arg1->f04 != -1)) {
            c = 0;
        } else {
            c = (u32)result->f18 < (u32)arg1->f0C;
        }
        if (c == 0) {
            goto done;
        }
    }

insert:
    fn_8_7634(&tmp, 0);
    { Pair *ip = &ins.pair;
    ins.key.f00 = arg1->f00;
    ins.key.f04 = arg1->f04;
    ins.key.f08 = arg1->f08;
    ins.key.f0C = arg1->f0C;
    ins.pair.obj = tmp.obj;
    ins.pair.ctrl = tmp.ctrl;
    if (ins.pair.ctrl != 0) {
        (*ins.pair.ctrl)++;
    }
    ret = (u8 *)fn_8_4CFB8(arg0, parent, f30, f29, &ins) + 0xC;
    if (ip != NULL) {
        pair_release(ip);
    }
    }
    pair_release(&tmp);
    return ret;
done:
    return (u8 *)result + 0xC;
}