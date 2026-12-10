#include "types.h"

typedef struct Blk Blk;
struct Blk {
    Blk *prev;
    Blk *next;
    u32 idx;
    s32 pool;
};

extern "C" {
extern "C" void fn_801F75F0(const char *fmt, ...);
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
extern char lbl_8_rodata_2A0[];
extern char lbl_8_rodata_2D0[];

extern char lbl_8_data_FA8[];
extern char lbl_8_data_AFC[];
extern char lbl_8_data_BB8[];
extern char lbl_8_data_BDC[];
extern char lbl_8_data_B88[];
extern char lbl_8_data_BA0[];
extern char lbl_8_data_B30[];
extern char lbl_8_data_B5C[];

extern void fn_8_8C0C(void *a);
extern void *fn_8_3178(void *a0, void *a1, void *a2, void *a3, void *a4,
                       u32 a5, void *a6, u32 a7, u32 a8);
extern void *fn_8_7900(u32 n);
extern void *fn_8_74D8(void *p);
extern void fn_8_2F98(void *a, void *b);
}

static inline void *lwalloc(u32 req)
{
    s32 idx;
    Blk *blk;
    u32 shift;
    u32 off;
    Blk *arr;
    u32 need;
    u32 nreq;
    Blk *scan;
    u32 sz;
    u32 aligned;
    u32 diff;
    u32 v;
    u32 *p;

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
                goto out_label;
            }
            *(Blk **)((u8 *)arr + off) = blk->prev;
            goto got;
        }
    }
    blk = (Blk *)lbl_8_bss_18[0];
    need = (req + 0xf) & ~0xfu;
    if (idx != -1) {
        need = 1u << (shift + idx + 1);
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
                if (lbl_8_bss_28 == scan) {
                    lbl_8_bss_28 = (*scan).prev;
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
        p = 0;
        goto out_label;
    }
    lbl_8_bss_18[0] += nreq;
    lbl_8_bss_1C[0] -= nreq;
    if (lbl_8_bss_1C[0] < lbl_8_bss_20) {
        *((s32 *) &lbl_8_bss_20) = lbl_8_bss_1C[0];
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
out_label:
    return p;
}

typedef struct O1 {
    void *vt;   /* 0x00 */
    u32 f4;     /* 0x04 */
    u32 f8;     /* 0x08 */
    u32 fC;     /* 0x0C */
    u32 f10;    /* 0x10 */
    u32 f14;    /* 0x14 */
    u32 f18;    /* 0x18 */
    u32 f1C;    /* 0x1C */
    u32 f20;    /* 0x20 */
    u8 tail[0x4C - 0x24];
} O1;

typedef struct O2 {
    u32 pad0;   /* 0x00 */
    void *vt;   /* 0x04 */
    u32 f8;     /* 0x08 */
    u32 fC;     /* 0x0C */
    u32 f10;    /* 0x10 */
    u32 f14;    /* 0x14 */
} O2;

typedef struct O3 {
    u32 pad0;   /* 0x00 */
    void *vt;   /* 0x04 */
    u32 f8;     /* 0x08 */
    u32 fC;     /* 0x0C */
} O3;

typedef struct O4 {
    u32 pad0;   /* 0x00 */
    void *vt;   /* 0x04 */
    u32 f8;     /* 0x08 */
    u32 fC;     /* 0x0C */
    u32 f10;    /* 0x10 */
    u32 f14;    /* 0x14 */
    u32 f18;    /* 0x18 */
    u32 f1C;    /* 0x1C */
    u32 f20;    /* 0x20 */
} O4;

typedef struct O5 {
    u32 f0;
    u32 f4;
    u32 f8;
    u8 tail[0x138 - 0xC];
} O5;

extern "C" void *fn_8_68C8(void *arg0)
{
    void *p1;
    void *p2;
    void *p3;
    void *p4;
    void *p5;
    void *t;
    void *v;

    p1 = lwalloc(0x4C);
    if (p1 != 0) {
        ((O1 *)p1)->vt = (void *)lbl_8_data_FA8;
        ((O1 *)p1)->vt = (void *)lbl_8_data_AFC;
        ((O1 *)p1)->fC = 0;
        ((O1 *)p1)->f10 = 0;
        ((O1 *)p1)->f14 = 0;
        ((O1 *)p1)->f18 = 0;
        ((O1 *)p1)->f1C = 0;
        ((O1 *)p1)->f20 = 0;
        fn_8_8C0C((u8 *)(void *)p1 + 0x24);
    }
    p2 = lwalloc(0x18);
    if (p2 != 0) {
        ((O2 *)p2)->vt = (void *)lbl_8_data_BB8;
        ((O2 *)p2)->vt = (void *)lbl_8_data_BDC;
        ((O2 *)p2)->f8 = 0;
        ((O2 *)p2)->fC = 0;
        ((O2 *)p2)->f10 = 0;
        ((O2 *)p2)->f14 = 0;
    }
    p3 = lwalloc(0x10);
    if (p3 != 0) {
        ((O3 *)p3)->vt = (void *)lbl_8_data_B88;
        ((O3 *)p3)->vt = (void *)lbl_8_data_BA0;
        (*((O3 *)p3)).f8 = 0;
        ((O3 *)p3)->fC = 0;
    }
    p4 = lwalloc(0x24);
    if (p4 != 0) {
        ((O4 *)p4)->vt = (void *)lbl_8_data_B30;
        ((O4 *)p4)->vt = (void *)lbl_8_data_B5C;
        ((O4 *)p4)->f8 = 0;
        ((O4 *)p4)->fC = 0;
        ((O4 *)p4)->f10 = 0;
        ((O4 *)p4)->f14 = 0;
        ((O4 *)p4)->f18 = 0;
        ((O4 *)p4)->f1C = 0;
        ((O4 *)p4)->f20 = 0;
    }
    p5 = lwalloc(0x138);
    t = p5;
    if (p5 != 0) {
        t = fn_8_3178(p5, p1, arg0, p2, p3, 0, p4, 0x3C, 0);
    }
    v = *(void **)((u8 *)t + 0xC);
    if ((*(u32 *)((u8 *)v + 0x28) & 1) != 0) {
        void *a = fn_8_7900(0x178);
        void *b = a;
        if (a != 0) {
            b = fn_8_74D8(a);
        }
        fn_8_2F98(t, b);
    }
    return t;
}
