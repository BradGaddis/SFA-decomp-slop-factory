#include "types.h"

typedef struct Blk Blk;
struct Blk {
    Blk *prev;
    Blk *next;
    u32 idx;
    s32 pool;
};

extern void fn_801F75F0(const char *fmt, ...);
extern u32 fn_8_41A4(void *, s32);
extern void *fn_8_4AB4(u32);
extern void fn_8_7634(void *a, void *b);
extern void fn_8_40AD0(void *a, u32 b);
extern void fn_8_3EE14(void *a, s32 b, u32 c, void *d);
extern void fn_8_39BB0(void *a, s32 b);
extern s32 fn_8_39DA8(void *a, void *b);
extern void fn_8_3B644(void *a, f32 b, void *c);
extern void fn_8_3B768(void *a, void *b, u32 c, void *d, u32 e);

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
extern char lbl_8_rodata_304[];
extern char lbl_8_rodata_330[];
extern char lbl_8_rodata_364[];

extern u32 lbl_8_data_128C;
extern u32 lbl_8_data_1334;
extern u32 lbl_8_data_1900;
extern u32 lbl_8_data_1D68;
extern u32 lbl_8_data_1E2C;

typedef struct Ctx {
    u8 pad0[0x28];
    void *f28;
    u8 pad1[4];
    u32 f30;
    u8 *f34;
    u8 *f38;
} Ctx;

typedef struct Elem {
    u32 f0;
    u8 *sel;
    u8 *tag;
    void *fn;
} Elem;

typedef struct Arg3 {
    u8 pad[0xC];
    u32 f0C;
} Arg3;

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

void fn_8_31388(s32 arg0, Ctx *arg1, void *arg2, Arg3 *arg3) {
    u32 vec[3];
    u32 v24[3];
    u32 sp18[3];
    f32 sp14;
    f32 sp10;
    f32 spC;
    u32 sp8;
    Elem *e;
    u32 *arr;
    s32 i;
    s32 n;
    u32 off;
    u32 ooff;
    u8 c;
    void *obj;
    f32 fv;
    f32 fld;
    u32 *p;
    u32 v14;

    vec[0] = 0;
    vec[1] = 0;
    vec[2] = 0;
    e = (Elem *)(arg1->f38 + arg3->f0C * 0x10);
    off = 0;
    n = 0;
    arr = 0;
    if ((arg1->f30 > 0) && (e->sel != 0)) {
        arr = (u32 *)fn_8_41A4(arg1, arg1->f30 * 4);
        ooff = 0;
        for (i = 0; i < (s32)arg1->f30; i++) {
            c = (u8)e->sel[i];
            obj = *(void **)(arg1->f34 + ooff);
            switch ((s8)c) {
            case 0x49:
                arr[off] = ((s32 (*)(void *))(*(void **)((u8 *)(*(void **)obj) + 0x60)))(obj);
                n++;
                off++;
                break;
            case 0x46:
                fv = ((f32 (*)(void *))(*(void **)((u8 *)(*(void **)obj) + 0x64)))(obj);
                fld = fv;
                sp10 = fld;
                arr[off] = *(u32 *)&sp10;
                n++;
                off++;
                break;
            case 0x53: {
                s32 rv;
                ((void (*)(void *, void *))(*(void **)((u8 *)(*(void **)obj) + 0x58)))(&v24, obj);
                fn_8_3EE14(&vec[0], vec[2] + vec[1] * 0xC, 1, &v24);
                fn_8_39BB0(&v24, -1);
                rv = fn_8_39DA8((void *)(vec[2] + (vec[1] * 0xC - 0xC)), (void *)vec[2]);
                arr[off] = (u32)rv;
                n++;
                off++;
                break;
            }
            default:
                break;
            }
            ooff += 8;
        }
    }
    ((void (*)(void *, f32 *, s32, u32 *))e->fn)(*(void **)((u8 *)arg1->f28 + 4), &sp14, n, arr);
    if (arr != 0) {
        lwfree((u8 *)arr - 4);
    }
    {
        switch (e->tag != 0 ? (s8)e->tag[0] : 0) {
        case 0x49: {
            v14 = *(u32 *)&sp14;
            p = (u32 *)fn_8_4AB4(0xC);
            if (p != 0) {
                *(void **)p = &lbl_8_data_1334;
                *(void **)p = &lbl_8_data_128C;
                p[1] = 0;
                *(void **)p = &lbl_8_data_1E2C;
                p[2] = v14;
            }
            fn_8_7634((void *)arg0, (void *)p);
            fn_8_40AD0(&vec[0], 0);
            break;
        }
        case 0x46: {
            *(u32 *)&spC = *(u32 *)&sp14;
            fld = *(f32 *)&spC;
            p = (u32 *)fn_8_4AB4(0x10);
            if (p != 0) {
                *(void **)p = &lbl_8_data_1334;
                *(void **)p = &lbl_8_data_128C;
                p[1] = 0;
                *(void **)p = &lbl_8_data_1900;
                *(f64 *)((u8 *)p + 8) = (f64)fld;
            }
            fn_8_7634((void *)arg0, (void *)p);
            fn_8_40AD0(&vec[0], 0);
            break;
        }
        case 0x53: {
            s8 flag;
            u8 *q;
            flag = 0;
            q = (u8 *)fn_8_4AB4(0x28);
            if (q != 0) {
                fn_8_3B644(&sp18, sp14, &sp8);
                *(void **)q = &lbl_8_data_1334;
                *(void **)q = &lbl_8_data_128C;
                *(u32 *)(q + 4) = 0;
                *(void **)q = &lbl_8_data_1D68;
                *(u32 *)(q + 0xC) = 0;
                *(u8 *)(q + 8) = 1;
                *(u32 *)(q + 0x10) = (u32)-1;
                flag = 1;
                *(u32 *)(q + 0x14) = 0;
                *(u32 *)(q + 0x18) = 0;
                fn_8_3B768(q + 0x1C, &sp18, 1, &lbl_8_data_1D68, 0);
            }
            fn_8_7634((void *)arg0, q);
            if (flag != 0) {
                fn_8_39BB0(&sp18, -1);
            }
            fn_8_40AD0(&vec[0], 0);
            break;
        }
        default:
            fn_8_7634((void *)arg0, NULL);
            fn_8_40AD0(&vec[0], 0);
            break;
        }
    }
}
