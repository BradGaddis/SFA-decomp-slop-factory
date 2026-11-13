#include "types.h"

__declspec(section ".rodata") extern const f32 lbl_17_rodata_C0;
__declspec(section ".rodata") extern const f32 lbl_17_rodata_C8;
__declspec(section ".rodata") extern const f32 lbl_17_rodata_D8;
extern f32 lbl_80385B08;
extern s32 fn_8003BF68(s32, s32, s32, f32);

void fn_17_628C(void *self) {
    f32 v;
    u8 *p;

    switch (*(s32 *) ((u8 *) self + 0x34)) {
    case 0:
        p = *(u8 **) ((u8 *) self + 0x100);
        if (*(u8 *) (p + 0x22c) == 1) {
            if (*(s32 *) ((u8 *) self + 0x10c) == 0) {
                *(u8 *) (p + 0x230) = 1;
            }
            *(s32 *) ((u8 *) self + 0x34) += 1;
        }
        return;
    case 1:
        *(f32 *) ((u8 *) self + 0x110) += lbl_80385B08 / lbl_17_rodata_D8;
        if (*(f32 *) ((u8 *) self + 0x110) >= lbl_17_rodata_C8) {
            *(f32 *) ((u8 *) self + 0x110) = lbl_17_rodata_C8;
            *(u8 *) (*(u8 **) ((u8 *) self + 0x100) + 0x22d) = 1;
            *(s32 *) ((u8 *) self + 0x34) += 1;
        }
        v = *(f32 *) ((u8 *) self + 0x110);
        *(s32 *) ((u8 *) self + 0x90) = -fn_8003BF68(0x7000, 0, 4, lbl_17_rodata_C8 - v);
        return;
    case 2:
        if (*(u8 *) (*(u8 **) ((u8 *) self + 0x100) + 0x22c) == 4) {
            *(s32 *) ((u8 *) self + 0x34) += 1;
        }
        return;
    case 3:
        *(f32 *) ((u8 *) self + 0x110) -= lbl_80385B08 / lbl_17_rodata_D8;
        if (*(f32 *) ((u8 *) self + 0x110) <= lbl_17_rodata_C0) {
            if (*(s32 *) ((u8 *) self + 0x10c) == 0) {
                *(u8 *) (*(u8 **) ((u8 *) self + 0x100) + 0x230) = 0;
            }
            *(f32 *) ((u8 *) self + 0x110) = lbl_17_rodata_C0;
            *(u8 *) (*(u8 **) ((u8 *) self + 0x100) + 0x22d) = 4;
            *(s32 *) ((u8 *) self + 0x34) = 0;
        }
        *(s32 *) ((u8 *) self + 0x90) = -fn_8003BF68(0, 0x7000, 4, *(f32 *) ((u8 *) self + 0x110));
        return;
    }
}
