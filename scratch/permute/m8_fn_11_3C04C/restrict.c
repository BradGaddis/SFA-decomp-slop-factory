#include "types.h"

typedef f32 A16[4] __attribute__((aligned(16)));

extern s32 fn_11_3D610(u8 *);
extern void fn_800FE83C(s32, s32, f32, f32, f32);
extern void fn_11_41E04(f32 *, u8 *, u8 *);
extern void fn_8010A730(f32 *, f32);
extern void fn_8010A61C(s32, u8 *);

void fn_11_3C04C(u8 *__restrict self, u8 *__restrict a, u8 *__restrict b, f32 t) {
    A16 v;
    s32 r;
    u8 *q;

    if (*(s16 *)(self + 0xF4) <= 0)
        return;
    r = fn_11_3D610(a);
    fn_800FE83C(0, r, *(f32 *)(self + 0x80), *(f32 *)(self + 0x84),
                *(f32 *)(self + 0x88));
    if (r != 1 && r != 3)
        return;
    q = *(u8 **)(b + 0xC0);
    if (q != 0) {
        fn_11_41E04(v, q, b + 0x40);
        fn_8010A730(v, t);
    } else {
        fn_8010A61C(0, self);
    }
}
