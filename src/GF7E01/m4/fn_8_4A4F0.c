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
    u32 *data;
} Vec;

extern void fn_801F75F0(const char *fmt, ...);
extern void fn_801F7510(void *arg0, char *fmt, ...);
extern void abort(void);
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
extern char lbl_8_rodata_E38[];

void fn_8_4A4F0(Vec *v, u32 *first, u32 *last) {
    s32 count;
    u32 total;
    u32 shift;
    u32 i;
    u32 c;
    Blk *b;
    Blk **pp;
    s32 idx;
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
    u32 req;
    u8 *newdata;
    u8 *old;
    u32 limit;
    Blk *base;
    Blk *blk;
    u32 n;
    u32 *d;
    u32 *s;
    u8 *end;

    count = (s32)(last - first);
    if (count > (s32)v->cap) {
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
            total += ((1u << (shift + 1)) + 0x10) * c;
            shift++;
        }
        total += lbl_8_bss_1C[0];
        if ((u32)count > total) {
            fn_801F7510((u8 *)&__files + 0xA0, lbl_8_rodata_E38);
            abort();
        }
        v->count = 0;
        old = (u8 *)v->data;
        if ((old != 0) && (old != 0)) {
            base = (Blk *)(old - 0x10);
            if (((u32)base & 0xf) != 0) {
                fn_801F75F0(lbl_8_rodata_304, old);
            } else if (base->pool != 0) {
                fn_801F75F0(lbl_8_rodata_330, base->pool, 0);
            } else {
              u32 b10 = lbl_8_bss_10[0];
              u32 endv = b10 + lbl_8_bss_14;
              if ((u32)old < b10 || (u32)old >= endv) {
                fn_801F75F0(lbl_8_rodata_364, b10, old, (u8 *)endv);
              } else {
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
                } else if ((u32)idx >= limit) {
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
            }
        }
        v->data = 0;
        v->cap = 0;
        req = (u32)count * 4;
        if (req == 0) {
            fn_801F75F0(lbl_8_rodata_284);
            newdata = 0;
            goto store;
        }
        shift = lbl_8_bss_30[0];
        vv = (req - 1) >> shift;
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
                    newdata = 0;
                    goto store;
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
                    blk = scan;
                    break;
                }
                if (diff > 0x10) {
                    scan->idx = sz - nreq;
                    blk = (Blk *)((u8 *)scan + diff);
                    break;
                }
                scan = scan->prev;
            }
            if (scan != 0) {
                goto got;
            }
            fn_801F75F0(lbl_8_rodata_2D0, req);
            newdata = 0;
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
            blk->idx = req;
        } else {
            blk->idx = idx;
        }
        blk->next = 0;
        if (lbl_8_bss_2C != 0) {
            ((Blk *)lbl_8_bss_2C)->next = blk;
        }
        newdata = (u8 *)blk + 0x10;
        blk->prev = (Blk *)lbl_8_bss_2C;
        lbl_8_bss_2C = blk;
        blk->pool = 0;
store:
        v->data = (u32 *)newdata;
        v->cap = (u32)count;
    }
    n = ((u32)((u8 *)last - (u8 *)first) + 3) >> 2;
    d = v->data;
    s = first;
    if (n != 0) {
        while (n-- != 0) {
            *d++ = *s++;
        }
    }
    v->count = (u32)count;
}
