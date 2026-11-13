#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80223A50;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802A3050;
extern const f32 lbl_803870B8;
extern const f32 lbl_803870C8;

void fn_80026310(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5) {
    s16 temp_r0;
    s16 temp_r3;
    s16 temp_r3_2;

    if ((u8) arg1 < 4U) {
        if (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 0) && ((u8) arg1 != 0)) {
            temp_r3 = *((u8 *)&lbl_80223A50 + (M2C_FIELD(((u8 *)&lbl_802A3050 + (arg3 * 0x28)), s16 *, 0x1C) * 2));
            if ((temp_r3 > 0) && (temp_r3 < 0x115)) {
                fn_800911D4((u32) temp_r3, arg2, 0U, arg0, arg0, (u32) (u8) arg1, M2C_ERROR(/* Read from unset register $r9 */), lbl_803870C8, lbl_803870B8);
            }
        } else {
            temp_r0 = *((u8 *)&lbl_80223A50 + (M2C_FIELD(((u8 *)&lbl_802A3050 + (arg3 * 0x28)), s16 *, 0x1C) * 2));
            if ((temp_r0 > 0) && (temp_r0 < 0x115)) {
                fn_80091A44((u32) (u8) arg1, (u32) temp_r0, 0U, 0U, arg0, lbl_803870C8, lbl_803870B8, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */));
            }
        }
    } else {
        temp_r3_2 = *((u8 *)&lbl_80223A50 + (M2C_FIELD(((u8 *)&lbl_802A3050 + (arg3 * 0x28)), s16 *, 0x1C) * 2));
        if ((temp_r3_2 > 0) && (temp_r3_2 < 0x115)) {
            fn_800911D4((u32) temp_r3_2, arg2, 0U, arg0, arg0, (u32) (u8) arg1, M2C_ERROR(/* Read from unset register $r9 */), lbl_803870C8, lbl_803870B8);
        }
    }
}
