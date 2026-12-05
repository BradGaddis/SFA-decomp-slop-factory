#include "types.h"

typedef struct Blk Blk;
struct Blk {
    Blk *prev;
    Blk *next;
    u32 idx;
    u32 pool;
};

typedef struct Obj Obj;
struct Obj {
    u32 v0;
    u32 v1;
    void *blk;
};

typedef struct Rec Rec;
struct Rec {
    u32 w[14];
};

extern void fn_801F75F0(const char *fmt, ...);
extern void fn_801F7510(void *arg0, char *fmt, ...);
extern void abort(void);
extern void fn_8_87C0(Obj *obj, s16 arg1);
extern M2C_UNK __files;
extern u32 lbl_8_bss_10[];
extern s32 lbl_8_bss_14;
extern u32 lbl_8_bss_18[];
extern u32 lbl_8_bss_1C[];
extern u32 lbl_8_bss_20;
extern u32 lbl_8_bss_24[];
extern void *volatile lbl_8_bss_28;
extern void *lbl_8_bss_2C;
extern u32 lbl_8_bss_30;
extern u32 lbl_8_bss_34;
extern char lbl_8_rodata_284[];
extern char lbl_8_rodata_2A0[];
extern char lbl_8_rodata_2D0[];
extern char lbl_8_rodata_B70[];

void fn_8_3E9E0(Obj *arg0, u32 arg1) {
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
    Obj sp;
    u32 total;
    u32 i;
    u32 c;
    Blk *b;
    Blk **pp;
    u32 end;
    u8 *dst;
    u8 *src;
    u32 cnt;
    u32 n;

    if (arg1 <= arg0->v0) {
        return;
    }
    shift = lbl_8_bss_30;
    total = 0;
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
    if (arg1 > total + lbl_8_bss_1C[0]) {
        fn_801F7510((u8 *)&__files + 0xA0, lbl_8_rodata_B70);
        abort();
    }
    req = arg1 * 0x38;
    sp.v0 = 0;
    sp.v1 = 0;
    sp.blk = 0;
    if (req == 0) {
        fn_801F75F0(lbl_8_rodata_284);
        dst = 0;
        goto out;
    }
    shift = lbl_8_bss_30;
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
                dst = 0;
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
        dst = 0;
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
    dst = (u8 *)blk + 0x10;
    blk->prev = (Blk *)lbl_8_bss_2C;
    lbl_8_bss_2C = blk;
    blk->pool = 0;
out:
    sp.blk = dst;
    sp.v0 = arg1;
    {
        u8 *e = (u8 *)arg0->blk + arg0->v1 * 0x38;
        u8 *s = (u8 *)arg0->blk;
        u8 *d = dst;
        while (s < e) {
            if (d != 0) {
                ((u32 *)d)[0] = ((u32 *)s)[0];
                ((u32 *)d)[1] = ((u32 *)s)[1];
                ((u32 *)d)[2] = ((u32 *)s)[2];
                ((u32 *)d)[3] = ((u32 *)s)[3];
                ((u32 *)d)[4] = ((u32 *)s)[4];
                ((u32 *)d)[5] = ((u32 *)s)[5];
                ((u32 *)d)[6] = ((u32 *)s)[6];
                ((u32 *)d)[7] = ((u32 *)s)[7];
                ((u32 *)d)[8] = ((u32 *)s)[8];
                ((u32 *)d)[9] = ((u32 *)s)[9];
                ((u32 *)d)[10] = ((u32 *)s)[10];
                ((u32 *)d)[11] = ((u32 *)s)[11];
                ((u32 *)d)[12] = ((u32 *)s)[12];
                ((u32 *)d)[13] = ((u32 *)s)[13];
            }
            s += 0x38;
            d += 0x38;
            sp.v1++;
        }
    }
    if (&sp != arg0) {
        void *tp;
        tp = (void *)sp.v0;
        sp.v0 = arg0->v0;
        arg0->v0 = (u32)tp;
        tp = sp.blk;
        sp.blk = arg0->blk;
        arg0->blk = tp;
        tp = (void *)sp.v1;
        sp.v1 = arg0->v1;
        arg0->v1 = (u32)tp;
    }
    fn_8_87C0(&sp, -1);
}
