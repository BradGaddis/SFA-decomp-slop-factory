#include "types.h"
extern const f32 lbl_16_rodata_23C[];
extern const f32 lbl_16_rodata_2AC[];
extern const f32 lbl_16_rodata_2B0[];
extern const f32 lbl_16_rodata_26C[];
extern f32 fn_800317AC(s32, f32, f32, f32);
void fn_16_1E78(u8 *self) {
    u8 *p = *(u8 **) (self + 0xe0);
    if (p != 0 && *(u32 *) p != *(u32 *) (self + 0xe4)) {
        p = 0;
    }
    if (p != 0) {
        if (*(s16 *) (p + 0xde) > 0) {
            f32 x = *(f32 *) (p + 0x328);
            f32 f1 = *(f32 *) (self + 0x84);
            f32 f2;
            if (x > lbl_16_rodata_23C[0]) {
                f2 = lbl_16_rodata_2B0[0];
            } else {
                f2 = lbl_16_rodata_2AC[0];
            }
            *(f32 *) (self + 0x84) = fn_800317AC(0x44c, f1, f2, lbl_16_rodata_26C[0]);
        }
    }}
