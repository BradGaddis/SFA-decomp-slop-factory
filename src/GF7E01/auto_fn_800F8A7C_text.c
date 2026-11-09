#include "types.h"

f32 fn_800F86BC(u8 *, u8 *, u8 *, u8 *, u8 *);
void fn_800F9378(u8 *);
f32 fn_800FA5C8(u8 *, u8 *, u8 *, u8 *);
void fn_800FA944(f32 *, u8 *, u8 *, u8 *, u8 *, f32);

extern f32 lbl_80389BA8;

void fn_800F8A7C(u8 *arg0)
{
    f32 temp_f31;
    f32 var_f30;

    *(f32 *)(arg0 + 0x1D0) = *(f32 *)(arg0 + 0x80);
    *(f32 *)(arg0 + 0x1D4) = *(f32 *)(arg0 + 0x84);
    *(f32 *)(arg0 + 0x1D8) = *(f32 *)(arg0 + 0x88);
    var_f30 = *(f32 *)(arg0 + 0x230) + *(f32 *)(arg0 + 0x228);
    if (var_f30 > *(f32 *)(arg0 + 0x22C)) {
        temp_f31 = lbl_80389BA8;
        while (var_f30 >= *(f32 *)(arg0 + 0x22C)) {
            var_f30 -= *(f32 *)(arg0 + 0x22C);
            *(s32 *)(arg0 + 0x20C) += 1;
            if (*(s32 *)(arg0 + 0x20C) >= *(s32 *)(*(u32 *)(arg0 + 0x120) + 8)) {
                *(s32 *)(arg0 + 0x20C) = 0;
            }
            fn_800F9378(arg0);
            *(f32 *)(arg0 + 0x234) = temp_f31;
            *(f32 *)(arg0 + 0x22C) = fn_800FA5C8(arg0 + 0x130, arg0 + 0x150, arg0 + 0x160, arg0 + 0x140);
        }
        *(f32 *)(arg0 + 0x230) = var_f30;
        {
            f32 zero = lbl_80389BA8;

            if (*(f32 *)(arg0 + 0x230) < zero) {
                *(f32 *)(arg0 + 0x234) = zero;
                *(f32 *)(arg0 + 0x230) += *(f32 *)(arg0 + 0x228);
            } else {
                *(f32 *)(arg0 + 0x234) = fn_800F86BC(arg0 + 0x130, arg0 + 0x150, arg0 + 0x160, arg0 + 0x140, arg0);
            }
        }
    } else if (var_f30 == *(f32 *)(arg0 + 0x22C)) {
        *(s32 *)(arg0 + 0x20C) += 1;
        if (*(s32 *)(arg0 + 0x20C) >= *(s32 *)(*(u32 *)(arg0 + 0x120) + 8)) {
            *(s32 *)(arg0 + 0x20C) = 0;
        }
        fn_800F9378(arg0);
        *(f32 *)(arg0 + 0x22C) = fn_800FA5C8(arg0 + 0x130, arg0 + 0x150, arg0 + 0x160, arg0 + 0x140);
        {
            f32 temp = lbl_80389BA8;

            *(f32 *)(arg0 + 0x234) = temp;
            *(f32 *)(arg0 + 0x230) = temp;
        }
    } else {
        *(f32 *)(arg0 + 0x234) = fn_800F86BC(arg0 + 0x130, arg0 + 0x150, arg0 + 0x160, arg0 + 0x140, arg0);
    }
    fn_800FA944((f32 *)(arg0 + 0x80), arg0 + 0x130, arg0 + 0x150, arg0 + 0x160, arg0 + 0x140, *(f32 *)(arg0 + 0x234));
}
