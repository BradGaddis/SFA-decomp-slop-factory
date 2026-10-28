#include "types.h"
extern u32 fn_80115D10();
extern u32 fn_80115C20();

__declspec(section ".data") extern M2C_UNK lbl_802B2900;

u32 fn_80115BB8(u32 arg0) {
    u32 temp_r3;

    temp_r3 = fn_8003D1D4((u32) &lbl_802B2900, arg0, -1U, 0x38U);
    if (temp_r3 != 0) {
        M2C_FIELD(temp_r3, u32 (**)(u32, u32, u32, u32, u32), 0x20) = fn_80115C20;
        M2C_FIELD(temp_r3, void (**)(s32, s32, s32), 0x2C) = (void (*)(int, int, int))(fn_80115D10);
        M2C_FIELD(temp_r3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3, u16 *, 6) | 1);
        M2C_FIELD(temp_r3, s32 *, 0x34) = 2;
    }
    return temp_r3;
}
