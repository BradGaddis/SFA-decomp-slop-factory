#include "types.h"

typedef struct Blk Blk;
struct Blk {
    Blk *prev;
    Blk *next;
    u32 idx;
    s32 pool;
};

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

extern void fn_8_A744(void *ptr);
extern void *fn_8_B704(void *self);
extern void *fn_8_B4D0(void *self);
extern void fn_8_B4D8(void *a, void *b);
extern void fn_8_B314(void *heap, void *ptr, s32 n);
extern void *fn_8_B0C8(void *p, s16 n);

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

void fn_8_AB18(void *self, u32 *x)
{
    u32 *a;
    u32 *c;

    a = (u32 *)*x;
    if (a != 0) {
        c = (u32 *)*a;
        if (c != 0) {
            if (c[0] != 0) {
                fn_8_AB18(self, (u32 *)c[0]);
            }
            if (c[1] != 0) {
                fn_8_AB18(self, (u32 *)c[1]);
            }
            fn_8_B4D8(fn_8_B704(self), &c[3]);
            fn_8_B314(fn_8_B4D0(self), c, 1);
        }
        c = (u32 *)a[1];
        if (c != 0) {
            if (c[0] != 0) {
                fn_8_AB18(self, (u32 *)c[0]);
            }
            if (c[1] != 0) {
                fn_8_AB18(self, (u32 *)c[1]);
            }
            fn_8_B4D8(fn_8_B704(self), &c[3]);
            fn_8_B314(fn_8_B4D0(self), c, 1);
        }
        fn_8_B704(self);
        fn_8_B0C8((u8 *)a + 0xC, -1);
        fn_8_B4D0(self);
        fn_8_A744(a);
    }
    a = (u32 *)x[1];
    if (a != 0) {
        c = (u32 *)*a;
        if (c != 0) {
            if (c[0] != 0) {
                fn_8_AB18(self, (u32 *)c[0]);
            }
            if (c[1] != 0) {
                fn_8_AB18(self, (u32 *)c[1]);
            }
            fn_8_B4D8(fn_8_B704(self), &c[3]);
            fn_8_B314(fn_8_B4D0(self), c, 1);
        }
        c = (u32 *)a[1];
        if (c != 0) {
            if (c[0] != 0) {
                fn_8_AB18(self, (u32 *)c[0]);
            }
            if (c[1] != 0) {
                fn_8_AB18(self, (u32 *)c[1]);
            }
            fn_8_B4D8(fn_8_B704(self), &c[3]);
            fn_8_B314(fn_8_B4D0(self), c, 1);
        }
        fn_8_B704(self);
        fn_8_B0C8((u8 *)a + 0xC, -1);
        fn_8_B4D0(self);
        fn_8_A744(a);
    }
    if ((u8 *)x + 0xC != NULL && (u8 *)x + 0x10 != NULL && (u8 *)x + 0x20 != NULL) {
        if (*(void **)((u8 *)x + 0x24) != NULL) {
            if (--**(u32 ***)((u8 *)x + 0x24) == 0) {
                lwfree(*(void **)((u8 *)x + 0x24));
                if (*(void **)((u8 *)x + 0x20) != NULL) {
                    (*(void (**)(void *, s32))(**(u32 ***)((u8 *)x + 0x20) + 8))(*(void **)((u8 *)x + 0x20), 1);
                }
                *(u32 *)((u8 *)x + 0x24) = 0;
                *(u32 *)((u8 *)x + 0x20) = 0;
            }
        }
    }
    lwfree(x);
}
