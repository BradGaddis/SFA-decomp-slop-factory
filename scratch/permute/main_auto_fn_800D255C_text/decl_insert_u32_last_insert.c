#include "types.h"

extern const f32 lbl_8038938C;

void fn_800D255C(f32 farg0, f32 farg1, f32 farg2, f32 farg3) {
    f32 sp24;
    f32 sp20;
    f32 sp1C;
    f32 sp18;
    f32 sp14;
    f32 sp10;
    u32 spC;
    u32 *sp8;
    u32 *temp_r5;
    u32 temp_r3;
    u8 phi_r4;
    u8 phi_r4_2;
    u32 *phi_r3;
    u32 b0;

    temp_r5 = (unsigned int *) (*((u8 *)0));
    temp_r3 = M2C_FIELD(((u8 *)0), u32 *, 4);
    sp8 = temp_r5;
    spC = temp_r3;
    phi_r4 = 0U;
    if ((temp_r5 != NULL) && ((u32) *temp_r5 == temp_r3)) {
        phi_r4 = 1U;
    }
    if (phi_r4 != 0) {
        sp10 = (f32) farg0;
        sp14 = (f32) farg1;
        sp18 = (f32) farg2;
        sp1C = lbl_8038938C;
        sp20 = lbl_8038938C;
        sp24 = lbl_8038938C;
        phi_r4_2 = 0U;
        if ((sp8 != NULL) && ((u32) *sp8 == spC)) {
            phi_r4_2 = 1U;
        }
        if (phi_r4_2 != 0) {
            phi_r3 = sp8;
        } else {
            phi_r3 = NULL;
        }
        fn_800D5B94(phi_r3, &sp10, &sp1C);
    }
}
