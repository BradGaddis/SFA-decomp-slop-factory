#include "types.h"

typedef struct Blk Blk;
struct Blk {
    Blk *prev;
    Blk *next;
    u32 idx;
    u32 pool;
};

typedef struct Buf {
    u32 size;
    u32 cap;
    u8 *data;
} Buf;

extern void fn_801F75F0(const char *fmt, ...);
extern void fn_801F7510(void *arg0, char *fmt, ...);
extern void abort(void);
extern void *memcpy(void *dst, const void *src, u32 n);
extern void fn_8_3B7D8(void *, void *);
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
extern char lbl_8_rodata_E58[];
extern char lbl_8_data_2633[];

void fn_8_4AA88(Buf *a, u32 nbytes, u8 flag) {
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
    u32 v;
    u32 *p;
    u32 spC;
    u32 sp8;
    u32 nb;
    u32 total;
    u32 i;
    u32 c;
    Blk *b;
    Blk **pp;
    u32 end;
    u32 limit;
    u8 *data;
    u8 *old;
    Blk *base;

    fn_8_3B7D8(&sp8, a);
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
    if (nbytes > total + (u32)(lbl_8_bss_1C[0] - 1)) {
        fn_801F7510((u8 *)&__files + 0xA0, lbl_8_rodata_E58);
        abort();
    }
    if (nbytes > a->cap) {
        spC = 3;
        p = (a->cap >= 3) ? &a->cap : &spC;
        nb = *p;
        while (nb < nbytes) {
            nb = (nb << 1) + 3 - ((nb << 1) & 2);
        }
        req = nb + 1;
        if (req == 0) {
            fn_801F75F0(lbl_8_rodata_284);
            data = 0;
            goto out;
        }
        shift = lbl_8_bss_30[0];
        v = (req - 1) >> shift;
        if (v == 0) {
            idx = 0;
        } else {
            idx = 31 - __cntlzw(v);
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
                    goto out;
                }
                *(Blk **)((u8 *)arr + off) = blk->prev;
                goto got;
            }
        }
        blk = (Blk *)lbl_8_bss_18[0];
        need = 1u << (shift + idx + 1);
        if (idx == -1) {
            need = (req + 0xf) & ~0xfu;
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
            fn_801F75F0(lbl_8_rodata_2D0, req);
            data = 0;
            goto out;
        }
        rem = lbl_8_bss_1C[0] - nreq;
        lbl_8_bss_1C[0] = rem;
        lbl_8_bss_18[0] += nreq;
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
        data = (u8 *)blk + 0x10;
        blk->prev = (Blk *)lbl_8_bss_2C;
        lbl_8_bss_2C = blk;
        blk->pool = 0;
out:
        if (a->data != 0) {
            if (flag != 0) {
                memcpy(data, a->data, a->size);
            }
            old = a->data;
            if (old == 0) {
                goto store;
            }
            base = (Blk *)(old - 0x10);
            if (((u32)base & 0xf) != 0) {
                fn_801F75F0(lbl_8_rodata_304, old);
                goto store;
            }
            if (base->pool != 0) {
                fn_801F75F0(lbl_8_rodata_330, base->pool, 0);
                goto store;
            }
            end = lbl_8_bss_10[0] + lbl_8_bss_14;
            if ((u32)old < lbl_8_bss_10[0] || (u32)old >= end) {
                fn_801F75F0(lbl_8_rodata_364, lbl_8_bss_10[0], old, end);
                goto store;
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
            sz = (1u << (base->idx + lbl_8_bss_30[0] + 1)) + 0x10;
            if ((u32)idx >= limit) {
                sz = ((idx + 0xf) & ~0xfu) + 0x10;
            }
            if ((Blk *)lbl_8_bss_18[0] == (Blk *)((u8 *)base + sz)) {
                lbl_8_bss_18[0] = (u32)base;
                lbl_8_bss_1C[0] += sz;
                goto store;
            }
            if ((u32)idx >= limit) {
                if (lbl_8_bss_28 != 0) {
                    ((Blk *)lbl_8_bss_28)->next = base;
                }
                base->next = 0;
                base->prev = (Blk *)lbl_8_bss_28;
                lbl_8_bss_28 = base;
                goto store;
            }
            base->prev = ((Blk **)lbl_8_bss_24[0])[base->idx];
            ((Blk **)lbl_8_bss_24[0])[base->idx] = base;
        }
store:
        a->data = data;
        a->cap = nb;
    }
    if (a->data != 0) {
        a->data[nbytes] = lbl_8_data_2633[0];
    }
    a->size = nbytes;
}
