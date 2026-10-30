#include "types.h"

extern f32 fn_8003C370(void *, f32, f32, f32, f32, f32);
extern const f32 lbl_18_rodata_A4;
extern const f32 lbl_18_rodata_D0;
extern const f32 lbl_18_rodata_120;
extern const f32 lbl_18_rodata_124;

void fn_18_327C(u8 *self) {
    u8 *p;
    f32 d;
    f32 r;

    p = *(u8 **)(self + 0x10);
    d = *(f32 *)(p + 0x100) - *(f32 *)(self + 0x100);
    r = fn_8003C370(p, lbl_18_rodata_120, lbl_18_rodata_A4, lbl_18_rodata_D0,
                    lbl_18_rodata_124, d);
    *(f32 *)(self + 0x100) = *(f32 *)(self + 0x100) + r;
}
