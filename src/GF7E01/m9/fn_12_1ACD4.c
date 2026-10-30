#include "types.h"

extern void fn_800D31D8(void *, s32, f32);
extern f32 lbl_12_rodata_ACC[];

void fn_12_1ACD4(u8 *arg0) {
    u32 *q = *(u32 **) (arg0 + 0x270);
    u8 c = 0;

    if (q != 0 && *q == *(u32 *) (arg0 + 0x274)) {
        c = 1;
    }
    if (c) {
        fn_800D31D8(arg0 + 0x270, 1, lbl_12_rodata_ACC[0]);
    }
}
