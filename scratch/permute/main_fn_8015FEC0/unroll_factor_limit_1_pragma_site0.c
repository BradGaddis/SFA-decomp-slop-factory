#pragma ppc_unroll_factor_limit 1
#include "types.h"

M2C_UNK fn_801818A4();                              /* extern */
extern void *__restrict lbl_803869E0;
extern volatile f32 lbl_8038AC10;
extern const f32 lbl_8038AC14;

u32 fn_8015FEC0(f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4) {
    s32 temp_r3;
    s32 sp8;
    s32 spC;
    void *__restrict temp_r31;

    temp_r3 = fn_8017528C();
    sp8 = temp_r3;
    temp_r31 = lbl_803869E0;
    if ((u8) M2C_FIELD(temp_r31, u8 *, 0x18) != 0) {
        fn_801891D4(fn_80141898((u32) temp_r3) == 0, lbl_8038AC10, lbl_8038AC10, (f32) M2C_FIELD(temp_r31, u16 *, 4), (f32) M2C_FIELD(temp_r31, u16 *, 8), lbl_8038AC10, lbl_8038AC14, M2C_ERROR(/* Read from unset register $f7 */));
    } else {
        fn_801891D4(1U, lbl_8038AC10, lbl_8038AC10, (f32) M2C_FIELD(temp_r31, u16 *, 4), (f32) M2C_FIELD(temp_r31, u16 *, 8), lbl_8038AC10, lbl_8038AC14, M2C_ERROR(/* Read from unset register $f7 */));
    }
    fn_80189314(0U, 0U, (u32) M2C_FIELD(lbl_803869E0, u16 *, 4), (u32) M2C_FIELD(lbl_803869E0, u16 *, 8));
    fn_801818A4();
    spC = fn_8017528C() - sp8;
    return fn_801767B4((u32) &sp8, 1U, 1U);
}
