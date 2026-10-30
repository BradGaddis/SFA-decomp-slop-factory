#include "types.h"

extern void fn_800D31D8(void *, s32, f32);
extern const f32 lbl_15_rodata_1B4;

void fn_15_3C48(u8 *self) {
    fn_800D31D8(self + 0xC0, 1, lbl_15_rodata_1B4);
    fn_800D31D8(self + 0xC8, 1, lbl_15_rodata_1B4);
    fn_800D31D8(self + 0xE4, 1, lbl_15_rodata_1B4);
}
