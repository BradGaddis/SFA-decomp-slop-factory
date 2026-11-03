#include "types.h"

typedef struct Blk Blk;
struct Blk {
    Blk *prev;
    Blk *next;
    u32 idx;
    s32 pool;
};


class Del2D14C {
public:
    virtual ~Del2D14C();
};

typedef struct R2D14C R2D14C;
struct R2D14C { s32 cnt; };

typedef struct Sp2D14C Sp2D14C;
struct Sp2D14C { Del2D14C *ptr; R2D14C *ref; };

typedef struct O2D14C O2D14C;
struct O2D14C { u32 vt; u32 f4; };

typedef struct B2D14C B2D14C;
struct B2D14C {
    u32 vt;
    u8 pad[0x130];
    u32 m134;
    u32 f138;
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
extern void *fn_8_4AB4(s32 n);
extern void fn_8_7634(void *tmp, void *o);
extern void fn_8_4131C(void *out, void *a, void *b, void *c);
extern u32 lbl_8_data_1334;
extern u32 lbl_8_data_128C;
extern u32 lbl_8_data_183C;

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

static inline void sp_dtor(Sp2D14C *p)
{
    if (p->ref != NULL) {
        if (--p->ref->cnt == 0) {
            lwfree(p->ref);
            delete p->ptr;
        }
        p->ref = (R2D14C *)NULL;
        p->ptr = (Del2D14C *)NULL;
    }
}

void fn_8_2D14C(void *arg0, B2D14C *self)
{
    O2D14C *o;
    Sp2D14C tmp;
    u32 q;
    u32 out;
    o = (O2D14C *)fn_8_4AB4(8);
    if (o != NULL) {
        o->vt = (u32)&lbl_8_data_1334;
        o->vt = (u32)&lbl_8_data_128C;
        o->f4 = 0;
        o->vt = (u32)&lbl_8_data_183C;
    }
    fn_8_7634(&tmp, o);
    q = (u32)((u8 *)self + 0x04);
    fn_8_4131C(&out, self, &q, (void *)&tmp);
    sp_dtor(&tmp);
}

}
