#include "types.h"

s32 fn_80200018();
s32 fn_80200020(M2C_UNK *, s32);
__declspec(section ".data") extern M2C_UNK lbl_80384780;
u32 ddh_cc_peek(u32 arg0) {
    u8 sp8[0x800];
    s32 temp_r3;
    temp_r3 = fn_80200018();
    if (temp_r3 > 0) goto b2;
    return 0U;
b2:
    if (fn_80200020((M2C_UNK *) sp8, temp_r3) != 0) goto b4;
    CircleBufferWriteBytes(&lbl_80384780, (M2C_UNK *) sp8, temp_r3);
    goto b5;
b4:
    return -0x2719U;
b5:
    return (u32) temp_r3;
}