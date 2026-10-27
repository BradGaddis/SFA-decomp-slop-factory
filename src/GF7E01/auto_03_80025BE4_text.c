#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802A65A0;

u32 fn_80025BE4(u32 arg0, u32 arg1, u32 arg2) {
    s32 temp_r5_2;
    void *temp_r5;

    if ((arg0 == 0) || !(M2C_FIELD(arg0, u8 *, 5) & 2)) {
        return 0U;
    }
    temp_r5_2 = M2C_FIELD(arg0, u16 *, 0xCA) - 1;
    if ((temp_r5_2 >= 0) && (temp_r5_2 < (s16) M2C_FIELD(&lbl_802A65A0, s16 *, 8))) {
        temp_r5 = (void *)(M2C_FIELD(&lbl_802A65A0, s32 *, 0) + (temp_r5_2 * 0xA0));
        if ((arg0 == (u32) M2C_FIELD(temp_r5, u32 *, 0)) && ((u32) M2C_FIELD(temp_r5, u32 *, 4) == (u32) M2C_FIELD(arg0, u32 *, 0))) {
            return (u32) temp_r5;
        }
    }
    return 0U;
}
