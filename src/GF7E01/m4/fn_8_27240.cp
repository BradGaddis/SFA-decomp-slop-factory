#include "types.h"

typedef struct Blk Blk;
struct Blk {
    Blk *prev;
    Blk *next;
    u32 idx;
    s32 pool;
};

class Del {
public:
    virtual void d0(int a);
};
class R {
public:
    s32 cnt;
};
typedef struct Sp Sp;
struct Sp { void *ptr; R *ref; };

typedef struct Src Src;
struct Src { u32 pad0; u32 pad4; Sp sp; };

class V {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
};

typedef struct B B;
struct B { u32 vt; u8 pad[0x130]; u32 m134; Src *f138; };

extern "C" void fn_801F75F0(const char *fmt, ...);
extern "C" u32 lbl_8_bss_10[];
extern "C" s32 lbl_8_bss_14;
extern "C" u32 lbl_8_bss_18[];
extern "C" u32 lbl_8_bss_1C[];
extern "C" u32 lbl_8_bss_24[];
extern "C" void *lbl_8_bss_28[];
extern "C" void *lbl_8_bss_2C;
extern "C" u32 lbl_8_bss_30[];
extern "C" u32 lbl_8_bss_34;
extern "C" char lbl_8_rodata_304[];
extern "C" char lbl_8_rodata_330[];
extern "C" char lbl_8_rodata_364[];
extern "C" {
extern void fn_8_39790(void *out, void *c, void *key);
extern void *fn_801EF850(void *a, s32 b, u32 *c, u32 *d, s32 e);
extern void fn_8_4E02C(void);
extern u32 lbl_8_data_13A4;
extern u32 lbl_8_data_FF0;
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

static inline void sp_dtor(Sp *p)
{
    if (p->ref != NULL) {
        if (--p->ref->cnt == 0) {
            lwfree(p->ref);
            if (p->ptr != NULL) {
                ((Del *)p->ptr)->d0(1);
            }
        }
        p->ref = (R *)NULL;
        p->ptr = (void *)NULL;
    }
}

extern "C" void fn_8_27240(B *arg0)
{
    Sp t;
    Sp *pt;
    V *v;
    u32 q;
    u32 out;

    pt = &t;
    t = arg0->f138->sp;
    if (pt->ref != NULL) {
        pt->ref->cnt++;
    }
    q = (u32)arg0->f138;
    fn_8_39790(&out, (void *)&arg0->m134, &q);
    v = (V *)fn_801EF850(t.ptr, 0, &lbl_8_data_13A4, &lbl_8_data_FF0, 0);
    if (v != NULL) {
        v->v8();
        fn_8_4E02C();
    }
    sp_dtor(&t);
}
