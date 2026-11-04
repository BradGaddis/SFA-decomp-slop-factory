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
    virtual bool v0();
    virtual bool v1();
    virtual bool v2();
    virtual bool v3();
    virtual bool v4();
    virtual bool v5();
    virtual bool v6();
    virtual bool v7();
    virtual bool v8();
    virtual bool v9();
    virtual bool v10();
    virtual bool v11();
    virtual bool v12();
    virtual bool v13();
    virtual bool v14();
    virtual bool v15();
    virtual bool v16();
    virtual bool v17();
    virtual bool v18();
    virtual bool v19();
    virtual bool v20();
    virtual bool v21();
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

extern "C" void fn_8_CE34(B *arg0)
{
    Sp t;
    Sp *pt;
    u32 q1, o1, q2, o2, q3, o3, q4, o4, q5, o5, q6, o6, q7, o7;

    pt = &t;
    q1 = (u32)arg0->f138;
    fn_8_39790(&o1, (void *)&arg0->m134, &q1);
    t = arg0->f138->sp;
    if (pt->ref != NULL) {
        pt->ref->cnt++;
    }
    q2 = (u32)arg0->f138;
    fn_8_39790(&o2, (void *)&arg0->m134, &q2);
    if (((V *)t.ptr)->v21()) {
        q3 = (u32)arg0->f138;
        fn_8_39790(&o3, (void *)&arg0->m134, &q3);
        q4 = (u32)arg0->f138;
        fn_8_39790(&o4, (void *)&arg0->m134, &q4);
        q5 = (u32)arg0->f138;
        fn_8_39790(&o5, (void *)&arg0->m134, &q5);
        q6 = (u32)arg0->f138;
        fn_8_39790(&o6, (void *)&arg0->m134, &q6);
    }
    q7 = (u32)arg0->f138;
    fn_8_39790(&o7, (void *)&arg0->m134, &q7);
    sp_dtor(&t);
}
