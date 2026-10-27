#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802A2B60;

u32 fn_8002617C(u32 arg0) {
    s32 temp_r3;
    void *temp_r5;

    if ((u16) arg0 >= 4U) {
        return 0U;
    }
    if ((u32) M2C_FIELD(&lbl_802A2B60, u32 *, 0x18C) == 0U) {
        return 0U;
    }
    temp_r5 = (void *)(M2C_FIELD(&lbl_802A2B60, u32 *, 0x18C) + ((arg0 * 2) & 0x1FFFE));
    temp_r3 = M2C_FIELD(temp_r5, s16 *, 0xAA);
    if (temp_r3 > 0) {
        M2C_FIELD(temp_r5, s16 *, 0xAA) = (s16) (temp_r3 - 1);
        return 1U;
    }
    M2C_FIELD(temp_r5, s16 *, 0xA2) = (s16) (M2C_FIELD(temp_r5, s16 *, 0xA2) + 1);
    return 0U;
}
