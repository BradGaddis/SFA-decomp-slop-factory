#include "types.h"

typedef struct { u32 a; u32 b; u32 c; u32 d; } T16;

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
extern "C" u8 lbl_8_data_1464[];
extern "C" u8 lbl_8_data_FF0[];
extern "C" void *fn_801EF850(void *a, s32 b, void *c, void *d, s32 e);
extern "C" void fn_8_39790(void *out, void *a, void *b);
extern "C" void fn_8_14BD0(void *out, void *a, void *b);
extern "C" s32 fn_8_13034(u8 *self, void *arg1, void *arg2, s32 arg3, u8 arg4);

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

class Sp;

class Cmd {
public:
    virtual ~Cmd();
    virtual void c01();
    virtual void c02();
    virtual void c03();
    virtual void c04();
    virtual int c05();
    virtual void c06();
    virtual void *c07();
    virtual s32 c08();
    virtual void c09();
    virtual void c10();
    virtual void c11();
    virtual void c12();
    virtual void c13();
    virtual void c14();
    virtual void c15();
    virtual void c16();
    virtual void c17();
    virtual void c18();
    virtual T16 c19(void *a1);
    virtual void c20();
    virtual void c21();
    virtual s32 c22();
    virtual void c23();
    virtual void c24();
    virtual void c25();
    virtual void c26(Cmd *a);
};

class Sp {
public:
    Cmd *obj;
    u32 *ctrl;
    Sp() { }
    Sp(const Sp &o) { ctrl = o.ctrl; obj = o.obj; if (o.ctrl != 0) { *o.ctrl += 1; } }
};

static inline void sp_release(Sp *p)
{
    Cmd *o;
    u32 *c = p->ctrl;
    if (c != 0) {
        if ((*c -= 1) == 0) {
            lwfree(c);
            o = p->obj;
            delete o;
        }
        p->ctrl = 0;
        p->obj = 0;
    }
}

static inline void sp_release_src(Sp *p)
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

static inline void sp_copy(Sp *d, const Sp *s)
{
    d->obj = s->obj;
    d->ctrl = s->ctrl;
    if (s->ctrl != 0) {
        *s->ctrl += 1;
    }
}

struct SpSet {
    u32 out;
    void *key;
    Sp P;
    Sp t;
    Sp R;
    Sp S;
    T16 x;
};

extern "C" s32 fn_8_142F0(u8 *self, s32 arg1)
{
    SpSet sp;
    s32 ret;

    sp_copy(&sp.S, (Sp *)(*(u8 **)(self + 0x138) + 8));
    sp.key = *(void **)(self + 0x138);
    fn_8_39790(&sp.out, self + 0x134, &sp.key);

    ((void (*)(T16 *, void *, void *))((void **)*(void **)sp.S.obj)[0x54 / 4])((T16 *)((u8 *)&sp + 0x28), sp.S.obj, self);
    fn_8_14BD0(&sp.t, self, &sp.x);

    sp_copy(&sp.R, &sp.t);
    sp_release_src(&sp.t);

    void *p = fn_801EF850(sp.R.obj, 0, lbl_8_data_1464, lbl_8_data_FF0, 0);

    sp_copy(&sp.P, (Sp *)(self + 0x10C));

    ret = fn_8_13034(self, &sp.P, p, arg1, 0);

    sp_release_src(&sp.P);
    sp_release(&sp.R);
    sp_release(&sp.S);
    return ret;
}
