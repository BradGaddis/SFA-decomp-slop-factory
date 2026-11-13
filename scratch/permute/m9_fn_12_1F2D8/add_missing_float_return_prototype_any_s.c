#include "types.h"

M2C_UNK fn_8001475C(s32, s32);                      /* extern */
extern void fn_12_1E090();
extern void fn_12_1E094();
extern void fn_12_1EA4C();
extern void fn_12_1EA50();
__declspec(section ".data") extern f32 lbl_12_rodata_C18;
__declspec(section ".data") extern f32 lbl_12_rodata_C5C;
__declspec(section ".data") extern f32 lbl_12_rodata_C60;
__declspec(section ".data") extern M2C_UNK lbl_12_rodata_C7C;
extern M2C_UNK lbl_802B2900;

u32 fn_12_1F2D8(u32 arg0, s16 arg1, s16 arg2, void const *arg3, void *arg4, f32 farg0) {
    u32 var_r29;
    M2C_UNK sp8;
    f32 temp_f31;
    s32 var_r30;
    u32 temp_r3;
    M2C_UNK sp38;

    /* add `extern f32 fn_8003D1D4(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_r3 = fn_8003D1D4((u32) &lbl_802B2900, arg0, -1U, 0x400U);
    if (temp_r3 != 0) {
        M2C_FIELD(temp_r3, s16 *, 0xE) = 0x3F0;
        M2C_FIELD(temp_r3, M2C_UNK **, 0x1C) = &lbl_12_rodata_C7C;
        M2C_FIELD(temp_r3, M2C_UNK **, 0x20) = (int *)(&fn_12_1EA50);
        M2C_FIELD(temp_r3, M2C_UNK **, 0x24) = (int *)(&fn_12_1EA4C);
        M2C_FIELD(temp_r3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3, u16 *, 6) | 1);
        M2C_FIELD(temp_r3, M2C_UNK **, 0x2C) = (int *)(&fn_12_1E094);
        M2C_FIELD(temp_r3, M2C_UNK **, 0x28) = (int *)(&fn_12_1E090);
        M2C_FIELD(temp_r3, f32 *, 0xFC) = (f32) M2C_FIELD(arg3, f32 *, 0);
        M2C_FIELD(temp_r3, f32 *, 0x100) = (f32) M2C_FIELD(arg3, f32 *, 4);
        M2C_FIELD(temp_r3, f32 *, 0x104) = (f32) M2C_FIELD(arg3, f32 *, 8);
        M2C_FIELD(temp_r3, s16 *, 0x10E) = (s16) M2C_FIELD(arg4, s16 *, 0);
        M2C_FIELD(temp_r3, s16 *, 0x110) = (s16) M2C_FIELD(arg4, s16 *, 2);
        M2C_FIELD(temp_r3, s16 *, 0x112) = (s16) M2C_FIELD(arg4, s16 *, 4);
        M2C_FIELD(temp_r3, s16 *, 0x118) = arg1;
        M2C_FIELD(temp_r3, s16 *, 0x11A) = arg2;
        M2C_FIELD(temp_r3, f32 *, 0xF0) = (f32) (lbl_12_rodata_C5C * (f32) arg1);
        M2C_FIELD(temp_r3, f32 *, 0xF4) = (f32) lbl_12_rodata_C60;
        M2C_FIELD(temp_r3, f32 *, 0xF8) = (f32) (lbl_12_rodata_C5C * (f32) arg2);
        M2C_FIELD(temp_r3, s16 *, 0x108) = 0;
        M2C_FIELD(temp_r3, s16 *, 0x10A) = 0;
        M2C_FIELD(temp_r3, s16 *, 0x10C) = 0;
        fn_800139B8((s32) &sp38, (s32) arg4, 4, (s32) arg3);
        fn_800139B8((s32) &sp8, temp_r3 + 0x108, 4, temp_r3 + 0xF0);
        fn_800134B4(M2C_ERROR(/* Read from unset register $f1 */));
        var_r29 = temp_r3;
        temp_f31 = lbl_12_rodata_C18;
        var_r30 = 0;
        M2C_FIELD(temp_r3, f32 *, 0x114) = temp_f31;
        M2C_FIELD(temp_r3, s16 *, 0x11C) = arg1;
        M2C_FIELD(temp_r3, s16 *, 0x11E) = arg2;
        do {
            fn_8001475C(var_r29 + 0x130, temp_r3 + 0xC0);
            M2C_FIELD(var_r29, f32 *, 0x160) = temp_f31;
            M2C_FIELD(var_r29, f32 *, 0x164) = temp_f31;
            M2C_FIELD(var_r29, f32 *, 0x168) = temp_f31;
            M2C_FIELD(var_r29, f32 *, 0x16C) = temp_f31;
            M2C_FIELD(var_r29, f32 *, 0x170) = temp_f31;
            M2C_FIELD(var_r29, f32 *, 0x174) = temp_f31;
            var_r30 += 1;
            M2C_FIELD(var_r29, s16 *, 0x178) = fn_80067D2C(0x26AU, temp_r3, var_r29 + 0x130, 0U, 0x1001U);
            var_r29 += 0x4C;
        } while (var_r30 < 9);
        M2C_FIELD(temp_r3, s16 *, 0x124) = 0;
        M2C_FIELD(temp_r3, f32 *, 0x12C) = farg0;
        M2C_FIELD(temp_r3, s16 *, 0x120) = 0;
        M2C_FIELD(temp_r3, s16 *, 0x122) = 0;
        M2C_FIELD(temp_r3, s16 *, 0x126) = -1;
        M2C_FIELD(temp_r3, s32 *, 0x128) = 0;
    }
    return temp_r3;
}
