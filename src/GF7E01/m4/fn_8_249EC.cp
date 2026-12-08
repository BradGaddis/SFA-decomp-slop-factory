#include "types.h"

typedef struct Blk Blk;
struct Blk {
    Blk *prev;
    Blk *next;
    u32 idx;
    s32 pool;
};

class Del1;
class Del3;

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
extern void fn_8_4131C(void *a, void *b, void *c, void *d);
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

class Del3 {
public:
    virtual ~Del3();
    virtual void d1();
    virtual void d2();
};

class Del1 {
public:
    virtual ~Del1();
    virtual void d1();
    virtual void d2();
    virtual void d3();
    virtual void d4();
    virtual void d5();
    virtual void d6();
    virtual void d7();
    virtual void d8();
};

class Sp {
public:
    Del3 *obj;
    u32 *ctrl;
};

struct Src {
    u32 pad0;
    u32 pad4;
    Sp sp;
};

struct B {
    u32 vt;
    u8 pad[0x130];
    u32 m134;
    Src *f138;
};

static inline void sp_copy(Sp *d, const Sp *s)
{
    Del3 *o = s->obj;
    u32 *c;
    d->obj = o;
    c = s->ctrl;
    d->ctrl = c;
    if (c != 0) {
        *c += 1;
    }
}

static inline void sp_release(Sp *p)
{
    Del1 *o;
    if (p->ctrl != 0) {
        if ((*p->ctrl -= 1) == 0) {
            lwfree(p->ctrl);
            o = (Del1 *)p->obj;
            delete o;
        }
        p->ctrl = 0;
        p->obj = 0;
    }
}

extern "C" void fn_8_249EC(B *self)
{
    Sp a;
    Sp b;
    u32 it1;
    u32 o1;
    u32 it2;
    u32 o2;
    u32 p1;
    u32 r1;
    u32 p2;
    u32 r2;
    u32 *p;

    p = (u32 *)((u8 *)self + 0x138);
    sp_copy(&a, &(*(Src **)p)->sp);
    it1 = *p;
    fn_8_39790(&o1, &self->m134, &it1);
    sp_copy(&b, &(*(Src **)p)->sp);
    it2 = *p;
    fn_8_39790(&o2, &self->m134, &it2);
    p1 = (u32)p;
    fn_8_4131C(&r1, &self->m134, &p1, &a);
    p2 = (u32)p;
    fn_8_4131C(&r2, &self->m134, &p2, &b);
    sp_release(&b);
    sp_release(&a);
}
