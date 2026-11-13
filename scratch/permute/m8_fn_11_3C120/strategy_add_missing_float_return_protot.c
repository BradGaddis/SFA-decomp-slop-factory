#include "types.h"

typedef f32 A16[4] __attribute__((aligned(16)));

extern f32 lbl_11_rodata_15C8;
extern s32 fn_11_3D610(u8 *);
extern void fn_800FE83C(s32, s32, f32, f32, f32);
extern void fn_11_41E04(f32 *, u8 *, u8 *);
extern void fn_8010A730(f32 *, f32);
extern void fn_8010A61C(s32, u8 *);

void fn_11_3C120(u8 *self, u8 *a) {
    s32 r;
    A16 v;
    u8 *q;
    f32 t;
    if (*(s16 *)(self + 0xF4) <= 0) return;
    /* add `extern f32 fn_11_3D610(s32);` at file scope if retail shows a bare `bl` with no conversion */
    r = fn_11_3D610(a);
    fn_800FE83C(*(s32 *)(self + 0x94), r, *(f32 *)(self + 0x80),
                *(f32 *)(self + 0x84), *(f32 *)(self + 0x88));
    if (r != 1 && r != 3) return;
    q = *(u8 **)(self + 0xC0);
    if (q != 0) {
        if (*(s16 *)(self + 0xE0) > 0) {
            t = (f32)*(s16 *)(self + 0xDE) / (f32)*(s16 *)(self + 0xE0);
        } else {
            t = lbl_11_rodata_15C8;
        }
        fn_11_41E04(v, q, self + 0x40);
        fn_8010A730(v, t);
    } else {
        fn_8010A61C(0, self);
    }
}
