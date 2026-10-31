#include "types.h"

s32 DBQueryData();                                  /* extern */
s32 DBRead(void *, s32);                        /* extern */
void CircleBufferWriteBytes(void *, void *, s32);               /* extern */
__declspec(section ".data") extern M2C_UNK lbl_80384CA0;

u32 gdev_cc_peek(u32 arg0) {
    u8 sp8[0x4F4];
    s32 temp_r3;

    temp_r3 = DBQueryData();
    if (temp_r3 <= 0) {
        return 0U;
    }
    if (DBRead(sp8, temp_r3) == 0) {
        CircleBufferWriteBytes(&lbl_80384CA0, sp8, temp_r3);
    } else {
        return -0x2719U;
    }
    return (u32) temp_r3;
}
