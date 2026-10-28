#include "types.h"
extern u32 fn_8009D8EC();
extern u32 fn_8008E480();
extern u32 fn_8008E498();
extern u32 fn_8008E5B0();
extern u32 fn_8008E610();

__declspec(section ".data") extern M2C_UNK lbl_8020B3D0;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern u32 lbl_80385F08;

u32 fn_8008EA5C(u32 arg0, u32 arg1) {
    u32 temp_r3;

    if ((u32) lbl_80385F08 != 0) {
        fn_8003CFD0((u32) &lbl_802B2900, lbl_80385F08);
    }
    temp_r3 = fn_8003D1D4((u32) &lbl_802B2900, arg0, -1U, 0x400U);
    if (temp_r3 != 0) {
        M2C_FIELD(temp_r3, s16 *, 0xE) = 0x310;
        M2C_FIELD(temp_r3, M2C_UNK **, 0x1C) = &lbl_8020B3D0;
        M2C_FIELD(temp_r3, void (**)(void *), 0x20) = (void (*)(void *))(fn_8008E610);
        M2C_FIELD(temp_r3, void (**)(void *), 0x24) = (void (*)(void *))(fn_8008E5B0);
        M2C_FIELD(temp_r3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3, u16 *, 6) | 1);
        M2C_FIELD(temp_r3, u32 (**)(u32), 0x2C) = fn_8008E498;
        M2C_FIELD(temp_r3, void (**)(s32), 0x28) = (void (*)(int))(fn_8008E480);
        M2C_FIELD(temp_r3, s16 *, 0x38) = 0;
        M2C_FIELD(temp_r3, u32 *, 0x30C) = arg1;
    }
    lbl_80385F08 = temp_r3;
    return temp_r3;
}
