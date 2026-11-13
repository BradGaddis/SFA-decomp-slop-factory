#include "types.h"
extern u32 fn_80020F44();

__declspec(section ".data") extern M2C_UNK lbl_802B2900;

u32 fn_80020DB4(u32 arg0, u32 arg1, f32 farg0) {
    u32 *var_r4_2;
    u32 *var_r5;
    u32 temp_r3;
    u32 temp_ret;
    u32 var_r4;
    u8 temp_r4;

    var_r5 = M2C_FIELD(arg0, u32 **, 0);
    if ((var_r5 != NULL) && ((u32) *var_r5 == (u32) M2C_FIELD(arg0, u32 *, 4))) {

    } else {
        var_r5 = NULL;
    }
    if (var_r5 != NULL) {
        M2C_FIELD(var_r5, f32 *, 0xE4) = farg0;
        return 0U;
    }
    /* add `extern f32 fn_8003D1D4(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_ret = fn_8003D1D4((u32) &lbl_802B2900, arg1, -1U, 0x400U);
    *((s32 *) &temp_r3) = temp_ret;
    if (temp_r3 != 0) {
        if ((u8) M2C_FIELD(arg1, u8 *, 4) == 6) {

        }
        fn_8002010C(temp_r3, 2U, M2C_BITWISE(f32, temp_ret), M2C_ERROR(/* Read from unset register $f2 */));
        M2C_FIELD(temp_r3, u16 *, 0xC8) = 0x80U;
        temp_r4 = M2C_FIELD(arg1, u8 *, 0xE6);
        if (temp_r4 < 4U) {
            M2C_FIELD(temp_r3, u16 *, 0xC8) = (u16) (M2C_FIELD(temp_r3, u16 *, 0xC8) | (1 << temp_r4));
        }
        M2C_FIELD(temp_r3, s8 *, 0xCC) = 0x1D;
        M2C_FIELD(temp_r3, s32 *, 0xC4) = 0;
        M2C_FIELD(temp_r3, u32 (**)(u32), 0x20) = fn_80020F44;
        M2C_FIELD(temp_r3, s32 *, 0x2C) = 0;
        M2C_FIELD(temp_r3, u32 *, 0xE8) = arg1;
        if (arg1 != 0) {
            M2C_FIELD(temp_r3, s32 *, 0xEC) = (s32) M2C_FIELD(arg1, s32 *, 0);
        }
        var_r4 = temp_r3;
        M2C_FIELD(temp_r3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3, u16 *, 6) | 2);
        M2C_FIELD(temp_r3, u8 *, 0xB0) = (u8) (M2C_FIELD(temp_r3, u8 *, 0xB0) | 0x80);
    } else {
        var_r4 = 0;
    }
    M2C_FIELD(var_r4, f32 *, 0xE4) = farg0;
    M2C_FIELD(arg0, u32 **, 0) = (u32 *) var_r4;
    if (var_r4 != 0) {
        M2C_FIELD(arg0, u32 *, 4) = (u32) M2C_FIELD(var_r4, u32 *, 0);
    }
    var_r4_2 = M2C_FIELD(arg0, u32 **, 0);
    if ((var_r4_2 != NULL) && ((u32) *var_r4_2 == (u32) M2C_FIELD(arg0, u32 *, 4))) {

    } else {
        var_r4_2 = NULL;
    }
    if (var_r4_2 != NULL) {
        return -1U;
    }
    return 0U;
}
