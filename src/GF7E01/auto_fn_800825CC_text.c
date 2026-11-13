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
extern s16 lbl_8022C364[];
extern f32 lbl_803882D0;
extern f32 lbl_803882D4;
extern f32 lbl_80388338;

extern s32 fn_800217B4(s32, s32);
extern void fn_80091A44(s32, s32, s32, s32, void *, f32, f32);
extern void fn_80094B80(void *, s32, f32);
extern void fn_80094D18(void *, s32);

void fn_800825CC(u8 *self)
{
    if (*(s8 *)(self + 0x1FC) == 0) {
        s32 a;
        s32 b;
        s32 k;
        Node *n;
        Node *q = (Node *)(self + 0x330);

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
    } else if (*(s8 *)(self + 0x1FF) == 8) {
        *(u8 *)(self + 0x215) = 1;
        if (*(s8 *)(self + 0x350) != 0) {
            s32 a;
            s32 k;
            Node *n;
            Node *q = (Node *)(self + 0x330);

            *(u8 *)(self + 0x1FE) = 0xD;
            *(u8 *)(self + 0x1FF) = 0;
            *(u8 *)(self + 0x367) = 1;
            if (fn_800217B4(*(s8 *)(self + 0x1FA), 2) != 0) {
                fn_80091A44(*(s8 *)(self + 0x1FA), 0xCC, 0, *(s16 *)(lbl_8022C364 + *(s8 *)(self + 0x1FB)),
                            self, lbl_803882D0, lbl_803882D4);
                a = *(s8 *)(self + 0x1FE);
                n = *(Node **)(self + 0x32C);
                k = lbl_8022C1E0[a].f8;
                if (k != 1) {
                    if (n->f6 != 0x11) {
                        fn_80094B80(n, 0x11, __fres(lbl_80388338));
                        if (k == 0) {
                            fn_80094B80(q, 0x11, __fres(lbl_80388338));
                        }
                    }
                }
            } else {
                fn_80091A44(*(s8 *)(self + 0x1FA), 0xCD, 0, *(s16 *)(lbl_8022C364 + *(s8 *)(self + 0x1FB)),
                            self, lbl_803882D0, lbl_803882D4);
                a = *(s8 *)(self + 0x1FE);
                n = *(Node **)(self + 0x32C);
                k = lbl_8022C1E0[a].f8;
                if (k != 1) {
                    if (n->f6 != 0x12) {
                        fn_80094B80(n, 0x12, __fres(lbl_80388338));
                        if (k == 0) {
                            fn_80094B80(q, 0x12, __fres(lbl_80388338));
                        }
                    }
                }
            }
        }
    }
}
