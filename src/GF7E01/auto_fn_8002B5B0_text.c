#include "types.h"

u32 fn_8002B934();
extern f32 lbl_80385B08;
extern const f32 lbl_80387220;
extern f32 lbl_8038722C;
extern const f32 lbl_80387230;

void fn_8002B5B0(void *arg0) {
    u8 *temp_r3;
    s32 temp_r0;
    s32 var_r0;
    f32 a;
    f32 b;
    f32 c;

    temp_r3 = (u8 *) fn_8002B934();
    if (temp_r3 != 0) {
        temp_r0 = M2C_FIELD(arg0, s32 *, 0xC8);
        switch (temp_r0) {
        case 3: var_r0 = 0; break;
        case 6: var_r0 = 1; break;
        case 8: var_r0 = 3; break;
        default: var_r0 = 2; break;
        }
        temp_r3 += var_r0 * 4;
        a = M2C_FIELD(temp_r3, f32 *, 0x29C) * lbl_80385B08;
        b = lbl_8038722C * a;
        c = b / lbl_80387230;
        M2C_FIELD(arg0, s32 *, 0x90) = (s32) ((c * lbl_80387220) + (f32) M2C_FIELD(arg0, s32 *, 0x90));
    }
}
