#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern const f32 lbl_8038A5D8;
extern const f32 lbl_8038A5F8;

u32 fn_80117154(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4) {
extern u32 fn_801172B4();
extern u32 fn_801172B8();
extern u32 fn_8011A950();
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f2;
    u32 temp_r3;

    temp_r3 = fn_8003D1D4((u32) &lbl_802B2900, arg0, -1U, 0x200U);
    if (temp_r3 != 0) {
        temp_f1 = M2C_FIELD(arg2, f32 *, 4);
        M2C_FIELD(temp_r3, f32 *, 0x100) = (f32) M2C_FIELD(arg2, f32 *, 0);
        M2C_FIELD(temp_r3, f32 *, 0x104) = temp_f1;
        M2C_FIELD(temp_r3, f32 *, 0x108) = (f32) M2C_FIELD(arg2, f32 *, 8);
        fn_8002010C(temp_r3, 2U, temp_f1, 0);
        M2C_FIELD(temp_r3, s16 *, 0xC8) = 0x100;
        M2C_FIELD(temp_r3, u32 *, 0xC4) = (u32) fn_8011A950;
        M2C_FIELD(temp_r3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3, u16 *, 6) & 0xFFFFFFFD);
        temp_f2 = M2C_FIELD(arg1, f32 *, 0);
        M2C_FIELD(temp_r3, u32 *, 0x20) = (u32) fn_801172B8;
        temp_f1_2 = M2C_FIELD(arg1, f32 *, 4);
        M2C_FIELD(temp_r3, u32 *, 0x28) = (u32) fn_801172B4;
        temp_f0 = M2C_FIELD(arg1, f32 *, 8);
        M2C_FIELD(temp_r3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3, u16 *, 6) | 1);
        M2C_FIELD(temp_r3, s8 *, 0xEC) = 1;
        M2C_FIELD(temp_r3, s8 *, 0xED) = -1;
        M2C_FIELD(temp_r3, s16 *, 0xE2) = 0x50;
        M2C_FIELD(temp_r3, f32 *, 0xE4) = (f32) lbl_8038A5F8;
        M2C_FIELD(temp_r3, f32 *, 0xE8) = (f32) lbl_8038A5D8;
        M2C_FIELD(temp_r3, s8 *, 0xE0) = 0;
        M2C_FIELD(temp_r3, s8 *, 0xE1) = 0;
        M2C_FIELD(temp_r3, f32 *, 0xF0) = (f32) lbl_8038A5D8;
        M2C_FIELD(temp_r3, s32 *, 0x138) = 0;
        M2C_FIELD(temp_r3, s32 *, 0x134) = 0;
        M2C_FIELD(temp_r3, s32 *, 0x130) = 0;
        M2C_FIELD(temp_r3, f32 *, 0x80) = temp_f2;
        M2C_FIELD(temp_r3, f32 *, 0x84) = temp_f1_2;
        M2C_FIELD(temp_r3, f32 *, 0x88) = temp_f0;
        M2C_FIELD(temp_r3, f32 *, 0x170) = temp_f2;
        M2C_FIELD(temp_r3, f32 *, 0x174) = temp_f1_2;
        M2C_FIELD(temp_r3, f32 *, 0x178) = temp_f0;
        M2C_FIELD(temp_r3, s8 *, 0xAC) = 5;
        M2C_FIELD(temp_r3, s16 *, 0x180) = -1;
        fn_800D12C0((s32) temp_r3, 0x18, temp_r3 + 0x40, temp_r3 + 0x80, 1);
        M2C_FIELD(temp_r3, s8 *, 0xEE) = (s8) arg3;
        M2C_FIELD(temp_r3, s8 *, 0xEF) = (s8) arg4;
        return temp_r3;
    }
    return 0U;
}
