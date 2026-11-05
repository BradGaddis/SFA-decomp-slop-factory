#include "types.h"

typedef struct Blk Blk;
struct Blk {
    Blk *prev;
    Blk *next;
    u32 idx;
    s32 pool;
};

class Del1BE60 {
public:
    virtual ~Del1BE60();
};

typedef struct R1BE60 R1BE60;
struct R1BE60 { s32 cnt; };

namespace {
class Sp1BE60 {
public:
    Del1BE60 *ptr;
    R1BE60 *ref;
    Sp1BE60() {}
    Sp1BE60(const Sp1BE60 &o);
};
}

typedef struct Src1BE60 Src1BE60;
struct Src1BE60 { u32 pad0; u32 pad4; Sp1BE60 sp; };

struct B1BE60 {
    u32 vt;
    u8 pad[0x130];
    u32 m134;
    Src1BE60 *f138;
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

static inline void sp_dtor(Sp1BE60 *p)
{
    if (p->ref != NULL) {
        if (--p->ref->cnt == 0) {
            lwfree(p->ref);
            delete p->ptr;
        }
        p->ref = (R1BE60 *)NULL;
        p->ptr = (Del1BE60 *)NULL;
    }
}

inline Sp1BE60::Sp1BE60(const Sp1BE60 &o)
{
    ref = o.ref;
    ptr = o.ptr;
    if (ref != NULL) {
        ref->cnt++;
    }
}



void *fn_8_1BE60(B1BE60 *arg0, void *arg1)
{
    u32 q;
    u32 o;
    void *r;

    Sp1BE60 a(arg0->f138->sp);
    q = (u32)arg0->f138;
    fn_8_39790(&o, (void *)&arg0->m134, &q);
    Sp1BE60 b(a);
    Sp1BE60 c;
    fn_8_7634(&c, (void *)0);
    r = fn_8_19D3C(arg0, arg1, &b, &c);
    sp_dtor((Sp1BE60 *)(void *)&c);
    sp_dtor((Sp1BE60 *)(void *)&b);
    sp_dtor((Sp1BE60 *)(void *)&a);
    return r;
}

}
