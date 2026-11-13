#include "types.h"

typedef struct {
    u8 pad0[8];
    s16 f8;
    s16 fA;
} Entry;

typedef struct {
    u8 pad0[6];
    s16 f6;
} Node;

typedef struct {
    u8 pad0[0x10];
    f32 f10;
    u8 pad1[0xC];
    u32 f20;
} Row;

extern Entry lbl_8022C1E0[];
extern Row lbl_8022BB20[];
extern f32 lbl_803882D4;

extern void fn_80011CCC(void *, void *);
extern void fn_800134B4(void *, void *, void *);
extern void fn_80029860(void *, void *, s32);
extern void fn_80094B80(void *, s32, f32);
extern void fn_80094D18(void *, s32);

void fn_800815A4(u8 *self)
{
    u8 __attribute__((aligned(16))) bufB[0x40];
    u8 __attribute__((aligned(16))) bufA[0x30];
    s32 a = *(s8 *)(self + 0x200);
    u8 *pp = self + a * 2;
    u32 flags;
    s32 v;
    s32 tgt;

    if (*(s16 *)(pp + 0x21A) == 0) {
        return;
    }
    flags = lbl_8022BB20[a].f20;
    if (flags & 2) {
        v = *(s8 *)(self + 0x10C);
    } else if (flags & 1) {
        if (*(s8 *)(self + 0x10F) != 0 && *(u16 *)(self + 0x24E) >= 0x1900) {
            *(u8 *)(self + 0x10E) = 0;
            v = 1;
        } else {
            v = *(s8 *)(self + 0x10D) | *(s8 *)(self + 0x135);
        }
    } else if (flags & 8) {
        v = *(s8 *)(self + 0x10D) | *(s8 *)(self + 0x135);
    } else {
        v = *(s8 *)(self + 0x10D);
    }
    if (*(s8 *)(self + 0x1FE) != 3 || (lbl_8022BB20[a].f20 & 4) != 0) {
        tgt = a + 0x47;
    } else {
        tgt = a + 0x59;
    }
    if (v == 0) {
        return;
    }
    if ((lbl_8022BB20[a].f20 & 8) != 0) {
        *(u8 *)(self + 0x1FF) = 3;
        if (*(u32 *)(self + 0x104) != 0) {
            fn_800134B4(bufA, (void *)(*(u32 *)(self + 0x32C) + 0xB88), self + 0x2A4);
            fn_80011CCC(bufB, bufA);
            fn_80029860((void *)(*(u32 *)(self + 0x104) + 0x154), bufB, *(s8 *)(self + 0x1FA));
            *(u8 *)(self + 0x215) = 1;
            {
                s32 t = *(s16 *)(pp + 0x21A);

                if (t > 0) {
                    *(s16 *)(pp + 0x21A) = t - 1;
                    *(u8 *)(self + 0x219) = 1;
                }
            }
        }
    } else if (*(f32 *)(self + 0x25C) <= lbl_803882D4) {
        *(u8 *)(self + 0x1FF) = 4;
        if ((lbl_8022BB20[a].f20 & 4) != 0) {
            if ((lbl_8022C1E0[*(s8 *)(self + 0x1FE)].fA & 0x10) == 0) {
                *(u8 *)(self + 0x1FE) = 5;
            }
        }
        if (*(s16 *)(self + 0x336) != tgt) {
            s32 k;
            Node *n;
            Node *q = (Node *)(self + 0x330);
            f32 val;

            k = lbl_8022C1E0[*(s8 *)(self + 0x1FE)].f8;
            n = *(Node **)(self + 0x32C);
            val = lbl_8022BB20[a].f10;
            if (k != 0) {
                if (q->f6 != tgt) {
                    if (lbl_803882D4 == val) {
                        fn_80094D18(q, tgt);
                        if (k == 1) {
                            fn_80094D18(n, tgt);
                        }
                    } else {
                        fn_80094B80(q, tgt, __fres(val));
                        if (k == 1) {
                            fn_80094B80(n, tgt, __fres(val));
                        }
                    }
                }
            }
        } else {
            s32 k;
            Node *n;
            Node *q = (Node *)(self + 0x330);

            *(s16 *)(self + 0x336) = 2;
            k = lbl_8022C1E0[*(s8 *)(self + 0x1FE)].f8;
            n = *(Node **)(self + 0x32C);
            if (k != 0) {
                if (q->f6 != tgt) {
                    fn_80094D18(q, tgt);
                    if (k == 1) {
                        fn_80094D18(n, tgt);
                    }
                }
            }
        }
    } else {
        *(u8 *)(self + 0x135) = 1;
    }
}
