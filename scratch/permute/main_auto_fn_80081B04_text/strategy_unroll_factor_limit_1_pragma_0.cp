#pragma ppc_unroll_factor_limit 1
#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))

typedef struct {
    u8 pad0[8];
    s16 f8;
    u8 pad2[2];
} Entry;

typedef struct {
    u8 pad0[6];
    s16 f6;
    u8 pad8[0x18];
    s8 f20;
} Node;

extern "C" Entry lbl_8022C1E0[];
extern "C" u8 lbl_802A2B60[];
extern "C" f32 lbl_803882D4;
extern "C" f32 lbl_803882D8;
extern "C" f32 lbl_803882E8;
extern "C" f32 lbl_80388334;
extern "C" f32 lbl_8038833C;
extern "C" f32 lbl_80388338;

extern "C" void fn_80094B80(void *, s32, f32);
extern "C" void fn_80094D18(void *, s32);

extern "C" void fn_80081B04(u8 *self)
{
    Node *n = *(Node **)(self + 0x32C);
    s16 id = (*n).f6;

    if (id == 2) {
        s32 b;
        s32 k;
        Node *q = (Node *)(self + 0x330);

        b = (s8)*(u8 *)(self + 0x200);
        k = lbl_8022C1E0[*(s8 *)(self + 0x1FE)].f8;
        if (k != 1) {
            if (id != b + 0x21) {
                fn_80094B80(n, b + 0x21, __fres(lbl_80388338));
                if (k == 0) {
                    fn_80094B80(q, b + 0x21, __fres(lbl_80388338));
                }
            }
        }
        *(u8 *)(self + 0x1FE) = 1;
        *(u8 *)(self + 0x1FF) = 2;
        *(u8 *)(self + 0x367) = 0;
    } else if (n->f20 != 0) {
        if (*(s8 *)(self + 0x1FC) != 0) {
            s32 v = 0x78;
            s32 k;
            Node *q = (Node *)(self + 0x330);

            if (*(u8 *)(lbl_802A2B60 + 0x13D) == 0) {
                v = 0x3C;
            }
            *(f32 *)(self + 0x254) = (f32)v;
            *(u8 *)(self + 0x216) = 0;
            k = lbl_8022C1E0[*(s8 *)(self + 0x1FE)].f8;
            n = *(Node **)(self + 0x32C);
            if (k != 1) {
                if (n->f6 != 0x1D) {
                    fn_80094D18(n, 0x1D);
                    if (k == 0) {
                        fn_80094D18(q, 0x1D);
                    }
                }
            }
        } else {
            if (*(f32 *)(self + 0x260) > lbl_803882D4) {
                if (*(f32 *)(self + 0x260) <= lbl_8038833C) {
                    s32 v = 0x78;
                    s32 k;
                    Node *q = (Node *)(self + 0x330);

                    if (*(u8 *)(lbl_802A2B60 + 0x13D) == 0) {
                        v = 0x3C;
                    }
                    *(f32 *)(self + 0x254) = (f32)v;
                    *(u8 *)(self + 0x216) = 0;
                    k = lbl_8022C1E0[*(s8 *)(self + 0x1FE)].f8;
                    n = *(Node **)(self + 0x32C);
                    if (k != 1) {
                        if (n->f6 != 0x1D) {
                            fn_80094D18(n, 0x1D);
                            if (k == 0) {
                                fn_80094D18(q, 0x1D);
                            }
                        }
                    }
                }
            }
            if (*(f32 *)(self + 0x260) <= lbl_803882D4) {
                *(f32 *)(self + 0x260) = lbl_803882D8;
            }
        }
    } else if (*(f32 *)(self + 0x140) < *(f32 *)(self + 0x184) - lbl_80388334) {
        s32 b;
        s32 k;
        Node *q = (Node *)(self + 0x330);

        b = (s8)*(u8 *)(self + 0x200);
        k = lbl_8022C1E0[*(s8 *)(self + 0x1FE)].f8;
        if (k != 1) {
            if (id != b + 0x21) {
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
