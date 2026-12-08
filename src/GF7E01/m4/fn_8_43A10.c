#include "types.h"

typedef struct Blk Blk;
struct Blk {
    Blk *prev;
    Blk *next;
    u32 idx;
    s32 pool;
};

typedef struct R R;
struct R {
    u32 a;
    u32 b;
    void *mem;
};

typedef struct VObj VObj;
struct VObj {
    void **vtbl;
};

extern void fn_801F75F0(const char *fmt, ...);
extern void fn_8_271E0(void *out, void *in);
extern s32 fn_8_4A34C(void *p, s32 zero, s32 cur, void *mem, u32 a);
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

typedef R (*Fn58)(VObj *self);

u32 fn_8_43A10(u8 *arg0, VObj *arg1)
{
    u32 s;

    if (arg0[8] != 0) {
        R r;
        r = ((Fn58)arg1->vtbl[0x58 / 4])(arg1);
        s = 0;
        if (*(u32 *)(arg0 + 0x1C) == r.a) {
            if (fn_8_4A34C(arg0 + 0x1C, 0, *(s32 *)(arg0 + 0x1C), r.mem, r.a) == 0) {
                s = 1;
            }
        }
        if (r.mem != NULL) {
            lwfree(r.mem);
        }
        return s;
    }
    {
        R o;
        R r;
        fn_8_271E0(&o, arg0 + 0xC);
        r = ((Fn58)arg1->vtbl[0x58 / 4])(arg1);
        s = 0;
        if (*(u32 *)&o == r.a) {
            if (fn_8_4A34C(&o, 0, *(s32 *)&o, r.mem, r.a) == 0) {
                s = 1;
            }
        }
        if (r.mem != NULL) {
            lwfree(r.mem);
        }
        if (o.mem != NULL) {
            lwfree(o.mem);
        }
        return s;
    }
}