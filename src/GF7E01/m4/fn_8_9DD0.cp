#include "types.h"

typedef struct Blk Blk;
struct Blk {
    Blk *prev;
    Blk *next;
    u32 idx;
    s32 pool;
};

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
    virtual void v9();
};

typedef struct M M;
struct M { u32 f0; u32 f4; void *f8; };
typedef struct P P;
struct P { u32 vt; u32 pad[2]; M a; M b; };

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
extern u32 lbl_8_data_AFC;
extern u32 lbl_8_data_FA8;
extern void fn_8_7C48(void *self, s32 a);
extern void fn_8_40A6C(void *self);
extern void fn_8_409F4(void *self);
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

static inline void fn_8_9DD0_bd(void *p)
{
    if (p != NULL) {
        *(u32 **)p = &lbl_8_data_FA8;
    }
}

static inline void fn_8_9DD0_d3(P *o)
{
    if (&o->b != NULL) {
        fn_8_40A6C(&o->b);
        if (o->b.f8 != NULL) {
            lwfree(o->b.f8);
        }
    }
}

static inline void fn_8_9DD0_d2(P *o)
{
    if (&o->b != NULL) {
        fn_8_9DD0_d3(o);
    }
}

static inline void fn_8_9DD0_e3(P *o)
{
    if (&o->a != NULL) {
        fn_8_409F4(&o->a);
        if (o->a.f8 != NULL) {
            lwfree(o->a.f8);
        }
    }
}

static inline void fn_8_9DD0_e2(P *o)
{
    if (&o->a != NULL) {
        fn_8_9DD0_e3(o);
    }
}

extern "C" void *fn_8_9DD0(void *arg0, s16 arg1)
{
    P *o;

    o = (P *)arg0;
    if (arg0 != NULL) {
        *(u32 **)arg0 = &lbl_8_data_AFC;
        ((V *)arg0)->v9();
        fn_8_7C48((u8 *)arg0 + 0x24, -1);
        if (&o->b != NULL) {
            fn_8_9DD0_d2(o);
        }
        if (&o->a != NULL) {
            fn_8_9DD0_e2(o);
        }
        fn_8_9DD0_bd(arg0);
        if (arg1 > 0) {
            lwfree(arg0);
        }
    }
    return arg0;
}
