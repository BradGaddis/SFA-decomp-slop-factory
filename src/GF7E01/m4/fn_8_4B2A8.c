#include "types.h"

typedef struct Blk Blk;
struct Blk {
    Blk *prev;
    Blk *next;
    u32 idx;
    s32 pool;
};

typedef struct Buf {
    u32 size;
    u32 cap;
    u8 *data;
} Buf;

extern void fn_801F75F0(const char *fmt, ...);
extern void fn_801F7510(void *arg0, char *fmt, ...);
extern void abort(void);
extern void *memmove(void *dst, const void *src, u32 n);
extern void *memcpy(void *dst, const void *src, u32 n);
extern void *memset(void *dst, int c, u32 n);
extern void fn_8_3B7D8(void *, void *);
extern M2C_UNK __files;
extern u32 lbl_8_bss_10;
extern s32 lbl_8_bss_14;
extern u32 lbl_8_bss_18;
extern u32 lbl_8_bss_1C;
extern u32 lbl_8_bss_20;
extern Blk **lbl_8_bss_24;
extern void *volatile lbl_8_bss_28;
extern void *lbl_8_bss_2C;
extern u32 lbl_8_bss_30;
extern u32 lbl_8_bss_34;
extern u8 lbl_8_data_2630;
extern u8 lbl_8_data_2631;
extern char lbl_8_rodata_284[];
extern char lbl_8_rodata_2A0[];
extern char lbl_8_rodata_2D0[];
extern char lbl_8_rodata_304[];
extern char lbl_8_rodata_330[];
extern char lbl_8_rodata_364[];
extern char lbl_8_rodata_E8C[];
extern char lbl_8_rodata_EB4[];

void *fn_8_4B2A8(Buf *v, u32 arg1, u32 arg2, u32 arg3, u8 arg4) {
    u32 sp14;
    u32 sp10;
    u32 spC;
    u32 sp8;
    u32 r26;
    u32 size;
    u32 new_size;
    u32 nb;
    u32 req;
    u32 m;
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
    u8 *newdata;
    u8 *old;
    u32 limit;
    Blk *base;

    sp8 = arg2;
    if (arg1 > v->size) {
        fn_801F7510((u8 *)&__files + 0xA0, lbl_8_rodata_E8C);
        abort();
    }
    {
        u32 *sel = &sp8;
        sp14 = v->size - arg1;
        if (sp14 < sp8) {
            sel = &sp14;
        }
        r26 = *sel;
    }
    fn_8_3B7D8(&sp10, v);
    total = 0;
    shift = lbl_8_bss_30;
    pp = lbl_8_bss_24;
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
    if (arg3 > total + (lbl_8_bss_1C - 1)) {
        goto fail;
    }
    size = v->size;
    fn_8_3B7D8(&spC, v);
    total = 0;
    shift = lbl_8_bss_30;
    pp = lbl_8_bss_24;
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
    if ((size - r26) > ((total + (lbl_8_bss_1C - 1)) - arg3)) {
        goto fail;
    }
    goto ok;
fail:
    fn_801F7510((u8 *)&__files + 0xA0, lbl_8_rodata_EB4);
    abort();
ok:
    new_size = arg3 + (v->size - r26);
    if (new_size > v->cap) {
        req = (new_size + 3) - (new_size & 3);
        nb = req + 1;
        if (nb == 0) {
            fn_801F75F0(lbl_8_rodata_284);
            newdata = 0;
        } else {
            vv = req >> lbl_8_bss_30;
            if (vv == 0) {
                idx = 0;
            } else {
                idx = 31 - __cntlzw(vv);
                if (idx >= (s32)lbl_8_bss_34) {
                    idx = -1;
                }
            }
            if (idx != -1) {
                b = lbl_8_bss_24[idx];
                if (b != 0) {
                    if ((u32)b < lbl_8_bss_10) {
                        goto oob;
                    }
                    if ((u32)b >= lbl_8_bss_10 + lbl_8_bss_14) {
oob:
                        fn_801F75F0(lbl_8_rodata_2A0);
                        newdata = 0;
                        goto store;
                    }
                    lbl_8_bss_24[idx] = b->prev;
                    goto got;
                }
            }
            b = (Blk *)lbl_8_bss_18;
            need = 1u << (lbl_8_bss_30 + (idx + 1));
            if (idx == -1) {
                need = (nb + 0xf) & ~0xfu;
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
                b = scan;
                if (b != 0) {
                    goto got;
                }
                fn_801F75F0(lbl_8_rodata_2D0, nb);
                newdata = 0;
                goto store;
            }
            rem = lbl_8_bss_1C - nreq;
            lbl_8_bss_1C = rem;
            lbl_8_bss_18 += nreq;
            if (rem < lbl_8_bss_20) {
                lbl_8_bss_20 = rem;
            }
got:
            if (idx == -1) {
                b->idx = nb;
            } else {
                b->idx = idx;
            }
            b->next = 0;
            if (lbl_8_bss_2C != 0) {
                ((Blk *)lbl_8_bss_2C)->next = b;
            }
            newdata = (u8 *)b + 0x10;
            b->prev = (Blk *)lbl_8_bss_2C;
            lbl_8_bss_2C = b;
            b->pool = 0;
store:
            ;
        }
        old = v->data;
        if (old != 0) {
            memcpy(newdata, old, arg1);
        }
        if (arg3 != 0) {
            memset(newdata + arg1, arg4, arg3);
        }
        old = v->data;
        if (old != 0) {
            memcpy(newdata + (arg1 + arg3), old + (arg1 + r26), v->size - (arg1 + r26));
        }
        newdata[new_size] = lbl_8_data_2630;
        old = v->data;
        if (old != 0) {
            base = (Blk *)(old - 0x10);
            if (((u32)base & 0xf) != 0) {
                fn_801F75F0(lbl_8_rodata_304, old);
            } else if (base->pool != 0) {
                fn_801F75F0(lbl_8_rodata_330, base->pool, 0);
            } else if ((u32)old < lbl_8_bss_10 || (u32)old >= lbl_8_bss_10 + lbl_8_bss_14) {
                fn_801F75F0(lbl_8_rodata_364, lbl_8_bss_10, old, (u8 *)(lbl_8_bss_10 + lbl_8_bss_14));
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
                sz = (1u << (base->idx + lbl_8_bss_30 + 1)) + 0x10;
                if ((u32)idx >= limit) {
                    sz = ((idx + 0xf) & ~0xfu) + 0x10;
                }
                if ((u32)lbl_8_bss_18 == (u32)(sz + (u32)base)) {
                    lbl_8_bss_18 = (u32)base;
                    lbl_8_bss_1C += sz;
                } else if ((u32)idx >= limit) {
                    if (lbl_8_bss_28 != 0) {
                        ((Blk *)lbl_8_bss_28)->next = base;
                    }
                    base->next = 0;
                    base->prev = (Blk *)lbl_8_bss_28;
                    lbl_8_bss_28 = base;
                } else {
                    base->prev = lbl_8_bss_24[base->idx];
                    lbl_8_bss_24[base->idx] = base;
                }
            }
        }
        v->data = newdata;
        v->cap = req;
        v->size = new_size;
    } else {
        old = v->data;
        if (old != 0) {
            memmove(old + arg1 + arg3, old + arg1 + r26, v->size - (arg1 + r26));
            if (arg3 != 0) {
                memset(v->data + arg1, arg4, arg3);
            }
            v->data[new_size] = lbl_8_data_2631;
            v->size = new_size;
        }
    }
    return v;
}
