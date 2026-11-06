#include "types.h"

extern void fn_8013B084(s32, s32, f32, f32, f32, f32, f32, f32, f32, f32);
extern const f32 lbl_8038B0CC;
extern u8 lbl_80336728[];

void fn_80196A5C(s32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5, f32 farg6, f32 farg7, f32 farg8) {
    u8 *temp_r4;

    temp_r4 = lbl_80336728 + (arg0 * 0x120);
    M2C_FIELD(temp_r4, f32 *, 0x14) = (f32) -farg4;
    M2C_FIELD(temp_r4, f32 *, 0x18) = (f32) -farg5;
    fn_8013B084((s32) (temp_r4 + 0xA0), (s32) temp_r4, farg3, farg2, farg0, farg1, lbl_8038B0CC, lbl_8038B0CC, lbl_8038B0CC, lbl_8038B0CC);
}
