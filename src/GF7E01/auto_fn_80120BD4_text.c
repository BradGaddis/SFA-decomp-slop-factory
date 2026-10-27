#include "types.h"

M2C_UNK fn_8006F3A0(s32, M2C_UNK, s32, f32);        /* extern */
M2C_UNK fn_8007017C(s32, M2C_UNK, s32, f32);        /* extern */
extern s32 lbl_80385DCC;
extern const f32 lbl_8038A6DC;

void fn_80120BD4(void *arg0) {
    s32 temp_r31;

    temp_r31 = M2C_FIELD(arg0, s32 *, 0xC0);
    fn_8007017C(lbl_80385DCC, 0x29, temp_r31 + 0x40, lbl_8038A6DC);
    fn_8007017C(lbl_80385DCC, 0x2A, temp_r31 + 0x40, lbl_8038A6DC);
    fn_8007017C(lbl_80385DCC, 0x2B, temp_r31 + 0x40, lbl_8038A6DC);
    fn_8007017C(lbl_80385DCC, 0x2C, temp_r31 + 0x40, lbl_8038A6DC);
    fn_8007017C(lbl_80385DCC, 0x2D, temp_r31 + 0x40, lbl_8038A6DC);
    fn_8007017C(lbl_80385DCC, 0x2E, temp_r31 + 0x40, lbl_8038A6DC);
    fn_8007017C(lbl_80385DCC, 0x2F, temp_r31 + 0x40, lbl_8038A6DC);
    fn_8007017C(lbl_80385DCC, 0x30, temp_r31 + 0x40, lbl_8038A6DC);
    fn_8006F3A0(lbl_80385DCC, 8, temp_r31 + 0x40, lbl_8038A6DC);
    fn_8007017C(lbl_80385DCC, 0x2E, temp_r31 + 0x100, lbl_8038A6DC);
    fn_8007017C(lbl_80385DCC, 0x31, temp_r31 + 0x100, lbl_8038A6DC);
}
