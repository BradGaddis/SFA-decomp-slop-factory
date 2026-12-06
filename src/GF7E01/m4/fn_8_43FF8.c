#include "types.h"

extern void fn_8_271E0(void *, void *);
extern void fn_8_4AA88(void *, u32, u32);
extern void fn_8_4B2A8(void *, u32, u32, u32, u32);
extern void *memcpy(void *, const void *, u32);
extern void fn_801F7510(void *, ...);
extern void fn_801F75F0(void *, ...);
extern void abort(void);

extern u8 __files[];
extern u32 lbl_8_bss_10;
extern s32 lbl_8_bss_14;
extern u32 lbl_8_bss_18;
extern u32 lbl_8_bss_1C;
extern void **lbl_8_bss_24;
extern u32 lbl_8_bss_28;
extern u32 lbl_8_bss_2C;
extern s32 lbl_8_bss_30;
extern u32 lbl_8_bss_34;
extern u8 lbl_8_rodata_304[];
extern u8 lbl_8_rodata_330[];
extern u8 lbl_8_rodata_364[];
extern u8 lbl_8_rodata_ADC[];
extern u8 lbl_8_rodata_B04[];

typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
} Res;

typedef struct Node {
    struct Node *next;
    struct Node *prev;
    u32 size;
    u32 flag;
} Node;

void fn_8_43FF8(u8 *arg0, u8 *arg1) {
    Res first;
    Res second;
    u32 limB;
    u32 limA;
    u32 limD;
    u32 limC;
    u32 n;
    u32 off;
    u32 *p;
    u8 *blk;
    u32 sz;
    u32 span;
    u32 zero = 0;
    void **vt;

    if (*(u8 *)(arg0 + 8) == 0) {
        *(u8 *)(arg0 + 8) = 1;
        fn_8_271E0(&first, arg0 + 0xC);
        limA = 0xFFFFFFFF;
        if (first.f0 < zero) {
            fn_801F7510(__files + 0xA0, lbl_8_rodata_ADC);
            abort();
        }
        limB = first.f0;
        p = &limA;
        if (first.f0 < limA) {
            p = &limB;
        }
        n = *p;
        if ((u8 *)(arg0 + 0x1C) == (u8 *)&first) {
            fn_8_4B2A8(arg0 + 0x1C, 0, 0, 0, 0);
            fn_8_4AA88(arg0 + 0x1C, n, 1);
        } else {
            fn_8_4AA88(arg0 + 0x1C, n, 0);
            memcpy((void *)*(u32 *)(arg0 + 0x24), (void *)first.f8, n);
        }
        if (first.f8 != 0) {
            if (first.f8 != 0) {
                sz = first.f8;
                blk = (u8 *)(sz - 0x10);
                if (((u32)blk & 0xF) != 0) {
                    fn_801F75F0(lbl_8_rodata_304, sz);
                    goto done1;
                }
                if (*(s32 *)(blk + 0xC) != 0) {
                    fn_801F75F0(lbl_8_rodata_330, *(s32 *)(blk + 0xC), 0);
                    goto done1;
                }
                if (sz < lbl_8_bss_10 || sz >= (u32)(lbl_8_bss_10 + lbl_8_bss_14)) {
                    fn_801F75F0(lbl_8_rodata_364, lbl_8_bss_10, sz);
                    goto done1;
                }
                if (((Node *)blk)->prev != 0) {
                    ((Node *)blk)->prev->next = ((Node *)blk)->next;
                }
                if (((Node *)blk)->next != 0) {
                    ((Node *)blk)->next->prev = ((Node *)blk)->prev;
                }
                if (lbl_8_bss_2C == (u32)blk) {
                    lbl_8_bss_2C = (u32)((Node *)blk)->next;
                }
                span = 1 << (*(u32 *)(blk + 8) + (lbl_8_bss_30 + 1));
                span += 0x10;
                if (*(u32 *)(blk + 8) >= (u32)lbl_8_bss_34) {
                    span = ((*(u32 *)(blk + 8) + 0xF) & 0xFFFFFFF0) + 0x10;
                }
                if (lbl_8_bss_18 == (u32)(blk + span)) {
                    lbl_8_bss_18 = (u32)blk;
                    lbl_8_bss_1C += span;
                    goto done1;
                }
                if (*(u32 *)(blk + 8) >= (u32)lbl_8_bss_34) {
                    if (lbl_8_bss_28 != 0) {
                        *(u32 *)(lbl_8_bss_28 + 4) = (u32)blk;
                    }
                    ((Node *)blk)->prev = 0;
                    ((Node *)blk)->next = (Node *)lbl_8_bss_28;
                    lbl_8_bss_28 = (u32)blk;
                    goto done1;
                }
                ((Node *)blk)->next = (Node *)lbl_8_bss_24[((Node *)blk)->size];
                lbl_8_bss_24[((Node *)blk)->size] = (void *)blk;
            }
        }
    }
done1:
    vt = *(void ***)arg1;
    ((void (*)(void *, void *)) vt[0x16])(&second, arg1);
    limC = 0xFFFFFFFF;
    if (second.f0 < zero) {
        fn_801F7510(__files + 0xA0, lbl_8_rodata_B04);
        abort();
    }
    limD = second.f0;
    p = &limC;
    if (second.f0 < limC) {
        p = &limD;
    }
    n = *p;
    if (n != 0) {
        off = *(u32 *)(arg0 + 0x1C);
        fn_8_4AA88(arg0 + 0x1C, off + n, 1);
        memcpy((void *)(*(u32 *)(arg0 + 0x24) + off), (void *)second.f8, n);
    }
    if (second.f8 != 0) {
        if (second.f8 != 0) {
            sz = second.f8;
            blk = (u8 *)(sz - 0x10);
            if (((u32)blk & 0xF) != 0) {
                fn_801F75F0(lbl_8_rodata_304, sz);
                return;
            }
            if (*(s32 *)(blk + 0xC) != 0) {
                fn_801F75F0(lbl_8_rodata_330, *(s32 *)(blk + 0xC), 0);
                return;
            }
            if (sz < lbl_8_bss_10 || sz >= (u32)(lbl_8_bss_10 + lbl_8_bss_14)) {
                fn_801F75F0(lbl_8_rodata_364, lbl_8_bss_10, sz);
                return;
            }
            if (((Node *)blk)->prev != 0) {
                ((Node *)blk)->prev->next = ((Node *)blk)->next;
            }
            if (((Node *)blk)->next != 0) {
                ((Node *)blk)->next->prev = ((Node *)blk)->prev;
            }
            if (lbl_8_bss_2C == (u32)blk) {
                lbl_8_bss_2C = (u32)((Node *)blk)->next;
            }
            span = 1 << (*(u32 *)(blk + 8) + (lbl_8_bss_30 + 1));
            span += 0x10;
            if (*(u32 *)(blk + 8) >= (u32)lbl_8_bss_34) {
                span = ((*(u32 *)(blk + 8) + 0xF) & 0xFFFFFFF0) + 0x10;
            }
            if (lbl_8_bss_18 == (u32)(blk + span)) {
                lbl_8_bss_18 = (u32)blk;
                lbl_8_bss_1C += span;
                return;
            }
            if (*(u32 *)(blk + 8) >= (u32)lbl_8_bss_34) {
                if (lbl_8_bss_28 != 0) {
                    *(u32 *)(lbl_8_bss_28 + 4) = (u32)blk;
                }
                ((Node *)blk)->prev = 0;
                ((Node *)blk)->next = (Node *)lbl_8_bss_28;
                lbl_8_bss_28 = (u32)blk;
                return;
            }
            ((Node *)blk)->next = (Node *)lbl_8_bss_24[((Node *)blk)->size];
            lbl_8_bss_24[((Node *)blk)->size] = (void *)blk;
        }
    }
}
