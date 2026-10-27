#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802A2B60;

s32 fn_8003285C(void *__restrict arg0) {
    u8 temp_r0;
    void *__restrict temp_r5;

    if ((arg0 == NULL) || (temp_r0 = M2C_FIELD(arg0, u8 *, 0xE6), ((temp_r0 < 4U) == 0))) {
        return -1;
    }
    temp_r5 = (u8 *)&lbl_802A2B60 + (temp_r0 * 0x48);
    M2C_FIELD(temp_r5, u8 *, 0xB) = (u8) M2C_FIELD(arg0, u8 *, 0xE7);
    M2C_FIELD(temp_r5, u8 *, 0xC) = (u8) M2C_FIELD(arg0, u8 *, 0xE8);
    M2C_FIELD(temp_r5, u8 *, 0xE) = (u8) M2C_FIELD(arg0, u8 *, 0xE9);
    return 0;
}
