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

extern "C" void fn_8_39790(void *a, void *b, void *c);
extern "C" void *fn_8_39DA8(void *a);
extern "C" s32 fn_8_2BB0(void *a, s32 b, void *c);
extern "C" void fn_8_39BB0(void *a, s32 b);
extern "C" s32 fn_8_50610(void *a, s32 b);

class Cmd;

class Sp {
public:
    Cmd *obj;
    u32 *ctrl;
    Sp() { }
    Sp(const Sp &o)
    {
        obj = o.obj;
        ctrl = o.ctrl;
        if (ctrl != 0) {
            *ctrl += 1;
        }
    }
};

class Cmd {
public:
    virtual ~Cmd();
    virtual void c1();
    virtual void c2();
    virtual void c3();
    virtual void c4();
    virtual s32 c5();
    virtual void c6();
    virtual void c7();
    virtual void *c8();
    virtual void c9();
    virtual void c10();
    virtual void c11();
    virtual void c12();
    virtual void c13();
    virtual void c14();
    virtual void c15();
    virtual void c16();
    virtual void c17();
    virtual void c18();
    virtual void c19();
    virtual void c20(void *a);
    virtual void c21();
    virtual s32 c22();
};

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

static inline void sp_release(Sp *p)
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

typedef struct F138 {
    u8 pad[8];
    Cmd *obj;
    u32 *ctrl;
} F138;

typedef struct F148 {
    u8 pad[8];
    Cmd *obj;
} F148;

typedef struct Obj {
    u8 pad[4];
    u32 f04;
    u8 pad2[0x12C];
    u32 f134;
    F138 *f138;
    u8 pad3[0xC];
    F148 *f148;
} Obj;

extern "C" s32 fn_8_D61C(Obj *self)
{
    void *key;
    void *out;
    Sp sp;
    Sp *psp = &sp;
    void *tmp18[5];
    Cmd *obj3;
    struct Res { void *p; } res;
    void *r30;
    struct IdRes { s32 v; } ires;
    s32 id;
    s32 r31;

    F138 *f = self->f138;
    psp->obj = f->obj;
    psp->ctrl = f->ctrl;
    if (psp->ctrl != 0) {
        *psp->ctrl += 1;
    }
    key = *(void **)&self->f138;
    fn_8_39790(&out, &self->f134, &key);
    obj3 = ((F148 *)self->f148)->obj;
    res.p = obj3->c8();
    r30 = res.p;
    r31 = -1;
    if (psp->obj->c5() == 7) {
        (*(void (**)(void *, Cmd *))(*(u32 *)psp->obj + 0x58))(tmp18, psp->obj);
        ires.v = fn_8_2BB0((void *)self->f04, 0, fn_8_39DA8(tmp18));
        id = ires.v;
        fn_8_39BB0(tmp18, -1);
        if (id != -1 && r30 != NULL) {
            r31 = fn_8_50610(r30, id);
        }
    } else {
        r31 = psp->obj->c22() - 1;
    }
    sp_release(psp);
    return r31;
}
