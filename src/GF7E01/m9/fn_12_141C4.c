#include "types.h"

extern const f32 lbl_12_rodata_87C[];
extern f32 fn_80070990(u32, void *, f32);
extern void fn_801621B0(s32, f32);

void fn_12_141C4(u8 *p) {
    f32 x = fn_80070990(*(u32 *)(p + 0xa8), p + 0x40, lbl_12_rodata_87C[0]);

    if (*(f32 *)(p + 0x184) < x) {
        x = *(f32 *)(p + 0x184);
    }
    fn_801621B0(0x3e1, x);
}
