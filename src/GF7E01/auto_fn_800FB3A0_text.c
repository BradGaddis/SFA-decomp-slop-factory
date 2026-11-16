#include "types.h"

extern f32 lbl_80389C48;
extern void fn_8016F89C(void *self);

void fn_800FB3A0(u8 *self, s32 v, s32 n, f32 a, f32 b, f32 c)
{
    s32 rem = n;

    *(u32 *)(self + 0x40) |= 0x20000;
    if (v == -1) {
        f32 step = a * *(f32 *)(self + 0x20);
        f32 k = lbl_80389C48;

        while (rem > 0) {
            *(f32 *)(self + 0x10) = k * *(f32 *)(self + 0x18) + b;
            *(f32 *)(self + 0x14) = c;
            fn_8016F89C(self);
            rem = rem - 1;
            *(f32 *)self = *(f32 *)self - step;
        }
    } else {
        f32 step = a * *(f32 *)(self + 0x20);

        while (rem > 0) {
            *(f32 *)(self + 0x10) = b + (f32)(v % 10) * *(f32 *)(self + 0x18);
            *(f32 *)(self + 0x14) = c;
            if (rem < n && *(f32 *)(self + 0x10) == b) {
                if (v / 100 != 0 || v % 100 >= 10) {
                    fn_8016F89C(self);
                }
            } else {
                fn_8016F89C(self);
            }
            *(f32 *)self = *(f32 *)self - step;
            v = v / 10;
            rem = rem - 1;
        }
    }
}
