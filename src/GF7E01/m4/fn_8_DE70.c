#include "types.h"

typedef struct Node {
    struct Node *next;
    struct Node *prev;
    u32 size;
    u32 flag;
} Node;

typedef void VFnT(void *, u32);
typedef VFnT *VFn;
typedef struct { u32 a, b, c; } Res3;

extern void fn_8_39790(void *, void *, void *);
extern void *fn_8_4AB4(u32);
extern u8 *fn_8_3B638(void *, u32);
extern void fn_8_7634(void *, void *);
extern void fn_8_4131C(void *, void *, void *, void *);
extern void fn_8_39BB0(void *, s32);
extern void fn_801F75F0(void *, ...);

extern u32 lbl_8_bss_10;
extern s32 lbl_8_bss_14;
extern u32 lbl_8_bss_18;
extern u32 lbl_8_bss_1C;
extern void **lbl_8_bss_24;
extern u32 lbl_8_bss_28;
extern u32 lbl_8_bss_2C;
extern s32 lbl_8_bss_30;
extern u32 lbl_8_bss_34;
extern u8 lbl_8_data_1334[];
extern u8 lbl_8_data_128C[];
extern u8 lbl_8_data_1E2C[];
extern u8 lbl_8_rodata_304[];
extern u8 lbl_8_rodata_330[];
extern u8 lbl_8_rodata_364[];

void fn_8_DE70(u8 *arg0) {
    volatile u32 l24;
    volatile u32 l20;
    volatile u32 l1C;
    u32 l18;
    u32 l14;
    u32 l10;
    u32 l0C;
    u32 l08;
    Res3 l28;
    VFn *vt;
    u8 *p;
    u8 *p138;
    u8 *q;
    u8 *obj;
    u8 *blk;
    Node *n;
    u32 sz;
    u32 span;
    s8 made;

    p138 = arg0 + 0x138;
    p = *(u8 **)p138;
    l24 = *(u32 *)(p + 0xC);
    l20 = *(u32 *)(p + 8);
    p = (u8 *)l24;
    if (p != 0) {
        ++*(u32 *)p;
    }
    l14 = *(u32 *)p138;
    fn_8_39790(&l10, arg0 + 0x134, &l14);
    made = 0;
    obj = fn_8_4AB4(0xC);
    if (obj != 0) {
        p = (u8 *)l20;
        vt = *(VFn **)p;
        ((void (*)(void *, void *))vt[0x16])(&l28, (void *)p);
        made = 1;
        q = fn_8_3B638(&l28, 0);
        *(u32 *)obj = (u32)lbl_8_data_1334;
        *(u32 *)obj = (u32)lbl_8_data_128C;
        *(u32 *)obj = (u32)lbl_8_data_1E2C;
        *(u32 *)(obj + 4) = 0;
        *(u32 *)(obj + 8) = (s8)*q;
    }
    fn_8_7634(&l18, obj);
    l0C = (u32)p138;
    fn_8_4131C(&l08, arg0 + 0x134, &l0C, &l18);
    p = (u8 *)l1C;
    if (p != 0) {
        if (--*(u32 *)p == 0) {
            p = (u8 *)l1C;
            if (p != 0) {
                blk = p - 0x10;
                if (((u32)blk & 0xF) != 0) {
                    fn_801F75F0(lbl_8_rodata_304, p);
                    goto rel18;
                }
                if (*(s32 *)(blk + 0xC) != 0) {
                    fn_801F75F0(lbl_8_rodata_330, *(s32 *)(blk + 0xC), 0);
                    goto rel18;
                }
                if ((u32)p < lbl_8_bss_10 || (u32)p >= lbl_8_bss_10 + lbl_8_bss_14) {
                    fn_801F75F0(lbl_8_rodata_364, lbl_8_bss_10, p);
                    goto rel18;
                }
                n = (Node *)blk;
                if (n->prev != 0) {
                    n->prev->next = n->next;
                }
                if (n->next != 0) {
                    n->next->prev = n->prev;
                }
                if (lbl_8_bss_2C == (u32)n) {
                    lbl_8_bss_2C = (u32)n->next;
                }
                sz = n->size;
                span = (1 << (sz + lbl_8_bss_30 + 1)) + 0x10;
                if (sz >= lbl_8_bss_34) {
                    span = ((sz + 0xF) & 0xFFFFFFF0) + 0x10;
                }
                if (lbl_8_bss_18 == (u32)((u8 *)n + span)) {
                    lbl_8_bss_18 = (u32)n;
                    lbl_8_bss_1C += span;
                    goto rel18;
                }
                if (sz >= lbl_8_bss_34) {
                    if (lbl_8_bss_28 != 0) {
                        *(u32 *)(lbl_8_bss_28 + 4) = (u32)n;
                    }
                    n->prev = 0;
                    n->next = (Node *)lbl_8_bss_28;
                    lbl_8_bss_28 = (u32)n;
                    goto rel18;
                }
                n->next = (Node *)lbl_8_bss_24[sz];
                lbl_8_bss_24[*(volatile s32 *)&n->size] = (void *)n;
            }
        rel18:
            if (l18 != 0) {
                vt = *(VFn **)l18;
                vt[2]((void *)l18, 1);
            }
        }
        l1C = 0;
        l18 = 0;
    }
    if (made != 0) {
        fn_8_39BB0(&l28, -1);
    }
    p = (u8 *)l24;
    if (p != 0) {
        if (--*(u32 *)p == 0) {
            if (p != 0) {
                blk = p - 0x10;
                if (((u32)blk & 0xF) != 0) {
                    fn_801F75F0(lbl_8_rodata_304, p);
                    goto rel20;
                }
                if (*(s32 *)(blk + 0xC) != 0) {
                    fn_801F75F0(lbl_8_rodata_330, *(s32 *)(blk + 0xC), 0);
                    goto rel20;
                }
                if ((u32)p < lbl_8_bss_10 || (u32)p >= lbl_8_bss_10 + lbl_8_bss_14) {
                    fn_801F75F0(lbl_8_rodata_364, lbl_8_bss_10, p);
                    goto rel20;
                }
                n = (Node *)blk;
                if (n->prev != 0) {
                    n->prev->next = n->next;
                }
                if (n->next != 0) {
                    n->next->prev = n->prev;
                }
                if (lbl_8_bss_2C == (u32)n) {
                    lbl_8_bss_2C = (u32)n->next;
                }
                sz = n->size;
                span = (1 << (sz + lbl_8_bss_30 + 1)) + 0x10;
                if (sz >= lbl_8_bss_34) {
                    span = ((sz + 0xF) & 0xFFFFFFF0) + 0x10;
                }
                if (lbl_8_bss_18 == (u32)((u8 *)n + span)) {
                    lbl_8_bss_18 = (u32)n;
                    lbl_8_bss_1C += span;
                    goto rel20;
                }
                if (sz >= lbl_8_bss_34) {
                    if (lbl_8_bss_28 != 0) {
                        *(u32 *)(lbl_8_bss_28 + 4) = (u32)n;
                    }
                    n->prev = 0;
                    n->next = (Node *)lbl_8_bss_28;
                    lbl_8_bss_28 = (u32)n;
                    goto rel20;
                }
                n->next = (Node *)lbl_8_bss_24[sz];
                lbl_8_bss_24[*(volatile s32 *)&n->size] = (void *)n;
            }
        rel20:
            p = (u8 *)l20;
            if (p != 0) {
                vt = *(VFn **)p;
                vt[2]((void *)p, 1);
            }
        }
        l24 = 0;
        l20 = 0;
    }
}
