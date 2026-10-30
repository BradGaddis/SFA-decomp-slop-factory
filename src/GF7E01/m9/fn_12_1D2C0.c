#include "types.h"

extern void fn_8009145C(s32, void *, s32, s32, f32, f32);
extern f32 lbl_12_rodata_BB0[];
extern f32 lbl_12_rodata_BB4[];

void fn_12_1D2C0(u32 arg0, u8 *arg1, u8 *arg2) {
    if (*(u8 *) (arg1 + 0x2A) == 0) {
        fn_8009145C(0x80, arg2 + 8, 0, 0, lbl_12_rodata_BB0[0], lbl_12_rodata_BB4[0]);
    }
}
