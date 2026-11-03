#include "types.h"

typedef struct Blk Blk;
struct Blk {
    Blk *prev;
    Blk *next;
    u32 idx;
    s32 pool;
};

typedef struct M4638 M4638;
struct M4638 { u32 f0; void *f4; };
typedef struct P4638 P4638;
struct P4638 { u32 pad[2]; M4638 m; };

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
extern u32 lbl_8_data_11E4;
extern u32 lbl_8_data_128C;
extern u32 lbl_8_data_1334;
extern void fn_8_B728(void *self, void *p);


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

static inline void fn_8_4638_dtor2(void *o)
{
    if (&((P4638 *)o)->m != NULL) {
        if (((P4638 *)o)->m.f4 != NULL) {
            fn_8_B728((u8 *)o + 0x08, ((P4638 *)o)->m.f4);
        }
    }
}

static inline void fn_8_4638_dtor1(P4638 *o)
{
    if (&o->m != NULL) {
        fn_8_4638_dtor2((void *)o);
    }
}

static inline void fn_8_4638_base2(void *p)
{
    if (p != NULL) {
        *(u32 **)p = &lbl_8_data_1334;
    }
}

static inline void fn_8_4638_base1(void *p)
{
    if (p != NULL) {
        *(u32 **)p = &lbl_8_data_128C;
        fn_8_4638_base2(p);
    }
}

void *fn_8_4638(void *arg0, s16 arg1)
{
    if (arg0 != NULL) {
        *(u32 **)arg0 = &lbl_8_data_11E4;
        fn_8_4638_dtor1((P4638 *)arg0);
        fn_8_4638_base1(arg0);
        if (arg1 > 0) {
            lwfree((u8 *)arg0 - 4);
        }
    }
    return arg0;
}

}
