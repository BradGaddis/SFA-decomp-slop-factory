#include "types.h"
extern u32 fn_800C4068();
extern u32 fn_800C40E8();
extern u32 fn_800C44BC();

__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern u32 lbl_80386140;

u32 fn_800C3EF0(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    u32 temp_r3;

    temp_r3 = fn_8003D1D4((u32) &lbl_802B2900, arg0, -1U, 0x94U);
    if (temp_r3 != 0) {
        M2C_FIELD(temp_r3, u32 (**)(u32), 0x20) = fn_800C44BC;
        M2C_FIELD(temp_r3, u32 (**)(u32, f32, f32, f32, f32, f32), 0x2C) = (unsigned int (*)(unsigned int, float, float, float, float, float))(fn_800C40E8);
        M2C_FIELD(temp_r3, u32 (**)(s32), 0x28) = fn_800C4068;
        M2C_FIELD(temp_r3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3, u16 *, 6) | 1);
        lbl_80386140 = fn_8015FFD4(0x20);
        M2C_FIELD(temp_r3, u32 *, 0x3C) = fn_8015FFD4(0x8E70);
        M2C_FIELD(M2C_FIELD(temp_r3, u32 *, 0x3C), s32 *, 8) = 0x8000;
        M2C_FIELD(M2C_FIELD(temp_r3, u32 *, 0x3C), u32 *, 0xC) = fn_8015FFD4(M2C_FIELD(M2C_FIELD(temp_r3, u32 *, 0x3C), s32 *, 8));
        M2C_FIELD(M2C_FIELD(temp_r3, u32 *, 0x3C), u32 *, 0x10) = fn_8015FFD4(0x1C800);
        M2C_FIELD(temp_r3, u32 *, 0x40) = fn_8015FFD4(0x150C);
        M2C_FIELD(temp_r3, s32 *, 0x68) = 0;
        M2C_FIELD(temp_r3, s32 *, 0x6C) = 0;
        M2C_FIELD(temp_r3, s32 *, 0x48) = 0x12C;
        M2C_FIELD(temp_r3, s32 *, 0x4C) = -0x64;
        M2C_FIELD(temp_r3, s32 *, 0x50) = 0x100;
        M2C_FIELD(temp_r3, s32 *, 0x54) = 0xE4;
        M2C_FIELD(temp_r3, s32 *, 0x48) = 0;
        M2C_FIELD(temp_r3, s32 *, 0x4C) = -0x10;
        M2C_FIELD(temp_r3, s32 *, 0x50) = 0x280;
        M2C_FIELD(temp_r3, s32 *, 0x54) = 0x1C8;
        M2C_FIELD(temp_r3, s32 *, 0x58) = 0;
        M2C_FIELD(temp_r3, s32 *, 0x5C) = 0;
        M2C_FIELD(temp_r3, s32 *, 0x60) = 0x100;
        M2C_FIELD(temp_r3, s32 *, 0x64) = 0xE4;
        M2C_FIELD(temp_r3, s32 *, 0x70) = 0;
        M2C_FIELD(temp_r3, s32 *, 0x74) = 0;
        M2C_FIELD(temp_r3, s32 *, 0x84) = 0;
        M2C_FIELD(temp_r3, s32 *, 0x88) = 0;
        M2C_FIELD(temp_r3, s32 *, 0x7C) = 0x1E;
        M2C_FIELD(temp_r3, u32 *, 0x38) = arg1;
        M2C_FIELD(temp_r3, u32 *, 0x8C) = arg2;
        fn_8001ACA4(temp_r3, arg2, arg3, 0U, 0U);
    }
    return temp_r3;
}
