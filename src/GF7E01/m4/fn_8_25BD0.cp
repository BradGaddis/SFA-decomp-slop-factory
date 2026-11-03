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
extern void *fn_8_4AB4(u32 n);
extern void fn_8_7634(void *out, void *src);
extern void fn_8_4131C(void *out, void *a, void *b, void *c);
extern char lbl_8_data_1334[];
extern char lbl_8_data_128C[];
extern char lbl_8_data_1D68[];
struct X { virtual ~X(); void *f4; u8 f8; void *fc; void *f10; void *f14; void *f18; void *f1c; void *f20; void *f24; };
struct Pair { void *obj; u32 *ctrl; };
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

extern "C" void fn_8_25BD0(u8 *self, void *arg1)
{
    X *n = (X *)fn_8_4AB4(0x28);
    void *it;
    u32 out;
    Pair tmp;

    if (n != 0) {
        *(void **)n = (void *)lbl_8_data_1334;
        *(void **)n = (void *)lbl_8_data_128C;
        n->f4 = 0;
        *(void **)n = (void *)lbl_8_data_1D68;
        n->f8 = 0;
        n->fc = self;
        n->f10 = arg1;
        n->f14 = 0;
        n->f18 = 0;
        n->f1c = 0;
        n->f20 = 0;
        n->f24 = 0;
        n->f20 = 0;
    }
    fn_8_7634(&tmp, n);
    it = self + 0x138;
    fn_8_4131C(&out, self + 0x134, &it, &tmp);
    if (tmp.ctrl != 0) {
        if (--*tmp.ctrl == 0) {
            lwfree(tmp.ctrl);
            delete (X *)tmp.obj;
        }
        tmp.ctrl = 0;
        tmp.obj = 0;
    }
}
