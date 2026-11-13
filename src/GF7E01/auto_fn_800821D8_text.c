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
extern f32 lbl_802C0310[];
extern f32 lbl_80385B00;
extern f32 lbl_803882D0;
extern f32 lbl_803882D4;
extern f32 lbl_803882FC;
extern f32 lbl_8038833C;
extern f32 lbl_80388340;
extern f32 lbl_80388344;
extern f32 lbl_80388348;

extern void fn_80011C68(void *, void *);
extern void fn_80091A44(s32, s32, s32, s32, void *, f32, f32);
extern void fn_80094B80(void *, s32, f32);
extern void fn_80094D18(void *, s32);

void fn_800821D8(u8 *self)
{
    u8 *o = *(u8 **)(self + 0x100);
    f32 dz, dy, dx, d;

    dy = *(f32 *)(o + 0x84) - *(f32 *)(self + 0x140);
    dz = *(f32 *)(o + 0x80) - *(f32 *)(self + 0x13C);
    dx = *(f32 *)(o + 0x88) - *(f32 *)(self + 0x144);
    d = dy * dy + dz * dz + dx * dx;

    { s32 i; for (i = 0; i < 1; i++) { if (lbl_803882D4 == d) break; } }
    if (lbl_802C0310[2] > lbl_80388340) {
        s32 k;
        Node *n;
        Node *q = (Node *)(self + 0x330);

        k = lbl_8022C1E0[*(s8 *)(self + 0x1FE)].f8;
        n = *(Node **)(self + 0x32C);
        if (k != 1) {
            if (n->f6 != 6) {
                fn_80094B80(n, 6, __fres(lbl_8038833C));
                if (k == 0) {
                    fn_80094B80(q, 6, __fres(lbl_8038833C));
                }
            }
        }
    } else {
        s32 k;
        Node *n;
        Node *q = (Node *)(self + 0x330);

        k = lbl_8022C1E0[*(s8 *)(self + 0x1FE)].f8;
        n = *(Node **)(self + 0x32C);
        if (k != 1) {
            if (n->f6 != 5) {
                fn_80094B80(n, 5, __fres(lbl_8038833C));
                if (k == 0) {
                    fn_80094B80(q, 5, __fres(lbl_8038833C));
                }
            }
        }
    }
    fn_80091A44(*(s8 *)(self + 0x1FA), 0xD4, 0, *(s16 *)(lbl_8022C364 + *(s8 *)(self + 0x1FB)),
                self, lbl_803882D0, lbl_803882D4);
    {
        f32 q = lbl_80388344;
        f32 s = lbl_80385B00 / q;
        f32 t = lbl_803882D0 / s;
        f32 x1 = dz * s;
        f32 x2 = dx * s;

        t = t - lbl_803882D0;
        *(f32 *)(self + 0x148) = x1;
        *(f32 *)(self + 0x150) = x2;
        *(f32 *)(self + 0x14C) = dy * s -
            lbl_80388348 * lbl_80385B00 * lbl_80385B00 * t * lbl_803882FC;
        *(f32 *)(self + 0x260) = q;
        *(u8 *)(self + 0x216) = 1;
    }
    {
        f32 z = lbl_803882D4;
        u32 p = *(u32 *)(self + 0x100);

        *(u32 *)(self + 0x2D4) = p;
        if (p != 0 && *(u32 *)(*(u32 *)(self + 0x2D4)) != 0xFFFFFFFF) {
            u32 v = *(u32 *)(*(u32 *)(self + 0x2D4));

            *(u32 *)(self + 0x2D8) = v;
            fn_80011C68((void *)(self + 0x2DC), (void *)(p + 0x40));
            *(f32 *)(self + 0x318) = z;
            *(f32 *)(self + 0x31C) = z;
            *(f32 *)(self + 0x320) = z;
            *(s16 *)(self + 0x324) = 0;
            *(s16 *)(self + 0x326) = 0;
            *(s16 *)(self + 0x328) = 0;
            *(u8 *)(self + 0x3A4) = 2;
        } else {
            *(u32 *)(self + 0x2D4) = 0;
            *(u8 *)(self + 0x3A4) = 0;
            *(f32 *)(self + 0x148) = *(f32 *)(self + 0x148) + *(f32 *)(self + 0x318);
            *(f32 *)(self + 0x14C) = *(f32 *)(self + 0x14C) + *(f32 *)(self + 0x31C);
            *(f32 *)(self + 0x150) = *(f32 *)(self + 0x150) + *(f32 *)(self + 0x320);
        }
    }
    {
        s32 k;
        Node *n;
        Node *q = (Node *)(self + 0x330);

        *(u8 *)(self + 0x1FE) = 0xF;
        k = lbl_8022C1E0[*(s8 *)(self + 0x1FE)].f8;
        n = *(Node **)(self + 0x32C);
        if (k != 1) {
            if (n->f6 != 0xE) {
                fn_80094D18(n, 0xE);
                if (k == 0) {
                    fn_80094D18(q, 0xE);
                }
            }
        }
    }
    *(u8 *)(self + 0x215) = 1;
}
