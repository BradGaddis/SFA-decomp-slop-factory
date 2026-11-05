#include "types.h"

typedef struct Blk Blk;
struct Blk {
    Blk *prev;
    Blk *next;
    u32 idx;
    s32 pool;
};

class Del1946C {
public:
    virtual ~Del1946C();
};

typedef struct R1946C R1946C;
struct R1946C { s32 cnt; };

namespace {
class Sp1946C {
public:
    Del1946C *ptr;
    R1946C *ref;
    Sp1946C(const Sp1946C &o);
};
}

typedef struct Src1946C Src1946C;
struct Src1946C { u32 pad0; u32 pad4; Sp1946C sp; };

struct B1946C {
    u32 vt;
    u8 pad[0x130];
    u32 m134;
    Src1946C *f138;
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

static inline void sp_dtor(Sp1946C *p)
{
    if (p->ref != NULL) {
        if (--p->ref->cnt == 0) {
            lwfree(p->ref);
            delete p->ptr;
        }
        p->ref = (R1946C *)NULL;
        p->ptr = (Del1946C *)NULL;
    }
}

inline Sp1946C::Sp1946C(const Sp1946C &o)
{
    ref = o.ref;
    ptr = o.ptr;
    if (ref != NULL) {
        ref->cnt++;
    }
}



void *fn_8_1946C(B1946C *arg0, void *arg1)
{
    u32 q1;
    u32 o1;
    u32 q2;
    u32 o2;
    void *r;

    Sp1946C a(arg0->f138->sp);
    q1 = (u32)arg0->f138;
    fn_8_39790(&o1, (void *)&arg0->m134, &q1);
    Sp1946C b(arg0->f138->sp);
    q2 = (u32)arg0->f138;
    fn_8_39790(&o2, (void *)&arg0->m134, &q2);
    Sp1946C c(a);
    Sp1946C d(b);
    r = fn_8_19D3C(arg0, arg1, &c, &d);
    sp_dtor((Sp1946C *)(void *)&d);
    sp_dtor((Sp1946C *)(void *)&c);
    sp_dtor((Sp1946C *)(void *)&b);
    sp_dtor((Sp1946C *)(void *)&a);
    return r;
}

}
