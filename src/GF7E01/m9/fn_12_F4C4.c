#include "types.h"

extern void fn_801148EC(s32, s32);
extern s16 fn_80091020(s32, f32);
extern void fn_800D31D8(void *, s32, f32);
extern f32 lbl_12_rodata_758[];
extern f32 lbl_12_rodata_75C[];

void fn_12_F4C4(u8 *arg0) {
    s8 a = *(s8 *) (arg0 + 0x203);
    u32 *q;

    if (a > 0) {
        fn_801148EC(a, 0);
    }
    if (*(s32 *) (arg0 + 0x204) >= 0) {
        fn_80091020(*(s32 *) (arg0 + 0x204), lbl_12_rodata_758[0]);
    }
    q = *(u32 **) (arg0 + 0x20C);
    {
        u8 c = 0;

        if (q != 0 && *q == *(u32 *) (arg0 + 0x210)) {
            c = 1;
        }
        if (c != 0) {
            fn_800D31D8(arg0 + 0x20C, 1, lbl_12_rodata_75C[0]);
        }
    }
}
