#include "types.h"

typedef struct Node {
    struct Node *next;
    struct Node *prev;
    u32 size;
    u32 flag;
} Node;

typedef struct {
    u8 _000[0x134];
    u32 f134;
    void *f138;
    u8 _13C[0x144 - 0x13C];
    u32 f144;
    u32 f148;
} Obj;

typedef s32 (*VFn)(void *);

extern void fn_8_39790(void *, void *, void *);
extern s32 fn_801EF850(void *, u32, void *, void *, u32);
extern void fn_8_4131C(void *, void *, void *, ...);
extern void fn_801F75F0(void *, ...);

extern u32 lbl_8_bss_10;
extern s32 lbl_8_bss_14;
extern void *lbl_8_bss_18;
extern s32 lbl_8_bss_1C;
extern void **lbl_8_bss_24;
extern Node *lbl_8_bss_28;
extern Node *lbl_8_bss_2C;
extern s32 lbl_8_bss_30;
extern u32 lbl_8_bss_34;
extern u8 lbl_8_data_100C[];
extern u8 lbl_8_data_FF0[];
extern u8 lbl_8_rodata_304[];
extern u8 lbl_8_rodata_330[];
extern u8 lbl_8_rodata_364[];

s32 fn_8_26158(Obj *a) {
    struct {
        void *sp8;
        void *spC;
        void *sp10;
        void *sp14;
        u32 sp18;
        void *sp1C;
        void *sp20;
        u32 *sp24;
    } l;
#define sp8 l.sp8
#define spC l.spC
#define sp10 l.sp10
#define sp14 l.sp14
#define sp18 l.sp18
#define sp1C l.sp1C
#define sp20 l.sp20
#define sp24 l.sp24
    VFn *vt;
    Node *n;
    u32 size;
    s32 blk;
    s32 result;

    sp20 = *(void **)((u8 *) a->f138 + 8);
    sp24 = *(u32 **)((u8 *) a->f138 + 0xC);
    if (sp24 != NULL) {
        (*sp24)++;
    }
    sp1C = a->f138;
    fn_8_39790(&sp18, &a->f134, &sp1C);
    if ((u32) fn_801EF850(sp20, 0, lbl_8_data_100C, lbl_8_data_FF0, 0) == 0) {
        sp14 = &a->f148;
        fn_8_4131C(&sp10, &a->f144, &sp14, a->f148 + 8, &a->f148);
    } else {
        spC = &a->f148;
        fn_8_4131C(&sp8, &a->f144, &spC, &sp20);
    }
    vt = *(VFn **) sp20;
    result = vt[10](sp20);
    if (sp24 != NULL) {
        if (--(*sp24) == 0) {
            if (sp24 != NULL) {
                n = (Node *) ((u8 *) sp24 - 0x10);
                if (((u32) n & 0xF) != 0) {
                    fn_801F75F0(lbl_8_rodata_304, sp24);
                } else if (n->flag != 0) {
                    fn_801F75F0(lbl_8_rodata_330, n->flag, 0);
                } else if (((u32) sp24 < lbl_8_bss_10) || ((u32) sp24 >= lbl_8_bss_10 + lbl_8_bss_14)) {
                    fn_801F75F0(lbl_8_rodata_364, lbl_8_bss_10, sp24);
                } else {
                    if (n->prev != NULL) {
                        n->prev->next = n->next;
                    }
                    if (n->next != NULL) {
                        n->next->prev = n->prev;
                    }
                    if (lbl_8_bss_2C == n) {
                        lbl_8_bss_2C = n->next;
                    }
                    size = n->size;
                    blk = (1 << (size + lbl_8_bss_30 + 1)) + 0x10;
                    if (size >= lbl_8_bss_34) {
                        blk = ((size + 0xF) & 0xFFFFFFF0) + 0x10;
                    }
                    if (lbl_8_bss_18 == (void *) ((u8 *) n + blk)) {
                        lbl_8_bss_18 = n;
                        lbl_8_bss_1C += blk;
                    } else if (size >= lbl_8_bss_34) {
                        if (lbl_8_bss_28 != NULL) {
                            lbl_8_bss_28->prev = n;
                        }
                        n->prev = NULL;
                        n->next = lbl_8_bss_28;
                        lbl_8_bss_28 = n;
                    } else {
                        n->next = (Node *) lbl_8_bss_24[size];
                        lbl_8_bss_24[size] = n;
                    }
                }
            }
            if (sp20 != NULL) {
                ((void (*)(void *, s32)) vt[2])(sp20, 1);
            }
        }
        sp24 = NULL;
        sp20 = 0;
    }
    return result;
}
