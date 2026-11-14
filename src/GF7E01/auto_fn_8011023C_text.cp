#include "types.h"

extern "C" u8 lbl_802A2B60[];
extern "C" u8 lbl_802B2900[];
extern "C" u8 *lbl_803863F8;
extern "C" s32 lbl_803863FC;

extern "C" void fn_8003CE84(void *, void *);
extern "C" s32 fn_8010E49C(u32);
extern "C" u32 fn_8010E420(u32);
extern "C" void fn_80110844(u8 *a, u32 b, s16 c, u8 d, u32 e, u8 *f, u8 *g,
                            u8 *h, u32 i, s16 j, u32 k, f32 l, f32 m);

extern "C" void fn_8011023C(u8 *obj) {
    u8 *o;
    u8 *g;
    u32 *t;
    s32 off;
    s32 i;
    s32 j;
    s32 n;

    if (*(u8 *)(lbl_802A2B60 + 0x142) > 6) {
        if (*(u16 *)(obj + 8) == 0) {
            return;
        }
        fn_8003CE84(lbl_802B2900, obj);
        return;
    }
    if (lbl_803863FC == 0) {
        return;
    }
    o = obj;
    off = 0;
    for (i = 0; i < lbl_803863FC; i++) {
        n = fn_8010E49C(*(u32 *)(o + 0x54));
        t = (u32 *)fn_8010E420(*(u32 *)(o + 0x54));
        g = lbl_803863F8 + off + 0x40;
        for (j = 0; j < n; j++) {
            fn_80110844(obj, *(u32 *)(g + 0x0), *(s16 *)((u8 *)t + 0x14),
                        *(u8 *)(g + 0x8), *(u32 *)(g + 0x14), g + 0x18, g + 0x30,
                        (u8 *)t + 8, *(u32 *)t, *(s16 *)((u8 *)t + 0x16),
                        *(u32 *)(g + 0x4), *(f32 *)(g + 0x10),
                        *(f32 *)((u8 *)t + 4));
            t = (u32 *)((u8 *)t + 0x18);
        }
        o += 0x40;
        off += 0x40;
    }
    lbl_803863FC = 0;
}
