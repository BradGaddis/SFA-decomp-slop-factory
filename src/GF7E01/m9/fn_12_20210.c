#include "types.h"

extern void fn_8009145C(s32, void *, s32, s32, f32, f32);
extern f32 lbl_12_rodata_D54[];
extern f32 lbl_12_rodata_D58[];

s32 fn_12_20210(u32 arg0, u8 *arg1, u8 *arg2) {
    if (*(u8 *) (arg1 + 0x2A) == 0) {
        fn_8009145C(0x80, arg2 + 8, 0, 0, lbl_12_rodata_D54[0], lbl_12_rodata_D58[0]);
    }
    return 0;
}
