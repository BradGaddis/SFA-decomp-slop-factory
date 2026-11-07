#include "types.h"

M2C_UNK fn_80194548();                              /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802FD048;
__declspec(section ".data") extern M2C_UNK lbl_80301848;

u32 fn_8018A940(u32 *arg0, u32 arg1, u32 arg2) {
    s32 temp_cr0_lt;
    s32 temp_r31;
    s32 temp_r3;
    s32 temp_r4_2;
    s32 temp_r5;
    void *temp_r3_2;
    void *temp_r4;

    temp_r31 = *arg0;
    if ((temp_r31 >= 0) && (temp_r31 < 0x100) && (((u32 *)&lbl_80301848)[temp_r31] != 0U)) {
        temp_r5 = temp_r31 * 0x48;
        *((u8 *)&lbl_802FD048 + temp_r5) = 4;
        temp_r4 = (u8 *)&lbl_802FD048 + temp_r5;
        M2C_FIELD(temp_r4, f32 *, 0x1C) = (f32) M2C_FIELD(temp_r4, f32 *, 0x14);
    }
    fn_80194548();
    temp_r3 = fn_8018CE38(M2C_FIELD(((u8 *)&lbl_802FD048 + (temp_r31 * 0x48)), s32 *, 0x2C), temp_r31 + 1);
    temp_cr0_lt = temp_r3 < 0;
    if ((temp_r3 >= 0) && (temp_r3 >= 0) && (temp_r3 < 0x100) && (((u32 *)&lbl_80301848)[temp_r3] != 0U)) {
        temp_r4_2 = temp_r3 * 0x48;
        *((u8 *)&lbl_802FD048 + temp_r4_2) = 4;
        temp_r3_2 = (u8 *)&lbl_802FD048 + temp_r4_2;
        M2C_FIELD(temp_r3_2, f32 *, 0x1C) = (f32) M2C_FIELD(temp_r3_2, f32 *, 0x14);
    }
    return 0U;
}
