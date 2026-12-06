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
extern "C" void fn_8_27C08(void *self, u32 a1, T16 *a2, s32 idx);
extern void fn_8_39790(void *out, void *a, void *b);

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

extern "C" void fn_8_274C8(u8 *self)
{
    u8 *p138 = self + 0x138;
    T16 x;
    volatile Sp A = *(Sp *)(*(u8 **)(self + 0x138) + 8);
    void *key1 = *(void **)p138;
    u32 out1;

    fn_8_39790(&out1, self + 0x134, &key1);

    volatile Sp B = *(Sp *)(*(u8 **)(self + 0x138) + 8);
    void *key2 = *(void **)p138;
    u32 out2;

    fn_8_39790(&out2, self + 0x134, &key2);

    volatile Sp C = *(Sp *)(*(u8 **)(self + 0x138) + 8);
    void *key3 = *(void **)p138;
    u32 out3;

    fn_8_39790(&out3, self + 0x134, &key3);

    Cmd *pa = A.obj;
    x = B.obj->c19(self);
    Cmd *pc = C.obj;
    fn_8_27C08(self, pc->c08(), &x, pa->c22());

    {
        Cmd *o;
        u32 *p = C.ctrl;
        if (p != 0) {
            if ((*p -= 1) == 0) {
                lwfree(p);
                o = C.obj;
                delete o;
            }
            C.ctrl = 0;
            C.obj = 0;
        }
    }
    {
        Cmd *o;
        u32 *p = B.ctrl;
        if (p != 0) {
            if ((*p -= 1) == 0) {
                lwfree(p);
                o = B.obj;
                delete o;
            }
            B.ctrl = 0;
            B.obj = 0;
        }
    }
    {
        Cmd *o;
        u32 *p = A.ctrl;
        if (p != 0) {
            if ((*p -= 1) == 0) {
                lwfree(p);
                o = A.obj;
                delete o;
            }
            A.ctrl = 0;
            A.obj = 0;
        }
    }
}
