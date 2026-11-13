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
extern f32 lbl_803882D0;
extern f32 lbl_803882D4;

extern s32 fn_80032A8C(u8 *, u32);
extern void fn_800790F4(u8 *, u32);
extern void fn_80091A44(s32, s32, f32, f32, s32, s32);
extern void fn_80094D18(void *, s32);

void fn_80082024(u8 *self)
{
    if (*(f32 *)(self + 0x260) <= lbl_803882D4) {
        s32 a;
        s32 b;
        s32 k;
        Node *n;
        Node *q = (Node *)(self + 0x330);

        *(u8 *)(self + 0x215) = 0;
        if (fn_80032A8C(self, *(u32 *)(self + 0x100)) == 0) {
            *(u16 *)(self + 0xEA) = *(u16 *)(*(u32 *)(self + 0x100) + 0xEA);
            *(u16 *)(self + 0xEC) = *(u16 *)(*(u32 *)(self + 0x100) + 0xEC);
            *(u32 *)(self + 0x2D4) = 0;
            *(u32 *)(self + 0x2D4) = 0;
            *(u8 *)(self + 0x3A4) = 0;
            *(f32 *)(self + 0x148) = *(f32 *)(self + 0x148) + *(f32 *)(self + 0x318);
            *(f32 *)(self + 0x14C) = *(f32 *)(self + 0x14C) + *(f32 *)(self + 0x31C);
            *(f32 *)(self + 0x150) = *(f32 *)(self + 0x150) + *(f32 *)(self + 0x320);
            fn_800790F4(self, *(u32 *)(self + 0x100));
            fn_80091A44(*(s8 *)(self + 0x1FA), 0x9D, lbl_803882D0, lbl_803882D4, 0, 0);
        } else {
            *(u32 *)(self + 0x100) = 0;
            *(u32 *)(self + 0x2D4) = 0;
            *(u32 *)(self + 0x2D4) = 0;
            *(u8 *)(self + 0x3A4) = 0;
            *(f32 *)(self + 0x148) = *(f32 *)(self + 0x148) + *(f32 *)(self + 0x318);
            *(f32 *)(self + 0x14C) = *(f32 *)(self + 0x14C) + *(f32 *)(self + 0x31C);
            *(f32 *)(self + 0x150) = *(f32 *)(self + 0x150) + *(f32 *)(self + 0x320);
            *(u8 *)(self + 0x216) = 0;
            a = *(s8 *)(self + 0x1FE);
            b = *(s8 *)(self + 0x200);
            n = *(Node **)(self + 0x32C);
            k = lbl_8022C1E0[a].f8;
            if (k != 1) {
                if (n->f6 != b + 0x7D) {
                    fn_80094D18(n, b + 0x7D);
                    if (k == 0) {
                        fn_80094D18(q, b + 0x7D);
                    }
                }
            }
            *(u8 *)(self + 0x1FE) = 1;
            *(u8 *)(self + 0x1FF) = 2;
            *(u8 *)(self + 0x367) = 0;
        }
    }
}
