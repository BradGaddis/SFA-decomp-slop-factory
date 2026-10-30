#include "types.h"

extern s16 fn_80091020(s32, f32);
extern void fn_800D31D8(void *, s32, f32);
extern f32 lbl_12_rodata_B1C[];
extern f32 lbl_12_rodata_B24[];

void fn_12_1BC8C(u8 *arg0) {
    if (*(s32 *) (arg0 + 0x224) >= 0) {
        fn_80091020(*(s32 *) (arg0 + 0x224), lbl_12_rodata_B1C[0]);
    }
    {
        u8 c = 0;
        u32 *q = *(u32 **) (arg0 + 0x228);

        if (q != 0 && *q == *(u32 *) (arg0 + 0x22C)) {
            c = 1;
        }
        if (c) {
            fn_800D31D8(arg0 + 0x228, 1, lbl_12_rodata_B24[0]);
        }
    }
    {
        u8 c = 0;
        u32 *q = *(u32 **) (arg0 + 0x228);

        if (q != 0 && *q == *(u32 *) (arg0 + 0x22C)) {
            c = 1;
        }
        if (c) {
            fn_800D31D8(arg0 + 0x238, 1, lbl_12_rodata_B24[0]);
        }
    }
}
