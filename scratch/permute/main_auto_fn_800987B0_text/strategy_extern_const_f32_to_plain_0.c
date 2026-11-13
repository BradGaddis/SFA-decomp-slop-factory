#include "types.h"

extern f32 lbl_803887A8;
extern f32 lbl_803887AC;

u32 fn_800987B0(u32 arg0, u32 arg1, u32 arg2) {
    u32 temp_r3;

    if ((u8) M2C_FIELD(arg1, u8 *, 0x2A) != 0) {
        return 0U;
    }
    if (((s16) M2C_FIELD(arg0, s16 *, 0x17C) <= 0) && ((s16) M2C_FIELD(arg0, s16 *, 0xDE) > 0)) {
        M2C_FIELD(arg0, s16 *, 0x174) = 4;
        temp_r3 = fn_8001EEC0(arg1, arg1);
        M2C_FIELD(arg0, u16 *, 0xE2) = (u16) (M2C_FIELD(arg0, u16 *, 0xE2) + temp_r3);
        M2C_FIELD(arg0, s16 *, 0xDE) = (s16) (M2C_FIELD(arg0, s16 *, 0xDE) - temp_r3);
        fn_800EB088(arg2 + 8, (u32) M2C_FIELD(arg1, u8 *, 0x2A), 5U, 0U);
        if ((s16) M2C_FIELD(arg0, s16 *, 0xDE) <= 0) {
            fn_80020FD4(arg0);
            M2C_FIELD(arg0, u16 *, 6) = (u16) (M2C_FIELD(arg0, u16 *, 6) & 0xFFFFFFFD);
            if ((s16) M2C_FIELD(arg0, s16 *, 0x17A) == 0) {
                M2C_FIELD(arg0, s16 *, 0x17A) = 7;
            } else {
                M2C_FIELD(arg0, s16 *, 0x17A) = 8;
            }
            M2C_FIELD(arg0, s32 *, 0x16C) = 0x3C00;
            return 1U;
        }
        fn_8009145C(0x36U, arg0 + 0x100, 0U, 0U, M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), lbl_803887A8, lbl_803887AC);
        goto block_10;
    }
block_10:
    return 0U;
}
