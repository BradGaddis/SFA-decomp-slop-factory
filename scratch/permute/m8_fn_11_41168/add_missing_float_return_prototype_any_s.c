#include "types.h"

extern s32 fn_11_416B8(s32, s32, s32);
extern void fn_11_35DFC(f32 *, s16);
extern s32 fn_11_3A0F0(f32 *, f32 *);
extern void fn_11_38D38(s32, s32);
extern f32 fn_8015ECE4(f32 *);
extern void fn_8015E904(f32 *, f32 *);
extern void fn_8015E8DC(f32 *, f32 *, f32);
extern void fn_8015E874(f32 *, f32 *, f32 *);

extern const f32 lbl_11_rodata_1658;
extern f32 lbl_802A2B50[3];
extern s32 lbl_80385AFC;
extern const f32 lbl_80385B08;

void fn_11_41168(u8 *self) {
    f32 sp[8] __attribute__((aligned(16)));
#define tmp (sp + 0)
#define vec (sp + 4)
    f32 d;
    s16 m;
    s16 n;
    u8 *p;

    *(s32 *) (self + 0x94) = fn_11_416B8(*(s32 *) (self + 0x94), *(s32 *) (self + 0x19C), lbl_80385AFC);
    vec[0] = *(f32 *) (self + 0x1C0) - *(f32 *) (self + 0x80);
    vec[1] = *(f32 *) (self + 0x1C4) - *(f32 *) (self + 0x84);
    vec[2] = *(f32 *) (self + 0x1C8) - *(f32 *) (self + 0x88);
    /* add `extern f32 fn_8015ECE4(s32);` at file scope if retail shows a bare `bl` with no conversion */
    d = fn_8015ECE4(vec);
    if (d < *(f32 *) (self + 0x198) * lbl_80385B08) {
        *(f32 *) (self + 0x80) = *(f32 *) (self + 0x1C0);
        *(f32 *) (self + 0x84) = *(f32 *) (self + 0x1C4);
        *(f32 *) (self + 0x88) = *(f32 *) (self + 0x1C8);
        n = *(s16 *) (self + 0x1AE);
        m = *(s16 *) (self + 0x1B0);
        if (n != 0 && m != n) {
            *(s16 *) (self + 0x1B0) = m + 1;
            p = *(u8 **) (self + 0x108);
            fn_11_35DFC(tmp, *(s16 *) (self + 0x1B0));
            *(f32 *) (self + 0x1C0) = tmp[0];
            *(f32 *) (self + 0x1C4) = tmp[1];
            *(f32 *) (self + 0x1C8) = tmp[2];
            *(s32 *) (self + 0x19C) = fn_11_3A0F0(tmp, (f32 *) (self + 0x80));
            d = *(f32 *) (p + 4);
            if (lbl_11_rodata_1658 == d) {
                fn_11_38D38(*(s32 *) (self + 0x104), 5);
            }
            if (*(s16 *) (self + 0x1B2) == 1) {
                *(f32 *) (self + 0x194) = lbl_11_rodata_1658;
                *(f32 *) (self + 0x198) = d;
            } else {
                *(f32 *) (self + 0x198) = d;
            }
            *(f32 *) (self + 0x1B4) = lbl_802A2B50[0];
            *(f32 *) (self + 0x1B8) = lbl_802A2B50[1];
            *(f32 *) (self + 0x1BC) = lbl_802A2B50[2];
        } else if (*(s16 *) (self + 0x10E) != 0) {
            *(s16 *) (self + 0x10C) = 0;
            *(u8 **) (self + 0x108) = *(u8 **) (self + 0x104) + (*(s16 *) (self + 0x10E) << 5);
        } else {
            *(u8 **) (self + 0x108) = NULL;
        }
    } else {
        fn_8015E904(vec, vec);
        fn_8015E8DC(vec, vec, *(f32 *) (self + 0x198) * lbl_80385B08);
        fn_8015E874((f32 *) (self + 0x80), (f32 *) (self + 0x80), vec);
    }
}
