#include "types.h"

typedef struct Blk Blk;
struct Blk {
    Blk *prev;
    Blk *next;
    u32 idx;
    s32 pool;
};

class Cmd {
public:
    virtual ~Cmd();
    virtual void v1();
};

extern "C" void fn_801F75F0(const char *fmt, ...);
extern "C" void fn_801F7510(void *file, ...);
extern "C" void abort(void);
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
extern char lbl_8_rodata_B50[];
extern "C" void fn_8_49C7C(void *v);

static inline void lwfree(void *ptr)
{
    Blk *b;
    u32 idx;
    u32 size;
    u32 end;
    u32 limit;
    if (ptr == 0) {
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
    if (b->next != 0) {
        b->next->prev = b->prev;
    }
    if (b->prev != 0) {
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
        if (lbl_8_bss_28 != 0) {
            ((Blk *)lbl_8_bss_28)->next = b;
        }
        b->next = 0;
        b->prev = (Blk *)lbl_8_bss_28;
        lbl_8_bss_28 = b;
    } else {
        b->prev = ((Blk **)lbl_8_bss_24)[b->idx];
        ((Blk **)lbl_8_bss_24)[b->idx] = b;
    }
}

typedef struct Elem Elem;
struct Elem {
    u32 f00;
    u32 f04;
    u32 f08;
    u32 f0C;
    u32 f10;
    u32 f14;
    u32 f18;
    u32 f1C;
    u32 f20;
    u32 f24;
    u32 f28;
    u32 f2C;
    u32 f30;
    u32 f34;
};

static inline void copy_elem(Elem *d, const Elem *s)
{
    if (d != 0) {
        d->f00 = s->f00;
        d->f04 = s->f04;
        d->f08 = s->f08;
        d->f0C = s->f0C;
        d->f10 = s->f10;
        d->f14 = s->f14;
        d->f18 = s->f18;
        d->f1C = s->f1C;
        d->f20 = s->f20;
        d->f24 = s->f24;
        d->f28 = s->f28;
        d->f2C = s->f2C;
        d->f30 = s->f30;
        d->f34 = s->f34;
    }
}

typedef struct Vec Vec;
struct Vec {
    u32 cap;
    u32 count;
    Elem *data;
};

extern "C" void fn_8_87C0(Vec *v, s32 flag);

extern "C" void fn_8_3DE78(Vec *v, Elem *pos, u32 n, Elem *val)
{
    u32 shift;
    u32 total;
    u32 cnt;
    u32 i;
    u32 avail;
    u32 tail;
    u32 req;
    u32 v0;
    u32 need;
    u32 nreq;
    u32 rem;
    u32 sz;
    u32 aligned;
    u32 diff;
    u32 c;
    u32 newcap;
    s32 idx;
    Blk *blk;
    Blk *scan;
    Vec tmp;
    Elem *end;
    Elem *dst;
    Elem *src;
    Elem *p;

    if (n == 0) {
        return;
    }
    shift = lbl_8_bss_30;
    total = 0;
    for (i = 0; i < lbl_8_bss_34; i++) {
        cnt = 0;
        for (blk = (Blk *)lbl_8_bss_24[i]; blk != 0; blk = blk->prev) {
            cnt += 1;
        }
        total += ((1 << (shift + 1)) + 0x10) * cnt;
        shift += 1;
    }
    avail = total + lbl_8_bss_1C;
    if (n > avail || v->count > avail - n) {
        fn_801F7510(__files + 0xA0, lbl_8_rodata_B50);
        abort();
    }
    if (v->count + n <= v->cap) {
        end = v->data + v->count;
        tail = (u32)(end - pos);
        if (n > tail) {
            dst = end;
            while (tail < n) {
                copy_elem(dst, val);
                dst++;
                v->count += 1;
                n--;
            }
            src = pos;
            for (; src < end; src++, dst++) {
                copy_elem(dst, src);
                v->count += 1;
            }
        } else {
            c = n * 56;
            src = (Elem *)((u8 *)end - c);
            dst = end;
            for (; src < end; src++, dst++) {
                copy_elem(dst, src);
                v->count += 1;
            }
            c = (tail - n) * 8;
            if ((u32)((u8 *)end - c) <= (u32)val && (u32)val < (u32)end) {
                val = (Elem *)((u8 *)val + n * 56);
            }
            p = (Elem *)((u8 *)pos + c);
            while (p > pos) {
                p--;
                end--;
                *end = *p;
            }
        }
        p = pos;
        while (n != 0) {
            *p = *val;
            p++;
            n--;
        }
        return;
    }
    tmp.cap = 0;
    tmp.count = 0;
    tmp.data = 0;
    newcap = 1;
    if (v->cap != 0) {
        newcap = v->cap;
    }
    while (v->count + n > newcap) {
        if (newcap < (avail >> 1)) {
            newcap *= 2;
        } else {
            newcap = avail;
        }
    }
    req = newcap * 56;
    idx = 0;
    if (req == 0) {
        fn_801F75F0(lbl_8_rodata_284);
        tmp.data = 0;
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
        blk = (Blk *)lbl_8_bss_24[idx];
        if (blk != 0) {
            if ((u32)blk < lbl_8_bss_10) {
                goto oob;
            }
            if ((u32)blk >= lbl_8_bss_10 + lbl_8_bss_14) {
oob:
                fn_801F75F0(lbl_8_rodata_2A0);
                tmp.data = 0;
                goto out;
            }
            lbl_8_bss_24[idx] = blk->prev;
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
        while (scan != 0) {
            sz = scan->idx;
            aligned = (sz + 0xf) & ~0xfu;
            diff = aligned + 0x10 - nreq;
            if (diff == 0) {
                if (scan->next != 0) {
                    scan->next->prev = scan->prev;
                }
                if (scan->prev != 0) {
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
        if (blk != 0) {
            goto got;
        }
        fn_801F75F0(lbl_8_rodata_2D0);
        tmp.data = 0;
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
    blk->next = 0;
    if (lbl_8_bss_2C != 0) {
        ((Blk *)lbl_8_bss_2C)->next = blk;
    }
    tmp.data = (Elem *)((u8 *)blk + 0x10);
    blk->prev = (Blk *)lbl_8_bss_2C;
    lbl_8_bss_2C = blk;
    blk->pool = 0;
out:
    tmp.cap = newcap;
    src = v->data;
    dst = tmp.data;
    end = src + v->count;
    for (; src < pos; src++, dst++) {
        copy_elem(dst, src);
        tmp.count += 1;
    }
    for (c = n; c != 0; c--) {
        copy_elem(dst, val);
        dst++;
        tmp.count += 1;
    }
    for (; src < end; src++, dst++) {
        copy_elem(dst, src);
        tmp.count += 1;
    }
    if (&tmp != v) {
        c = tmp.cap;
        tmp.cap = v->cap;
        v->cap = c;
        src = tmp.data;
        tmp.data = v->data;
        v->data = src;
        c = tmp.count;
        tmp.count = v->count;
        v->count = c;
    }
    fn_8_87C0(&tmp, -1);
}
