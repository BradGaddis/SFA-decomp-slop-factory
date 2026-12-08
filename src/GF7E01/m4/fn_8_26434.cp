#include "types.h"

typedef struct Blk Blk;
struct Blk {
    Blk *prev;
    Blk *next;
    u32 idx;
    s32 pool;
};

typedef struct Ret16 Ret16;
struct Ret16 { u32 w[4]; };

class Del1;
class Del2;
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
    virtual void d9();
    virtual void *d10();
    virtual void d11(void *);
    virtual void d12();
    virtual void d13();
    virtual void d14();
    virtual void d15();
    virtual void d16();
    virtual void d17();
    virtual void d18();
    virtual Ret16 d20(void *);
};

class Del2 {
public:
    virtual ~Del2();
    virtual void d1();
    virtual void d2();
    virtual void d3();
    virtual void d4();
    virtual void d5();
    virtual void d6();
    virtual void d7();
    virtual void *d8();
    virtual void d9(void *);
};

class Del3 {
public:
    virtual ~Del3();
    virtual void d1();
    virtual void d2();
};

class Sp {
public:
    Del3 *obj;
    u32 *ctrl;
};

static inline void sp_copy(Sp *d, const Sp *s)
{
    u32 *c = s->ctrl;
    Del3 *o = s->obj;
    d->ctrl = c;
    d->obj = o;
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

extern "C" void fn_8_14BD0(Sp *out, B *self, Ret16 *r);

extern "C" void *fn_8_26434(B *self)
{
    Sp *pa;
    Sp *px;
    Sp a;
    Sp t;
    Sp x;
    u32 it;
    u32 o;
    void *v;

    pa = &a;
    px = &x;
    sp_copy(pa, &self->f138->sp);
    it = (u32)self->f138;
    fn_8_39790(&o, &self->m134, &it);
    fn_8_14BD0((Sp *)&t, self, &((Del1 *)pa->obj)->d20(self));
    sp_copy(px, &t);
    sp_release(&t);
    v = ((Del2 *)px->obj)->d8();
    if (v != NULL) {
        ((Del2 *)self)->d9(v);
    }
    sp_release(px);
    sp_release(pa);
    return v;
}
