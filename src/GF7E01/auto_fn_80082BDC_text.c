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
extern f32 lbl_802C031C[];
extern f32 lbl_803882D0;
extern f32 lbl_8038833C;
extern f32 lbl_8038834C;
extern f32 lbl_80388350;

extern void fn_80094B80(void *, s32, f32);

void fn_80082BDC(u8 *self)
{
    if (*(f32 *)(*(u32 *)(self + 0x32C) + 0x10) >= lbl_803882D0) {
        if (lbl_802C031C[1] > lbl_8038834C) {
            s32 k;
            Node *n;
            Node *q = (Node *)(self + 0x330);

            *(u8 *)(self + 0x1FE) = 8;
            k = lbl_8022C1E0[*(s8 *)(self + 0x1FE)].f8;
            n = *(Node **)(self + 0x32C);
            if (k != 1) {
                if (n->f6 != 4) {
                    fn_80094B80(n, 4, __fres(lbl_8038833C));
                    if (k == 0) {
                        fn_80094B80(q, 4, __fres(lbl_8038833C));
                    }
                }
            }
        } else if (lbl_802C031C[1] < lbl_80388350) {
            s32 k;
            Node *n;
            Node *q = (Node *)(self + 0x330);

            *(u8 *)(self + 0x1FE) = 8;
            k = lbl_8022C1E0[*(s8 *)(self + 0x1FE)].f8;
            n = *(Node **)(self + 0x32C);
            if (k != 1) {
                if (n->f6 != 3) {
                    fn_80094B80(n, 3, __fres(lbl_8038833C));
                    if (k == 0) {
                        fn_80094B80(q, 3, __fres(lbl_8038833C));
                    }
                }
            }
        } else {
            s32 b;
            s32 k;
            Node *n;
            Node *q = (Node *)(self + 0x330);

            *(u8 *)(self + 0x1FE) = 7;
            b = *(s8 *)(self + 0x200);
            k = lbl_8022C1E0[*(s8 *)(self + 0x1FE)].f8;
            n = *(Node **)(self + 0x32C);
            if (k != 1) {
                if (n->f6 != b + 0x21) {
                    fn_80094B80(n, b + 0x21, __fres(lbl_8038833C));
                    if (k == 0) {
                        fn_80094B80(q, b + 0x21, __fres(lbl_8038833C));
                    }
                }
            }
        }
    }
}
