#include "types.h"

typedef struct Blk Blk;
struct Blk {
    Blk *prev;
    Blk *next;
    u32 idx;
    s32 pool;
};

extern void fn_801F75F0(const char *fmt, ...);
extern void *fn_801EF850(u32 a, u32 b, void *c, void *d, u32 e);
extern f32 fn_8_2FB4(void *self, s32 arg);
extern u8 lbl_8_data_A40;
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
        b->next = NULL;
        b->prev = (Blk *)lbl_8_bss_28[0];
        lbl_8_bss_28[0] = b;
    } else {
        b->prev = ((Blk **)lbl_8_bss_24[0])[b->idx];
        ((Blk **)lbl_8_bss_24[0])[b->idx] = b;
    }
}

typedef f32 (*VFn)(void *, s32);

static inline f32 destroy_neg(void *p)
{
    return ((VFn)(*(void **)((u8 *)*(void **)((u8 *)p + 4) + 8)))(p, -1);
}

void fn_8_4E5C(u8 *arg0)
{
    void *base = &lbl_8_data_A40;
    void *p28;
    void *p29;
    void *p30;
    void *p27;
    void *p26;

    p28 = *(void **)(arg0 + 0xD0);
    p29 = fn_801EF850(*(u32 *)(arg0 + 0xDC), 0, (u8 *)base + 0x30, base, 0);
    p30 = fn_801EF850(*(u32 *)(arg0 + 0xD4), 4, (u8 *)base + 0x4C, (u8 *)base + 0x38, 0);
    p27 = fn_801EF850(*(u32 *)(arg0 + 0xD8), 4, (u8 *)base + 0x68, (u8 *)base + 0x54, 0);
    p26 = fn_801EF850(*(u32 *)(arg0 + 0xE0), 4, (u8 *)base + 0x84, (u8 *)base + 0x70, 0);
    destroy_neg(p26);
    lwfree(p26);
    destroy_neg(p27);
    lwfree(p27);
    destroy_neg(p30);
    lwfree(p30);
    fn_8_2FB4(arg0, -1);
    lwfree(arg0);
    if (p29 != 0 && p29 != 0) {
        ((VFn)(*(void **)((u8 *)*(void **)p29 + 8)))(p29, 1);
    }
    if (p28 != 0) {
        ((VFn)(*(void **)((u8 *)*(void **)p28 + 8)))(p28, 1);
    }
}
