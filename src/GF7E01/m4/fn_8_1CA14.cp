#include "types.h"

typedef struct Blk Blk;
struct Blk {
    Blk *prev;
    Blk *next;
    u32 idx;
    s32 pool;
};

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
extern "C" u32 lbl_8_data_1334[];
extern "C" u32 lbl_8_data_128C[];
extern "C" u32 lbl_8_data_1D68[];
extern void *fn_8_4AB4(u32 size);
extern void fn_8_39790(void *out, void *a, void *b);
extern void fn_8_4131C(void *out, void *a, void *b, void *c);
extern void fn_8_7634(void *out, u32 v);
extern void fn_8_3B768(void *a, void *b);
extern void fn_8_39BB0(void *a, s32 b);

class Handle {
public:
    u32 a;
    u32 b;
    u32 c;
    u32 d;
    u32 e;
    u32 f;
};

class Cmd {
public:
    virtual ~Cmd();
    virtual void d0();
    virtual void d1();
    virtual void d2();
    virtual void d3();
    virtual void d4();
    virtual char *d5();
    virtual void d6();
    virtual void d7();
    virtual void d8();
    virtual void d9();
    virtual void d10();
    virtual void d11();
    virtual void d12();
    virtual void d13();
    virtual void d14();
    virtual void d15();
    virtual void d16();
    virtual void d17();
    virtual void d18();
    virtual void d19(Handle *out);
    virtual void d20();
    virtual u32 d21();
};

class RefPtr { public: Cmd *obj; u32 *ctrl; RefPtr() { } RefPtr(const RefPtr &o) { ctrl = o.ctrl; obj = o.obj; if (o.ctrl != 0) { *o.ctrl += 1; } } };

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

static inline void sp_release(RefPtr *p)
{
    Cmd *o;
    if (p->ctrl != 0) {
        if ((*p->ctrl -= 1) == 0) {
            lwfree(p->ctrl);
            o = p->obj;
            delete o;
        }
        p->ctrl = 0;
        p->obj = 0;
    }
}

extern "C" void fn_8_1CA14(u8 *self)
{
    u32 *n;
    u8 *p138 = self + 0x138;
    volatile RefPtr sp = *(RefPtr *)(*(u8 **)(self + 0x138) + 8);
    void *it = *(void **)p138;
    RefPtr t;
    u32 out;
    void *it2;
    u32 out2;
    s8 created;
    Handle tmp;

    fn_8_39790(&out, self + 0x134, &it);
    created = 0;
    n = (u32 *)fn_8_4AB4(0x28);
    if (n != 0) {
        Cmd *o = sp.obj;
        ((void (*)(Handle *, Cmd *))((void **)*(void **)o)[0x58 / 4])(&tmp, o);
        n[0] = (u32)lbl_8_data_1334;
        n[0] = (u32)lbl_8_data_128C;
        n[1] = 0;
        n[0] = (u32)lbl_8_data_1D68;
        *((u8 *)n + 8) = 1;
        n[3] = 0;
        n[4] = (u32)-1;
        n[5] = 0;
        n[6] = 0;
        created = 1;
        fn_8_3B768((u8 *)n + 0x1c, &tmp);
    }
    fn_8_7634(&t, (u32)n);
    it2 = p138;
    fn_8_4131C(&out2, self + 0x134, &it2, &t);
    sp_release((RefPtr *)(void *)&t);
    if (created) {
        fn_8_39BB0(&tmp, -1);
    }
    {
        Cmd *o;
        u32 *p = sp.ctrl;
        if (p != 0) {
            if ((*p -= 1) == 0) {
                lwfree(p);
                o = sp.obj;
                delete o;
            }
            sp.ctrl = 0;
            sp.obj = 0;
        }
    }
}
