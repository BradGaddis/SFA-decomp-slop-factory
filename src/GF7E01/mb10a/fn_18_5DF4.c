#include "types.h"

extern void fn_8009145C(s32, void *, s32, s32, f32, f32);
extern const f32 lbl_18_rodata_74;
extern const f32 lbl_18_rodata_7C;

s32 fn_18_5DF4(u32 a1, u32 a2, u8 *a3) {
    fn_8009145C(0x80, a3 + 8, 0, 0, lbl_18_rodata_7C, lbl_18_rodata_74);
    return 0;
}
