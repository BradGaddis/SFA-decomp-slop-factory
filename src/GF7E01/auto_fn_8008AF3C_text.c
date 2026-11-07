#include "types.h"
u32 fn_80011C68();
u32 fn_800134B4();
s32 fn_8008AF3C(u8 *arg0, u8 *arg1)
{
    u8 sp8[44];
    u32 *var_r4;
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f4;
    f32 temp_f6;
    f32 temp_f6_2;
    f32 temp_f8;
    s16 temp_r3;

    if ((u32) (*(u32 *)((u8 *)(arg0) + 0xC4)) != 0U) {
        fn_800134B4(sp8, arg0 + 0x90, *(u32 *)((u8 *)(arg0) + 0xC4));
        var_r4 = (u32 *)(u32) sp8;
    } else if ((u32) (*(u32 *)((u8 *)(arg0) + 0xC8)) != 0U) {
        fn_80011C68(sp8, *(u32 *)((u8 *)(arg0) + 0xC8));
        fn_800134B4(sp8, arg0 + 0x90, sp8);
        var_r4 = (u32 *)(u32) sp8;
    } else {
        var_r4 = (u32 *)(arg0 + 0x90);
    }
    temp_r3 = (*(s16 *)((u8 *)(arg0) + 0xFC));
    temp_f6 = (*(f32 *)((u8 *)(arg1) + 0x4)) - (*(f32 *)((u8 *)(var_r4) + 0x28));
    temp_f8 = (*(f32 *)((u8 *)(arg1) + 0x0)) - (*(f32 *)((u8 *)(var_r4) + 0x24));
    temp_f6_2 = (*(f32 *)((u8 *)(arg1) + 0x8)) - (*(f32 *)((u8 *)(var_r4) + 0x2C));
    temp_f4 = (temp_f6_2 * (*(f32 *)((u8 *)(var_r4) + 0x8))) + ((temp_f8 * (*(f32 *)((u8 *)(var_r4) + 0x0))) + (temp_f6 * (*(f32 *)((u8 *)(var_r4) + 0x4))));
    temp_f2 = (temp_f6_2 * (*(f32 *)((u8 *)(var_r4) + 0x14))) + ((temp_f8 * (*(f32 *)((u8 *)(var_r4) + 0xC))) + (temp_f6 * (*(f32 *)((u8 *)(var_r4) + 0x10))));
    temp_f1 = (temp_f6_2 * (*(f32 *)((u8 *)(var_r4) + 0x20))) + ((temp_f8 * (*(f32 *)((u8 *)(var_r4) + 0x18))) + (temp_f6 * (*(f32 *)((u8 *)(var_r4) + 0x1C))));
    if ((temp_r3 & 1) && (temp_f4 > (*(f32 *)((u8 *)(arg0) + 0xF0)))) {
        return 0;
    }
    if ((temp_r3 & 2) && (temp_f4 < -(*(f32 *)((u8 *)(arg0) + 0xF0)))) {
        return 0;
    }
    if ((temp_r3 & 4) && (temp_f2 > (*(f32 *)((u8 *)(arg0) + 0xF4)))) {
        return 0;
    }
    if ((temp_r3 & 8) && (temp_f2 < -(*(f32 *)((u8 *)(arg0) + 0xF4)))) {
        return 0;
    }
    if ((temp_r3 & 0x10) && (temp_f1 > (*(f32 *)((u8 *)(arg0) + 0xF8)))) {
        return 0;
    }
    if ((temp_r3 & 0x20) && (temp_f1 < -(*(f32 *)((u8 *)(arg0) + 0xF8)))) {
        return 0;
    }
    return 1;
}

