#include "types.h"

typedef struct {
    u8 pad0[8];
    s16 f8;
    u8 pad2[2];
} Entry;

typedef struct {
    u8 pad0[6];
    s16 f6;
} Node;

extern Entry lbl_8022C1E0[];
extern const f32 lbl_803882D4;
extern const f32 lbl_80388338;

extern void fn_80094B80(Node *, s32, f32);

void fn_80081F0C(u8 *self)
{
    if (*(f32 *)(self + 0x260) <= lbl_803882D4) {
        Node *n;
        s32 k;
        Node *q;
        s32 b;
        s8 a;
        q = (Node *)(self + 0x330);

        *(u8 *)(self + 0x216) = 0;
        *(u32 *)(self + 0x100) = 0;
        *(u32 *)(self + 0x2D4) = 0;
        *(u32 *)(self + 0x2D4) = 0;
        *(u8 *)(self + 0x3A4) = 0;
        *(f32 *)(self + 0x148) = *(f32 *)(self + 0x148) + *(f32 *)(self + 0x318);
        *(f32 *)(self + 0x14C) = *(f32 *)(self + 0x14C) + *(f32 *)(self + 0x31C);
        *(f32 *)(self + 0x150) = *(f32 *)(self + 0x150) + *(f32 *)(self + 0x320);
        a = *(s8 *)(self + 0x1FE);
        b = *(s8 *)(self + 0x200);
        n = *(Node **)(self + 0x32C);
        k = lbl_8022C1E0[a].f8;
        if (k != 1) {
            if (n->f6 != b + 0x21) {
                fn_80094B80(n, b + 0x21, __fres(lbl_80388338));
                if (k == 0) {
                    fn_80094B80(q, b + 0x21, __fres(lbl_80388338));
                }
            }
        }
        *(u8 *)(self + 0x1FE) = 1;
        *(u8 *)(self + 0x1FF) = 2;
    }
}
