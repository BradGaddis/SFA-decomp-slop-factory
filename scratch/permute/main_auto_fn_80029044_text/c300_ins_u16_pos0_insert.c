#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;

u32 fn_80029044(u32 arg0) {
    u16 s0;
    s16 temp_r3;
    s16 temp_r3_2;
    s16 temp_r3_3;
    s16 var_r3;

    if (((u16) M2C_FIELD(arg0, u16 *, 8) != 0) && (((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x142) == 2) || ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x142) == 8))) {
        fn_8003CE84((u32) &lbl_802B2900, arg0);
    }
    temp_r3 = M2C_FIELD(arg0, s16 *, 0xA2);
    if (temp_r3 > 3) {
        M2C_FIELD(arg0, s16 *, 0xAA) = (s16) (temp_r3 - 3);
    }
    M2C_FIELD(arg0, s16 *, 0xA2) = 0;
    temp_r3_2 = M2C_FIELD(arg0, s16 *, 0xA4);
    if (temp_r3_2 > 3) {
        M2C_FIELD(arg0, s16 *, 0xAC) = (s16) (temp_r3_2 - 3);
    }
    M2C_FIELD(arg0, s16 *, 0xA4) = 0;
    temp_r3_3 = M2C_FIELD(arg0, s16 *, 0xA6);
    if (temp_r3_3 > 3) {
        M2C_FIELD(arg0, s16 *, 0xAE) = (s16) (temp_r3_3 - 3);
    }
    M2C_FIELD(arg0, s16 *, 0xA6) = 0;
    var_r3 = M2C_FIELD(arg0, s16 *, 0xA8);
    if (var_r3 > 3) {
        var_r3 -= 3;
        M2C_FIELD(arg0, s16 *, 0xB0) = var_r3;
    }
    M2C_FIELD(arg0, s16 *, 0xA8) = 0;
    return (u32) var_r3;
}