#include "types.h"

extern void fn_800D31D8(void *, s32, f32);
extern const f32 lbl_15_rodata_1B4;

void fn_15_38E8(u8 *self) {
    u8 *p;
    s32 i;

    p = self;
    for (i = 0; i < 10; i++) {
        fn_800D31D8(p + 0x104, 1, lbl_15_rodata_1B4);
        p += 8;
    }
}
