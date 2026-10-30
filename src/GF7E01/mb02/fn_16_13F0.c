#include "types.h"

extern void fn_800D31D8(void *, s32, f32);
extern const f32 lbl_16_rodata_23C;

void fn_16_13F0(u8 *self) {
    if (*(s32 *)(self + 0x2B4) > 0) {
        fn_800D31D8(self + 0x2AC, 1, lbl_16_rodata_23C);
    }
}
