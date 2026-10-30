#include "types.h"

extern const f32 lbl_18_rodata_74;

void fn_18_49B4(u8 *self) {
    f32 v;

    v = *(f32 *)(*(u8 **)(self + 0x10) + 0x16C);
    if (v < lbl_18_rodata_74) {
        v = -v;
    }
    *(s32 *)(self + 0x90) = (s32)(-v);
}
