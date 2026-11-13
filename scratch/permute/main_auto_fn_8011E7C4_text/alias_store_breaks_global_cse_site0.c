#include "types.h"
extern u32 fn_8011EBFC();
extern u32 fn_8011E978();
extern u32 fn_8011E9A4();

__declspec(section ".data") extern M2C_UNK lbl_802B2900;

u32 fn_8011E7C4(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4) {
    s16 spC;
    s16 spA;
    s16 sp8;
    f32 temp_f1;
    u32 temp_r3;
    u32 temp_ret;
    u32 var_r30;
    u32 var_r3;
    void *temp_r31;

    if (((s8) arg3 == 2) && !(M2C_FIELD(arg0, u8 *, 5) & 1)) {
        var_r30 = 0;
    } else {
        temp_ret = fn_8003D1D4((u32) &lbl_802B2900, arg0, -1U, 0x120U);
        temp_f1 = M2C_BITWISE(f32, temp_ret);
        *((s32 *) &temp_r3) = temp_ret;
        var_r30 = temp_r3;
        if (var_r30 != 0) {
            M2C_FIELD(var_r30, u8 *, 0x10C) = (u8) arg3;
            temp_r31 = (void *)(var_r30 + 0x40);
            if ((s8) M2C_FIELD(var_r30, u8 *, 0x10C) != 0) {
                fn_8002010C(temp_r3, 4U, temp_f1, M2C_ERROR(/* Read from unset register $f2 */));
                M2C_FIELD(temp_r31, s32 *, 0x68) = 0x1180;
            } else {
                fn_8002010C(temp_r3, 4U, temp_f1, M2C_ERROR(/* Read from unset register $f2 */));
                M2C_FIELD(temp_r31, s32 *, 0x68) = 0x12DF;
            }
            M2C_FIELD(var_r30, u32 (**)(u32), 0x20) = fn_8011E9A4;
            M2C_FIELD(var_r30, void (**)(void *), 0x28) = (void (*)(void *))(fn_8011E978);
            M2C_FIELD(var_r30, void (**)(void *), 0x2C) = (void (*)(void *))(fn_8011EBFC);
            if ((s32) M2C_FIELD(var_r30, u8 *, 0x10C) == 2) {
                M2C_FIELD(temp_r31, u8 *, 0x70) = (u8) (M2C_FIELD(temp_r31, u8 *, 0x70) | 0x80);
            }
            M2C_FIELD(temp_r31, f32 *, 0x40) = (f32) M2C_FIELD(arg1, f32 *, 0);
            M2C_FIELD(temp_r31, f32 *, 0x44) = (f32) M2C_FIELD(arg1, f32 *, 4);
            M2C_FIELD(temp_r31, f32 *, 0x48) = (f32) M2C_FIELD(arg1, f32 *, 8);
            M2C_FIELD(temp_r31, s32 *, 0x50) = (s32) M2C_FIELD(arg2, s32 *, 0);
            M2C_FIELD(temp_r31, s32 *, 0x54) = (s32) M2C_FIELD(arg2, s32 *, 4);
            M2C_FIELD(temp_r31, s32 *, 0x58) = (s32) M2C_FIELD(arg2, s32 *, 8);
            sp8 = (s16) M2C_FIELD(var_r30, s32 *, 0x90);
            spA = (s16) M2C_FIELD(var_r30, s32 *, 0x94);
            spC = (s16) M2C_FIELD(var_r30, s32 *, 0x98);
            fn_80014E84(var_r30 + 0x40, (u32) &sp8, (u32) M2C_FIELD(var_r30, u8 *, 0xAC), var_r30 + 0x80);
            fn_8001F4C0((void *) var_r30, 0xA);
            var_r3 = 0x19B;
            M2C_FIELD(var_r30, s16 *, 0xE4) = 1;
            M2C_FIELD(var_r30, u16 *, 6) = (u16) (M2C_FIELD(var_r30, u16 *, 6) & 0xFFFFFFFD);
            if ((s8) M2C_FIELD(var_r30, u8 *, 0x10C) != 0) {
                var_r3 = 0x17E;
            }
            M2C_FIELD(var_r30, u32 *, 0x34) = fn_80067D2C(var_r3, var_r30, 0U, (u32) temp_r31, 0x10FEU);
            M2C_FIELD(var_r30, u32 *, 0x110) = arg0;
            M2C_FIELD(var_r30, s32 *, 0x114) = (s32) M2C_FIELD(arg0, s32 *, 0);
            M2C_FIELD(var_r30, s8 *, 0x10E) = (s8) arg4;
        }
    }
    return var_r30;
}
