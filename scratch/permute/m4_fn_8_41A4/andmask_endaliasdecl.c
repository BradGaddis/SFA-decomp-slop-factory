#include "types.h"

typedef struct Blk Blk;
struct Blk {
    Blk *prev;
    Blk *next;
    u32 idx;
    u32 pool;
};

extern void fn_801F75F0(const char *fmt, ...);
extern u32 lbl_8_bss_10[];
extern s32 lbl_8_bss_14;
extern u32 lbl_8_bss_18[];
extern u32 lbl_8_bss_1C[];
extern u32 lbl_8_bss_20;
extern u32 lbl_8_bss_24[];
extern void *lbl_8_bss_28[];
extern void *lbl_8_bss_2C;
extern u32 lbl_8_bss_30[];
extern u32 lbl_8_bss_34;
extern char lbl_8_rodata_284[];
extern char lbl_8_rodata_2A0[];
extern char lbl_8_rodata_2D0[];

void *fn_8_41A4(u32 a0, u32 a1) {
    s32 idx;
    Blk *blk;
    u32 req;
    u32 arg = 0;
    u32 shift;
    u32 off;
    Blk *arr;
    Blk *base;
    u32 need;
    u32 rem;
    u32 sz;
    u32 aligned;
    u32 diff;
    u32 v;
    u32 *p;

    req = (a1 & 0xffffffff) + 4;
    if (req == 0) {
        fn_801F75F0(lbl_8_rodata_284);
        p = 0;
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
                p = 0;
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
    need += 0x10;
    if (need > lbl_8_bss_1C[0]) {
        blk = (Blk *)lbl_8_bss_28[0];
        while (blk != 0) {
            sz = blk->idx;
            aligned = (sz + 0xf) & ~0xfu;
            diff = aligned + 0x10 - need;
            if (diff == 0) {
                if (blk->next != 0) {
                    blk->next->prev = blk->prev;
                }
                if (blk->prev != 0) {
                    blk->prev->next = blk->next;
                }
                if (lbl_8_bss_28[0] == blk) {
                    lbl_8_bss_28[0] = blk->prev;
                }
                break;
            }
            if (diff > 0x10) {
                blk->idx = sz - need;
                blk = (Blk *)((u8 *)blk + diff);
                break;
            }
            blk = blk->prev;
        }
        if (blk != 0) {
            goto got;
        }
        fn_801F75F0(lbl_8_rodata_2D0, req);
        p = 0;
        goto out;
    }
    rem = lbl_8_bss_1C[0] - need;
    lbl_8_bss_1C[0] = rem;
    lbl_8_bss_18[0] += need;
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
    p = (u32 *)((u8 *)blk + 0x10);
    blk->prev = (Blk *)lbl_8_bss_2C;
    lbl_8_bss_2C = blk;
    blk->pool = 0;
out:
    *p = a1 + 4;
    return (char *)p + 4;
}
