#include "types.h"
extern u32 fn_800887EC();
extern u32 fn_80088810();

__declspec(section ".data") extern M2C_UNK lbl_8020B358;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;

u32 fn_800888C4(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4) {
    u32 temp_r3;

    temp_r3 = fn_8003D1D4((u32) &lbl_802B2900, arg0, -1U, 0x400U);
    if (temp_r3 != 0) {
        M2C_FIELD(temp_r3, s16 *, 0xE) = 0xE0;
        M2C_FIELD(temp_r3, M2C_UNK **, 0x1C) = &lbl_8020B358;
        M2C_FIELD(temp_r3, f32 *, 0xC4) = (f32) M2C_FIELD(arg1, f32 *, 0);
        M2C_FIELD(temp_r3, f32 *, 0xC8) = (f32) M2C_FIELD(arg1, f32 *, 4);
        M2C_FIELD(temp_r3, f32 *, 0xCC) = (f32) M2C_FIELD(arg1, f32 *, 8);
        M2C_FIELD(temp_r3, f32 *, 0x80) = (f32) M2C_FIELD(arg1, f32 *, 0);
        M2C_FIELD(temp_r3, f32 *, 0x84) = (f32) M2C_FIELD(arg1, f32 *, 4);
        M2C_FIELD(temp_r3, f32 *, 0x88) = (f32) M2C_FIELD(arg1, f32 *, 8);
        M2C_FIELD(temp_r3, s32 *, 0x90) = (s32) M2C_FIELD(arg2, s16 *, 0);
        M2C_FIELD(temp_r3, s32 *, 0x94) = (s32) M2C_FIELD(arg2, s16 *, 2);
        M2C_FIELD(temp_r3, s32 *, 0x98) = (s32) M2C_FIELD(arg2, s16 *, 4);
        fn_80014E84(temp_r3 + 0x40, arg2, 4U, arg1);
        M2C_FIELD(temp_r3, s16 *, 0xC0) = fn_80067D2C(arg3, temp_r3, 0U, temp_r3 + 0x40, arg4 | 0x1000);
        M2C_FIELD(temp_r3, u32 (**)(u32), 0x20) = fn_80088810;
        M2C_FIELD(temp_r3, void (**)(void *), 0x28) = (void (*)(void *))(fn_800887EC);
    }
    return temp_r3;
}
