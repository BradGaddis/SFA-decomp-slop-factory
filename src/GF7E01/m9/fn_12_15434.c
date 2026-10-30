#include "types.h"

extern void fn_800D31D8(void *, s32, f32);
extern void fn_80094DD0(u32);
extern f32 lbl_12_rodata_93C[];

void fn_12_15434(u8 *arg0) {
    u32 h;

    fn_800D31D8(arg0 + 0x28C, 1, lbl_12_rodata_93C[0]);
    fn_800D31D8(arg0 + 0x294, 1, lbl_12_rodata_93C[0]);
    h = *(u32 *) (arg0 + 0x150);
    if (h != 0) {
        fn_80094DD0(h);
        *(u32 *) (arg0 + 0x150) = 0;
    }
}
