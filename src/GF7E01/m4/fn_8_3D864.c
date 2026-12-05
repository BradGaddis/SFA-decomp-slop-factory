#include "types.h"

typedef struct Blk Blk;
struct Blk {
    Blk *prev;
    Blk *next;
    u32 idx;
    s32 pool;
};

typedef struct Elem Elem;
struct Elem {
    u32 f00;
    u32 f04;
    void *vt;
    u32 f0C;
    u32 f10;
    u32 f14;
    u32 f18;
    u32 f1C;
    u8 f20;
    u32 f24;
    u32 f28;
    u32 f2C;
};

typedef struct Vec Vec;
struct Vec {
    u32 cap;
    u32 count;
    Elem *data;
    Elem *base;
};

typedef f32 (*VFn)(void *, s32);

extern void fn_801F75F0(const char *fmt, ...);
extern void fn_801F7510(void *file, ...);
extern void abort(void);

extern u8 __files[];
extern u32 lbl_8_bss_10;
extern s32 lbl_8_bss_14;
extern u32 lbl_8_bss_18;
extern u32 lbl_8_bss_1C;
extern u32 lbl_8_bss_20;
extern void **lbl_8_bss_24;
extern void *lbl_8_bss_28;
extern void *lbl_8_bss_2C;
extern u32 lbl_8_bss_30;
extern u32 lbl_8_bss_34;
extern char lbl_8_rodata_284[];
extern char lbl_8_rodata_2A0[];
extern char lbl_8_rodata_2D0[];
extern char lbl_8_rodata_304[];
extern char lbl_8_rodata_330[];
extern char lbl_8_rodata_364[];
extern char lbl_8_rodata_B70[];
extern u8 lbl_8_data_994[];
extern u8 lbl_8_data_9A0[];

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
    end = lbl_8_bss_10 + lbl_8_bss_14;
    if ((u32)ptr < lbl_8_bss_10 || (u32)ptr >= end) {
        fn_801F75F0(lbl_8_rodata_364, lbl_8_bss_10, ptr, end);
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
    size = (1u << (b->idx + lbl_8_bss_30 + 1)) + 16;
    if (idx >= limit) {
        size = ((idx + 0xf) & ~0xfu) + 16;
    }
    if ((Blk *)lbl_8_bss_18 == (Blk *)((u8 *)b + size)) {
        lbl_8_bss_18 = (u32)b;
        lbl_8_bss_1C += size;
        return;
    }
    if (idx >= limit) {
        if (lbl_8_bss_28 != NULL) {
            ((Blk *)lbl_8_bss_28)->next = b;
        }
        b->next = NULL;
        b->prev = (Blk *)lbl_8_bss_28;
        lbl_8_bss_28 = b;
    } else {
        b->prev = ((Blk **)lbl_8_bss_24)[b->idx];
        ((Blk **)lbl_8_bss_24)[b->idx] = b;
    }
}

static inline void copy_elem(Elem *d, Elem *s)
{
    d->vt = (void *)&lbl_8_data_9A0;
    d->f00 = s->f00;
    d->f04 = s->f04;
    d->vt = (void *)&lbl_8_data_994;
    d->f0C = s->f0C;
    d->f10 = s->f10;
    d->f14 = s->f14;
    d->f18 = s->f18;
    d->f1C = s->f1C;
    d->f20 = s->f20;
    d->f24 = s->f24;
    d->f28 = s->f28;
    d->f2C = s->f2C;
}

static inline void swap_vec(Vec *a, Vec *b)
{
    u32 c;
    if (a != b) {
        c = b->cap;
        b->cap = a->cap;
        a->cap = c;
        c = b->count;
        b->count = a->count;
        a->count = c;
        c = (u32)b->data;
        b->data = a->data;
        a->data = (Elem *)c;
    }
}

void fn_8_3D864(Vec *v, u32 n) {
    u32 shift;
    u32 total;
    u32 cnt;
    u32 i;
    u32 req;
    u32 v0;
    u32 need;
    u32 nreq;
    u32 rem;
    u32 sz;
    u32 aligned;
    u32 diff;
    s32 idx;
    Blk *blk;
    Blk *scan;
    Blk *arr;
    Vec tmp;
    Elem *src;
    Elem *dst;
    Elem *end;
    Elem *p;
    Elem *data;
    Elem *base;

    if (n <= v->cap) {
        return;
    }
    shift = lbl_8_bss_30;
    total = 0;
    for (i = 0; i < lbl_8_bss_34; i++) {
        cnt = 0;
        for (blk = (Blk *)lbl_8_bss_24[i]; blk != NULL; blk = blk->prev) {
            cnt += 1;
        }
        total += ((1 << (shift + 1)) + 0x10) * cnt;
        shift += 1;
    }
    if (n > total + lbl_8_bss_1C) {
        fn_801F7510(__files + 0xA0, lbl_8_rodata_B70);
        abort();
    }
    req = n * 0x30;
    idx = 0;
    tmp.cap = 0;
    tmp.count = 0;
    tmp.data = NULL;
    if (req == 0) {
        fn_801F75F0(lbl_8_rodata_284);
        data = NULL;
        goto out;
    }
    shift = lbl_8_bss_30;
    v0 = (req - 1) >> shift;
    if (v0 != 0) {
        idx = 31 - CLZ(v0);
        if (idx >= (s32)lbl_8_bss_34) {
            idx = -1;
        }
    }
    if (idx != -1) {
        arr = (Blk *)lbl_8_bss_24[idx];
        if (arr != NULL) {
            if ((u32)arr < lbl_8_bss_10) {
                goto oob;
            }
            if ((u32)arr >= lbl_8_bss_10 + lbl_8_bss_14) {
oob:
                fn_801F75F0(lbl_8_rodata_2A0);
                data = NULL;
                goto out;
            }
            lbl_8_bss_24[idx] = arr->prev;
            blk = arr;
            goto got;
        }
    }
    blk = (Blk *)lbl_8_bss_18;
    need = 1u << (shift + idx + 1);
    if (idx == -1) {
        need = (req + 0xf) & ~0xfu;
    }
    nreq = need + 0x10;
    if (nreq > lbl_8_bss_1C) {
        scan = (Blk *)lbl_8_bss_28;
        while (scan != NULL) {
            sz = scan->idx;
            aligned = (sz + 0xf) & ~0xfu;
            diff = aligned + 0x10 - nreq;
            if (diff == 0) {
                if (scan->next != NULL) {
                    scan->next->prev = scan->prev;
                }
                if (scan->prev != NULL) {
                    scan->prev->next = scan->next;
                }
                if (lbl_8_bss_28 == scan) {
                    lbl_8_bss_28 = scan->prev;
                }
                break;
            }
            if (diff > 0x10) {
                scan->idx = sz - nreq;
                scan = (Blk *)((u8 *)scan + diff);
                break;
            }
            scan = scan->prev;
        }
        blk = scan;
        if (blk != NULL) {
            goto got;
        }
        fn_801F75F0(lbl_8_rodata_2D0, req);
        data = NULL;
        goto out;
    }
    rem = lbl_8_bss_1C - nreq;
    lbl_8_bss_1C = rem;
    lbl_8_bss_18 += nreq;
    if (rem < lbl_8_bss_20) {
        lbl_8_bss_20 = rem;
    }
got:
    if (idx == -1) {
        blk->idx = req;
    } else {
        blk->idx = idx;
    }
    blk->next = NULL;
    if (lbl_8_bss_2C != NULL) {
        ((Blk *)lbl_8_bss_2C)->next = blk;
    }
    data = (Elem *)((u8 *)blk + 0x10);
    blk->prev = (Blk *)lbl_8_bss_2C;
    lbl_8_bss_2C = blk;
    blk->pool = 0;
out:
    tmp.data = data;
    tmp.cap = n;
    src = v->data;
    end = (Elem *)((u8 *)src + (v->count * 0x30));
    for (dst = tmp.data; src < end; src++, dst++) {
        if (dst != NULL) {
            copy_elem(dst, src);
        }
        tmp.count += 1;
    }
    swap_vec(v, &tmp);
    base = tmp.data;
    p = (Elem *)((u8 *)base + (tmp.count * 0x30));
    while ((int *)p > (int *)base) {
        p = (Elem *)((u8 *)p - 0x30);
        ((VFn)(*(void **)((u8 *)(*(void **)((u8 *)p + 8)) + 8)))(p, -1);
    }
    tmp.count = 0;
    if (tmp.data != NULL) {
        lwfree(tmp.data);
    }
}
