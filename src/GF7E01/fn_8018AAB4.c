#include "types.h"

M2C_UNK fn_801944B8(u32, void *);                   /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802FD048;
__declspec(section ".data") extern M2C_UNK lbl_80301848;

u32 fn_8018AAB4(u32 arg0, f32 farg0) {
    s32 temp_r31;
    s32 temp_r3;
    void *temp_r4;

    temp_r31 = M2C_FIELD(arg0, s32 *, 0);
    if ((temp_r31 < 0) || (temp_r31 >= 0x100)) {
        return 0x80000019U;
    }
    if (((u32 *) &lbl_80301848)[temp_r31] == 0U) {
        return 0x80000000U;
    }
    if (temp_r31 != fn_8018CCF4(M2C_FIELD(arg0, u32 *, 8))) {
        return 0x80000014U;
    }
    temp_r4 = (u8 *) &lbl_802FD048;
    temp_r4 = (void *) ((u8 *) temp_r4 + (temp_r31 * 0x48));
    M2C_FIELD(temp_r4, f32 *, 0x28) = farg0;
    M2C_FIELD(arg0, f32 *, 0x10) = farg0;
    fn_801944B8(arg0, temp_r4);
    temp_r3 = fn_8018CE38(M2C_FIELD(arg0, u32 *, 8), temp_r31 + 1);
    if (temp_r3 >= 0) {
        {
            u8 *q = (u8 *) &lbl_802FD048;
            q = (u8 *) ((u8 *) q + (temp_r3 * 0x48));
            M2C_FIELD(q, f32 *, 0x28) = farg0;
        }
    }
    return 0U;
}
