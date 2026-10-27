#include "types.h"

M2C_UNK fn_800139B8(void *, void *, M2C_UNK, void *); /* extern */
M2C_UNK fn_8007CF88();                              /* extern */
M2C_UNK fn_8007D630();                              /* extern */
extern const f32 lbl_803881EC;

void fn_8007AE00(u8 *arg0) {
    M2C_FIELD(arg0, s8 *, 0x1FC) = 1;
    M2C_FIELD(arg0, f32 *, 0x160) = (f32) lbl_803881EC;
    M2C_FIELD(arg0, f32 *, 0x164) = (f32) lbl_803881EC;
    M2C_FIELD(arg0, f32 *, 0x168) = (f32) lbl_803881EC;
    M2C_FIELD(arg0, f32 *, 0x148) = (f32) lbl_803881EC;
    M2C_FIELD(arg0, f32 *, 0x14C) = (f32) lbl_803881EC;
    M2C_FIELD(arg0, f32 *, 0x150) = (f32) lbl_803881EC;
    if ((s32) M2C_FIELD(arg0, u8 *, 0x136) == 1) {
        fn_8007D630();
    } else {
        fn_8007CF88();
    }
    fn_800139B8(arg0 + 0x274, arg0 + 0x154, 4, arg0 + 0x13C);
}
