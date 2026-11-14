#include "types.h"

typedef struct Blk Blk;
struct Blk {
    Blk *prev;
    Blk *next;
    u32 idx;
    s32 pool;
};

typedef struct NVt NVt;
struct NVt {
    u8 pad00[8];
    void (*f08)(void *, s32);
};

typedef struct XVt XVt;
struct XVt {
    u8 pad00[0x1C];
    void (*f1C)(void *, void *);
};

typedef struct Obj Obj;
struct Obj {
    u8 pad00[8];
    NVt *vt08;   /* 0x08 */
    u8 pad0C[0x04];
    void *f10;   /* 0x10 */
    u8 pad14[0xFC];
    u32 f110;    /* 0x110 */
};

extern void fn_801F75F0(const char *fmt, ...);
extern void fn_8_4E9A8(u8 *self, s32 i);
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
    keep the source, add -opt nocse so limit is reloaded per chain {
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

void fn_8_93B4(void *arg0, Obj *arg1)
{
    void *n;
    u8 *p;
    void *q;

    fn_8_4E9A8((u8 *)arg1, 1);
    n = arg1->f10;
    arg1->vt08->f08(arg1, -1);
    p = *(u8 **)((u8 *)arg0 + 4);
    if ((*(u32 *)(*(u8 **)(p + 0xc) + 0x28) & 1) && arg1->f110 != 0) {
        q = *(void **)(p + 0xdc);
        (*(XVt *const *)q)->f1C(q, arg1);
    }
    if (n != NULL) {
        (*(NVt *const *)n)->f08(n, 1);
    }
    lwfree(arg1);
}
