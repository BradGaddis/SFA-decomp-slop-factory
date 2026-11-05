#include "types.h"

typedef struct Blk Blk;
struct Blk {
    Blk *prev;
    Blk *next;
    u32 idx;
    s32 pool;
};

class Del21CD4 {
public:
    virtual ~Del21CD4();
};

typedef struct R21CD4 R21CD4;
struct R21CD4 { s32 cnt; };

class Sp21CD4;
struct Out21CD4;

class V21CD4 {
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
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v15(const Out21CD4 &a, Sp21CD4 *b);
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual Out21CD4 v21(void *a);
};

struct Out21CD4 { u32 x[4]; };

class Sp21CD4 {
public:
    Del21CD4 *ptr;
    R21CD4 *ref;
    Sp21CD4() {}
    Sp21CD4(const Sp21CD4 &o);
    Sp21CD4 &operator=(const Sp21CD4 &o);
};

typedef struct Src21CD4 Src21CD4;
struct Src21CD4 { u32 pad0; u32 pad4; Sp21CD4 sp; };

struct B21CD4 {
    u32 vt;
    u8 pad[0xf8];
    void *f0xfc;
    u8 pad2[0x34];
    u32 m134;
    Src21CD4 *f138;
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
extern char lbl_8_data_1334[];
extern char lbl_8_data_128C[];
extern char lbl_8_data_1BD8[];
extern void fn_8_39790(void *a, void *b, void *c);
extern void fn_8_7634(void *a, void *b);
extern void *fn_8_4AB4(u32 n);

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

static inline void sp_dtor(Sp21CD4 *p)
{
    if (p->ref != NULL) {
        if (--p->ref->cnt == 0) {
            lwfree(p->ref);
            delete p->ptr;
        }
        p->ref = (R21CD4 *)NULL;
        p->ptr = (Del21CD4 *)NULL;
    }
}

inline Sp21CD4::Sp21CD4(const Sp21CD4 &o)
{
    ref = o.ref;
    ptr = o.ptr;
    if (ref != NULL) {
        ref->cnt++;
    }
}

inline Sp21CD4 &Sp21CD4::operator=(const Sp21CD4 &o)
{
    if (this != &o) {
        sp_dtor(this);
        ptr = o.ptr;
        ref = o.ref;
        if (ref != NULL) {
            ref->cnt++;
        }
    }
    return *this;
}

void fn_8_21CD4(B21CD4 *arg0, u8 arg1)
{
    Sp21CD4 t;
    Sp21CD4 u;
    u32 q1;
    u32 o1;
    u32 q2;
    u32 o2;

    fn_8_7634(&t, (void *)0);
    if (arg1) {
        t = arg0->f138->sp;
        q1 = (u32)arg0->f138;
        fn_8_39790(&o1, (void *)&arg0->m134, &q1);
    } else {
        Del21CD4 *n = (Del21CD4 *)fn_8_4AB4(8);
        if (n != NULL) {
            *(u32 **)n = (u32 *)lbl_8_data_1334;
            *(u32 **)n = (u32 *)lbl_8_data_128C;
            *(u32 *)((u8 *)n + 4) = 0;
            *(u32 **)n = (u32 *)lbl_8_data_1BD8;
        }
        Sp21CD4 t2;
        fn_8_7634(&t2, n);
        t = t2;
        sp_dtor((Sp21CD4 *)(void *)&t2);
    }
    u.ref = arg0->f138->sp.ref;
    u.ptr = arg0->f138->sp.ptr;
    if (u.ref != NULL) {
        u.ref->cnt++;
    }
    q2 = (u32)arg0->f138;
    fn_8_39790(&o2, (void *)&arg0->m134, &q2);
    Sp21CD4 tc(t);
    V21CD4 *v0 = (V21CD4 *)arg0->f0xfc;
    v0->v15(((V21CD4 *)u.ptr)->v21(arg0), &tc);
    sp_dtor((Sp21CD4 *)(void *)&tc);
    sp_dtor((Sp21CD4 *)(void *)&u);
    sp_dtor((Sp21CD4 *)(void *)&t);
}

}
