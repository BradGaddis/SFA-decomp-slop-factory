#include "types.h"
extern const f32 lbl_14_rodata_1B4[];
extern const f32 lbl_14_rodata_E8[];
extern const f32 lbl_14_rodata_A8[];
extern const f32 lbl_14_rodata_B8[];
extern f32 lbl_80385B08;
extern s32 fn_8003BF68(s32, s32, s32, f32);
void fn_14_3670(u8 *self) {
    u8 *p = *(u8 **) (self + 0x10);
    u8 *q = *(u8 **) (p + 0x10);
    s16 st = *(s16 *) (q + 0xc4);
    f32 c;
    if (st == 4 || (st == 5 && *(f32 *) (q + 0xcc) < lbl_14_rodata_1B4[0])) {
        *(f32 *) (self + 0xc4) += lbl_80385B08 / lbl_14_rodata_E8[0];
    } else {
        *(f32 *) (self + 0xc4) -= lbl_80385B08 / lbl_14_rodata_E8[0];
    }
    c = *(f32 *) (self + 0xc4);
    if (c < lbl_14_rodata_A8[0]) {
        c = lbl_14_rodata_A8[0];
    } else if (c > lbl_14_rodata_B8[0]) {
        c = lbl_14_rodata_B8[0];
    }
    *(f32 *) (self + 0xc4) = c;
    *(s32 *) (self + 0x90) = fn_8003BF68(0x31c7, 0xe38, 0, *(f32 *) (self + 0xc4));
}
