#include "types.h"

extern M2C_UNK fn_801818A4();                              /* extern */
extern u32 lbl_80386A50;
extern u32 lbl_80386A54;
extern u32 lbl_80386A58;
extern u32 lbl_80386A5C;

u32 fn_80177514(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    u16 s0;
    s32 temp_r30;
    u32 temp_r0;
    u32 temp_r4;
    s32 phi_r30;
    s32 phi_r29;
    u32 phi_r0;
    u32 phi_r31;

    phi_r30 = (s32) arg0;
    if (arg0 < (u32) lbl_80386A5C) {
        phi_r30 = (s32) lbl_80386A5C;
    }
    phi_r29 = (s32) arg1;
    if (arg1 < (u32) lbl_80386A58) {
        phi_r29 = (s32) lbl_80386A58;
    }
    temp_r0 = arg0 + arg2;
    temp_r4 = arg1 + arg3;
    phi_r0 = temp_r0;
    if ((u32) lbl_80386A54 < temp_r0) {
        phi_r0 = lbl_80386A54;
    }
    phi_r31 = temp_r4;
    if ((u32) lbl_80386A50 < temp_r4) {
        phi_r31 = lbl_80386A50;
    }
    temp_r30 = fn_8017528C();
    fn_80189314(phi_r30, phi_r29, phi_r0 - phi_r30, phi_r31 - phi_r29);
    fn_801818A4();
    return fn_80175404((u32) temp_r30, fn_8017528C(), 0U);
}
