#include "types.h"

extern void fn_800D31D8(void *, s32, f32);
extern void fn_80067B58(s32);
extern const f32 lbl_14_rodata_130;

void fn_14_35BC(u8 *self) {
    fn_800D31D8(self + 0x100, 1, lbl_14_rodata_130);
    if (*(s16 *)(self + 0xDC) >= 0) {
        fn_80067B58(*(s16 *)(self + 0xDC));
    }
}
