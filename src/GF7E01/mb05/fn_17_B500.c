#include "types.h"

extern void fn_80091E9C(s32, s32, s32, s32, f32, f32);
extern const f32 lbl_17_rodata_C0;
extern const f32 lbl_17_rodata_C8;

s32 fn_17_B500(void) {
    fn_80091E9C(0x80, 0, 0, 0, lbl_17_rodata_C8, lbl_17_rodata_C0);
    return 0;
}
