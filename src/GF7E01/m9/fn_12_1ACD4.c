#include "types.h"

extern f32 lbl_12_rodata_ACC[];
extern void fn_800D31D8(void *, u32, f32);

void fn_12_1ACD4(u8 *arg0) {
    u8 ok = 0;

    if (M2C_FIELD(arg0, u32 *, 0x270) != 0
        && M2C_FIELD(M2C_FIELD(arg0, u32 *, 0x270), u32 *, 0) == M2C_FIELD(arg0, u32 *, 0x274)) {
        ok = 1;
    }
    if (ok != 0) {
        fn_800D31D8(arg0 + 0x270, 1, lbl_12_rodata_ACC[0]);
    }
}
