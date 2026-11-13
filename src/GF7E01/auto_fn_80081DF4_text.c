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
extern u8 lbl_802A2B60[];
extern f32 lbl_80388338;

extern void fn_80094B80(Node *, s32, f32);

void fn_80081DF4(u8 *self)
{
    if (*(s8 *)(*(u8 **)(self + 0x32C) + 0x20) != 0) {
        s32 v = 0x78;
        s32 a;
        s32 b;
        s32 k;
        Node *n;
        Node *q = (Node *)(self + 0x330);
        if (*(u8 *)(lbl_802A2B60 + 0x13D) == 0) {{ v = 0x1E; }}
        *(f32 *)(self + 0x254) = (f32)v;
        *(u8 *)(self + 0x216) = 0;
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
        *(u8 *)(self + 0x367) = 0;
    }
}
