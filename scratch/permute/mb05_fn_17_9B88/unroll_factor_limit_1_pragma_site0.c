#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern f32 lbl_80385B00;
extern f32 lbl_80385B08;
extern const f32 lbl_17_rodata_C0;
extern const f32 lbl_17_rodata_C8;
extern const f32 lbl_17_rodata_CC;
extern const f32 lbl_17_rodata_E0;
extern const f32 lbl_17_rodata_F4;
extern const f32 lbl_17_rodata_104;
extern const f32 lbl_17_rodata_1F4;
extern const f32 lbl_17_rodata_1F8;
extern const f32 lbl_17_rodata_1FC;

extern f32 fn_8003C844(f32);
extern f32 fn_8003C180(s32, f32, f32, f32);

void fn_17_9B88(u8 *self) {
    u8 *q = *(u8 **)(self + 0x100);

    if (*(u8 *)(q + 0x1FF) == 2) {
        if (*(u8 *)(q + 0x20C) != 0) {
            *(f32 *)(self + 0x118) -= lbl_17_rodata_1F4;
            if (lbl_17_rodata_C0 > *(f32 *)(self + 0x118)) {
                *(f32 *)(self + 0x118) = lbl_17_rodata_C0;
            }
        } else if (*(f32 *)(self + 0x118) < lbl_17_rodata_1F8) {
            *(f32 *)(self + 0x118) += lbl_17_rodata_1FC;
            if (*(f32 *)(self + 0x118) > lbl_17_rodata_1F8) {
                *(f32 *)(self + 0x118) = lbl_17_rodata_1F8;
                *(u8 *)(q + 0x23D) = 1;
            }
        }
        *(f32 *)(self + 0x114) -= *(f32 *)(self + 0x118) * lbl_80385B00;
        *(f32 *)(self + 0x114) = fn_8003C844(*(f32 *)(self + 0x114));
    } else {
        switch (*(s32 *)(self + 0x34)) {
        case 0:
            if (*(u8 *)(q + 0x19C) != 0) {
                *(s32 *)(self + 0x34) += 1;
            }
            break;
        case 1:
            *(f32 *)(q + 0x1A0) -= lbl_80385B08;
            if (*(f32 *)(q + 0x1A0) <= lbl_17_rodata_C0) {
                *(f32 *)(q + 0x1A0) = lbl_17_rodata_CC;
                *(u8 *)(q + 0x19C) = 0;
                *(f32 *)(self + 0x110) += lbl_17_rodata_104;
                if (*(f32 *)(self + 0x110) >= lbl_17_rodata_C8) {
                    *(f32 *)(self + 0x110) = lbl_17_rodata_C0;
                }
                *(s32 *)(self + 0x34) -= 1;
            }
            break;
        }
        *(f32 *)(self + 0x114) = fn_8003C180(
            1, lbl_17_rodata_104, lbl_17_rodata_C0,
            *(f32 *)(*(u8 **)(self + 0x100) + 0x1A0) * lbl_17_rodata_F4);
        *(f32 *)(self + 0x114) =
            fn_8003C844(*(f32 *)(self + 0x110) + *(f32 *)(self + 0x114));
    }
    *(s32 *)(self + 0x98) = -(s32)(lbl_17_rodata_E0 * *(f32 *)(self + 0x114));
}
