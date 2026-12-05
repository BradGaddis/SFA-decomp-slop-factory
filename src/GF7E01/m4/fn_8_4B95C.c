#include "types.h"

typedef struct Blk Blk;
struct Blk {
    Blk *prev;
    Blk *next;
    u32 idx;
    s32 pool;
};

typedef struct Vec {
    u32 cap;
    u32 count;
    u8 *data;
} Vec;

extern void fn_801F75F0(const char *fmt, ...);
extern void fn_801F7510(void *arg0, char *fmt, ...);
extern void abort(void);
extern void *memmove(void *dst, const void *src, u32 n);
extern void *memcpy(void *dst, const void *src, u32 n);
extern M2C_UNK __files;
extern u32 lbl_8_bss_10[];
extern s32 lbl_8_bss_14;
extern u32 lbl_8_bss_18[];
extern u32 lbl_8_bss_1C[];
extern u32 lbl_8_bss_20;
extern u32 lbl_8_bss_24[];
extern void *volatile lbl_8_bss_28;
extern void *lbl_8_bss_2C;
extern u32 lbl_8_bss_30[];
extern u32 lbl_8_bss_34;
extern char lbl_8_rodata_284[];
extern char lbl_8_rodata_2A0[];
extern char lbl_8_rodata_2D0[];
extern char lbl_8_rodata_304[];
extern char lbl_8_rodata_330[];
extern char lbl_8_rodata_364[];
extern char lbl_8_rodata_B50[];

void fn_8_4B95C(Vec *v, u8 *at, u32 n, u8 *src) {
    s32 idx;
    Blk *blk;
    u32 req;
    u32 shift;
    u32 off;
    Blk *arr;
    u32 need;
    u32 nreq;
    Blk *scan;
    u32 rem;
    u32 sz;
    u32 aligned;
    u32 diff;
    u32 vv;
    u32 total;
    u32 i;
    u32 c;
    Blk *b;
    Blk **pp;
    u8 *end;
    u8 *old;
    u8 *fill;
    u8 *data;
    u32 newcount;
    u32 newcap;
    u32 tail;
    u32 t;
    u32 limit;
    Blk *base;
    u32 size;

    if (n == 0) {
        return;
    }
    total = 0;
    shift = lbl_8_bss_30[0];
    pp = (Blk **)lbl_8_bss_24[0];
    for (i = 0; i < lbl_8_bss_34; i++) {
        b = *pp;
        c = 0;
        while (b != 0) {
            b = b->prev;
            c++;
        }
        pp++;
        total += ((1u << (++shift)) + 0x10) * c;
    }
    total += lbl_8_bss_1C[0];
    if (n > total) {
        fn_801F7510((u8 *)&__files + 0xA0, lbl_8_rodata_B50);
        abort();
    }
    if (v->count > total - n) {
        fn_801F7510((u8 *)&__files + 0xA0, lbl_8_rodata_B50);
        abort();
    }
    newcount = v->count + n;
    if (newcount <= v->cap) {
        end = v->data + v->count;
        tail = end - at;
        fill = src;
        t = (tail - n) - (u32)end;
        if (t <= (u32)src && (u32)src < (u32)end) {
            fill = src + n;
        }
        if (tail != 0) {
            memmove(at + n, at, tail);
        }
        {
            u8 *d = at;
            i = n;
            while (i-- != 0) {
                *d++ = *fill;
            }
        }
        v->count = newcount;
        return;
    }
    old = v->data;
    off = at - old;
    newcap = (v->cap != 0) ? v->cap : 1;
    c = total >> 1;
    while (newcount > newcap) {
        if (newcap < c) {
            newcap <<= 1;
        } else {
            newcap = total;
        }
    }
    if (newcap == 0) {
        fn_801F75F0(lbl_8_rodata_284);
        data = 0;
        goto store;
    }
    shift = lbl_8_bss_30[0];
    vv = (newcap - 1) >> shift;
    if (vv == 0) {
        idx = 0;
    } else {
        idx = 31 - __cntlzw(vv);
        if (idx >= (s32)lbl_8_bss_34) {
            idx = -1;
        }
    }
    if (idx != -1) {
        off = idx << 2;
        arr = (Blk *)lbl_8_bss_24[0];
        blk = *(Blk **)((u8 *)arr + off);
        if (blk != 0) {
            if ((u32)blk < lbl_8_bss_10[0]) {
                goto oob;
            }
            if ((u32)blk >= lbl_8_bss_10[0] + lbl_8_bss_14) {
oob:
                fn_801F75F0(lbl_8_rodata_2A0);
                data = 0;
                goto store;
            }
            *(Blk **)((u8 *)arr + off) = blk->prev;
            goto got;
        }
    }
    blk = (Blk *)lbl_8_bss_18[0];
    need = 1u << (shift + idx + 1);
    if (idx == -1) {
        need = (newcap + 0xf) & ~0xfu;
    }
    nreq = need + 0x10;
    if (nreq > lbl_8_bss_1C[0]) {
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
                if ((Blk *)lbl_8_bss_28 == scan) {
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
        fn_801F75F0(lbl_8_rodata_2D0, newcap);
        data = 0;
        goto store;
    }
    rem = lbl_8_bss_1C[0] - nreq;
    lbl_8_bss_1C[0] = rem;
    lbl_8_bss_18[0] += nreq;
    if (rem < lbl_8_bss_20) {
        lbl_8_bss_20 = rem;
    }
got:
    if (idx == -1) {
        blk->idx = newcap;
    } else {
        blk->idx = idx;
    }
    blk->next = 0;
    if (lbl_8_bss_2C != 0) {
        ((Blk *)lbl_8_bss_2C)->next = blk;
    }
    data = (u8 *)blk + 0x10;
    blk->prev = (Blk *)lbl_8_bss_2C;
    lbl_8_bss_2C = blk;
    blk->pool = 0;
store:
    v->data = data;
    if (n != 0) {
        {
            u8 *d = data + off;
            i = n;
            while (i-- != 0) {
                *d++ = *src;
            }
        }
    }
    if (old != 0) {
        memcpy(v->data, old, off);
        memcpy(v->data + off + n, old + off, (u32)(old + v->count) - (u32)(old + off));
        base = (Blk *)(old - 0x10);
        if (((u32)base & 0xf) != 0) {
            fn_801F75F0(lbl_8_rodata_304, old);
            goto done;
        }
        if (base->pool != 0) {
            fn_801F75F0(lbl_8_rodata_330, base->pool, 0);
            goto done;
        }
        end = (u8 *)(lbl_8_bss_10[0] + lbl_8_bss_14);
        if ((u32)old < lbl_8_bss_10[0] || (u32)old >= (u32)end) {
            fn_801F75F0(lbl_8_rodata_364, lbl_8_bss_10[0], old, end);
            goto done;
        }
        if (base->next != 0) {
            base->next->prev = base->prev;
        }
        if (base->prev != 0) {
            base->prev->next = base->next;
        }
        if ((Blk *)lbl_8_bss_2C == base) {
            lbl_8_bss_2C = base->prev;
        }
        limit = lbl_8_bss_34;
        idx = base->idx;
        size = (1u << (base->idx + lbl_8_bss_30[0] + 1)) + 0x10;
        if ((u32)idx >= limit) {
            size = ((idx + 0xf) & ~0xfu) + 0x10;
        }
        if ((Blk *)lbl_8_bss_18[0] == (Blk *)((u8 *)base + size)) {
            lbl_8_bss_18[0] = (u32)base;
            lbl_8_bss_1C[0] += size;
            goto done;
        }
        if ((u32)idx >= limit) {
            if (lbl_8_bss_28 != 0) {
                ((Blk *)lbl_8_bss_28)->next = base;
            }
            base->next = 0;
            base->prev = (Blk *)lbl_8_bss_28;
            lbl_8_bss_28 = base;
        } else {
            base->prev = ((Blk **)lbl_8_bss_24[0])[base->idx];
            ((Blk **)lbl_8_bss_24[0])[base->idx] = base;
        }
    }
done:
    v->count = newcount;
    v->cap = newcap;
}
