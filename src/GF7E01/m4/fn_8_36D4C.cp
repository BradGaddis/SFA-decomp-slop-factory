#include "types.h"

typedef struct Blk Blk;
struct Blk {
    Blk *prev;
    Blk *next;
    u32 idx;
    s32 pool;
};

typedef struct M1 M1;
struct M1 { u32 f0; u32 f4; void *f8; };
typedef struct M2 M2;
struct M2 { u32 f0; void *f4; };
typedef struct P P;
struct P { u32 pad[8]; M1 m; M2 n; };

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
extern u32 lbl_8_data_1778;
extern void fn_8_4638(void *self, void *p);
extern void fn_8_426AC(void *self, void *ptr);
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

static inline void fn_8_36D4C_d1(P *o)
{
    if (&o->n != NULL) {
        if (o->n.f4 != NULL) {
            fn_8_426AC(&o->n, o->n.f4);
        }
    }
}

static inline void fn_8_36D4C_d0(P *o)
{
    if (&o->n != NULL) {
        fn_8_36D4C_d1(o);
    }
}

static inline void fn_8_36D4C_dtor3(P *o)
{
    if (&o->m != NULL) {
        if (o->m.f8 != NULL) {
            lwfree(o->m.f8);
        }
    }
}

static inline void fn_8_36D4C_dtor2(P *o)
{
    if (&o->m != NULL) {
        fn_8_36D4C_dtor3(o);
    }
}

extern "C" void *fn_8_36D4C(void *arg0, s16 arg1)
{
    P *o;

    o = (P *)arg0;
    if (arg0 != NULL) {
        *(u32 **)arg0 = &lbl_8_data_1778;
        fn_8_36D4C_d0(o);
        if (&o->m != NULL) {
            fn_8_36D4C_dtor2(o);
        }
        fn_8_4638(arg0, NULL);
        if (arg1 > 0) {
            lwfree((u8 *)arg0 - 4);
        }
    }
    return arg0;
}
