#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern f64 lbl_802173A0;
__declspec(section ".data") extern M2C_UNK lbl_802173D8;
__declspec(section ".data") extern s32 lbl_8034AEB0;
__declspec(section ".data") extern s32 lbl_80350B18;
__declspec(section ".data") extern s32 lbl_80350B60;

void fn_801A2408(u32 arg0, u32 arg1, f32 farg0) {
    s32 spC;
    s32 sp8;
    s32 temp_r30_2;
    s8 temp_r30;

    if (arg0 == 0) {
        fn_8019EA08((u32) &lbl_802173D8);
        return;
    }
    temp_r30 = (s8) M2C_FIELD(arg0, u8 *, 1);
    if ((s32) arg1 != (s8) M2C_FIELD(arg0, u8 *, 0x72)) {
        fn_8019DBD0();
        M2C_FIELD(arg0, u8 *, 0x72) = (u8) arg1;
        if ((temp_r30 == 3) || (temp_r30 == 4)) {
            if ((s32) arg1 == 1) {
                fn_801A55EC(M2C_FIELD(arg0, s32 *, 0xC), 0, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */));
            } else {
                fn_801A55EC(M2C_FIELD(arg0, s32 *, 0xC), 1, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */));
                M2C_FIELD(arg0, s32 *, 0xA0) = (s32) lbl_8034AEB0;
            }
            temp_r30_2 = lbl_80350B18;
            lbl_80350B18 = 0;
            fn_801A2934(arg0, (u32) &spC, (u32) &sp8, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */));
            lbl_80350B18 = temp_r30_2;
            M2C_FIELD(arg0, u32 *, 0x9C) = fn_801EFB1C((f32) lbl_80350B60 * ((f32) spC / (f32) sp8), (f32) lbl_802173A0);
        }
        fn_8019DBB0();
    }
}
