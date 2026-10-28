#include "types.h"
u32 fn_80129CDC(u32);
void fn_80129CA0(void *);


__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern M2C_UNK lbl_80385B2C;
extern const f32 lbl_8038A928;

u32 fn_80129BE4(u32 arg0, u32 arg1) {
    u32 temp_r3;
    u32 temp_r3_2;

    temp_r3_2 = fn_8015FFD4(0xA000);
    if (temp_r3_2 == 0) {
        return 0U;
    }
    temp_r3 = fn_8003D1D4((u32) &lbl_802B2900, arg0, -1U, 0x400U);
    if (temp_r3 != 0) {
        M2C_FIELD(temp_r3, u32 (**)(u32), 0x20) = fn_80129CDC;
        M2C_FIELD(temp_r3, void (**)(void *), 0x28) = fn_80129CA0;
        M2C_FIELD(temp_r3, u32 *, 0x68) = arg1;
        M2C_FIELD(temp_r3, u32 *, 0x108) = temp_r3_2;
        M2C_FIELD(temp_r3, s32 *, 0x10C) = 0;
        M2C_FIELD(temp_r3, s32 *, 0x34) = 0;
        M2C_FIELD(&lbl_80385B2C, u8 *, 1) |= 2;
        M2C_FIELD(temp_r3, f32 *, 0x110) = (f32) lbl_8038A928;
    }
    return temp_r3;
}
