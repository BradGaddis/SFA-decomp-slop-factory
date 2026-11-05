#include "types.h"

typedef struct Blk Blk;
struct Blk {
    Blk *prev;
    Blk *next;
    u32 idx;
    s32 pool;
};

class Del2EE4C {
public:
    virtual ~Del2EE4C();
};

typedef struct R2EE4C R2EE4C;
struct R2EE4C { s32 cnt; };

namespace {
class Sp2EE4C {
public:
    Del2EE4C *ptr;
    R2EE4C *ref;
    Sp2EE4C() {}
    Sp2EE4C(const Sp2EE4C &o);
};
}

typedef struct Src2EE4C Src2EE4C;
struct Src2EE4C { u32 pad0; u32 pad4; Sp2EE4C sp; };

struct B2EE4C {
    u32 vt;
    u8 pad[0x130];
    u32 m134;
    Src2EE4C *f138;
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
extern void fn_8_39790(void *a, void *b, void *c);
extern void fn_8_7634(void *a, void *b);
extern void fn_8_2D3C8(Sp2EE4C *t);
extern void *fn_8_19D3C(void *a, void *b, void *c, void *d);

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

static inline void sp_dtor(Sp2EE4C *p)
{
    if (p->ref != NULL) {
        if (--p->ref->cnt == 0) {
            lwfree(p->ref);
            delete p->ptr;
        }
        p->ref = (R2EE4C *)NULL;
        p->ptr = (Del2EE4C *)NULL;
    }
}

inline Sp2EE4C::Sp2EE4C(const Sp2EE4C &o)
{
    ref = o.ref;
    ptr = o.ptr;
    if (ref != NULL) {
        ref->cnt++;
    }
}



void fn_8_2EE4C(Sp2EE4C *arg0)
{
    Sp2EE4C a;
    Sp2EE4C t;

    fn_8_2D3C8(&t);
    a.ref = t.ref;
    a.ptr = t.ptr;
    if (a.ref != NULL) {
        a.ref->cnt++;
    }
    sp_dtor((Sp2EE4C *)(void *)&t);
    if (a.ptr != NULL) {
        arg0->ptr = a.ptr;
        arg0->ref = a.ref;
        if (arg0->ref != NULL) {
            arg0->ref->cnt++;
        }
        sp_dtor((Sp2EE4C *)(void *)&a);
    } else {
        fn_8_7634(arg0, (void *)0);
        sp_dtor((Sp2EE4C *)(void *)&a);
    }
}

}
