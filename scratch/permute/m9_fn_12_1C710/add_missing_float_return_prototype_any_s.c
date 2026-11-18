#include "types.h"
extern void fn_8001295C(s32, s32, s32);
extern s32 fn_80015AB8(s32);
extern s32 fn_80015AFC(s32);
extern u32 fn_8003D1D4(u32, u32, u32, u32);
extern u32 fn_80067D2C(u32, u32, u32, u32, u32);
extern f32 fn_8015EFD0(s32);
extern f32 fn_8015F068(s32);
extern u32 sp18;
extern u32 sp14;

extern void fn_12_1CB0C();
extern void fn_12_1CB10();
extern void fn_12_1CB6C();
__declspec(section ".data") extern u32 lbl_12_bss_38;
__declspec(section ".data") extern f32 lbl_12_bss_3C;
__declspec(section ".data") extern M2C_UNK lbl_12_data_9D0;
__declspec(section ".data") extern f64 lbl_12_rodata_B58;
__declspec(section ".data") extern const f32 lbl_12_rodata_B60;
__declspec(section ".data") extern f32 lbl_12_rodata_B64;
__declspec(section ".data") extern const f32 lbl_12_rodata_B68;
__declspec(section ".data") extern f32 lbl_12_rodata_B6C;
__declspec(section ".data") extern M2C_UNK lbl_12_rodata_B70;
__declspec(section ".data") extern const f32 lbl_12_rodata_B78;
extern M2C_UNK lbl_8029B2F0;
extern M2C_UNK lbl_802B2900;
extern s32 lbl_80385AFC;

void fn_12_1C710(void *arg0, void *arg1, s32 arg2, s32 arg3, f32 farg0, f32 farg1, f32 farg2) {
    f32 sp10;
    f32 var_f31_2;
    u32 temp_r3;
    s16 sp8;
    f32 temp_f1;
    f32 temp_f28;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f30;
    f32 temp_f30_2;
    f32 temp_f30_3;
    f32 temp_f31;
    f32 temp_f3;
    f32 temp_f4;
    f32 var_f29;
    s16 spC;
    f64 var_f31;
    s32 temp_r29;
    s32 temp_r30;
    s32 temp_r0;
    s16 spA;

    if ((u32) lbl_12_bss_38) {
        temp_f4 = M2C_FIELD(arg0, f32 *, 4) - M2C_FIELD(&lbl_8029B2F0, f32 *, 4);
        temp_f3 = M2C_FIELD(arg0, f32 *, 0) - M2C_FIELD(&lbl_8029B2F0, f32 *, 0);
        temp_f2 = M2C_FIELD(arg0, f32 *, 8) - M2C_FIELD(&lbl_8029B2F0, f32 *, 8);
        temp_f2_2 = (temp_f2 * temp_f2) + ((temp_f3 * temp_f3) + (temp_f4 * temp_f4));
        if (lbl_12_rodata_B60 == temp_f2_2) {
            var_f31 = lbl_12_rodata_B58;
        } else {
            var_f31 = (f64) temp_f2_2 * __frsqrte(temp_f2_2);
        }
        temp_f30 = fn_8015EFD0((s16) M2C_FIELD(&lbl_8029B2F0, s16 *, 0x14) >> 1);
        temp_f30_2 = farg1 * ((f32) var_f31 * (fn_8015F068((s16) M2C_FIELD(&lbl_8029B2F0, s16 *, 0x14) >> 1) / temp_f30));
        var_f31_2 = (temp_f30_2 * (f32) fn_80015AB8(2)) / lbl_12_rodata_B64;
        temp_f1 = (temp_f30_2 * (f32) fn_80015AB8(2)) / lbl_12_rodata_B64;
        if (var_f31_2 < (temp_f1 - lbl_12_rodata_B68)) {
            var_f31_2 = temp_f1;
        }
        if ((arg3 != 0) || (var_f31_2 > farg2)) {
            var_f29 = lbl_12_rodata_B6C + farg0;
            if (var_f31_2 > farg2) {
                var_f29 = -(((var_f31_2 - farg2) * (lbl_12_bss_3C / temp_f30_2)) - var_f29);
            }
            sp8 = M2C_FIELD(arg1, s16 *, 0);
            spA = M2C_FIELD(arg1, s16 *, 2);
            /* add `extern f32 fn_80015AB8(s32);` at file scope if retail shows a bare `bl` with no conversion */
            spC = fn_80015AB8(2);
            fn_8001295C((s32) &sp10, (s32) &sp8, 4);
            temp_f28 = (sp10 * var_f31_2) + M2C_FIELD(arg0, f32 *, 0);
            temp_f30_3 = (sp14 * var_f31_2) + M2C_FIELD(arg0, f32 *, 4);
            temp_f31 = (sp18 * var_f31_2) + M2C_FIELD(arg0, f32 *, 8);
            sp8 = fn_80015AB8(2);
            spA = fn_80015AB8(2);
            temp_r0 = arg2 * 4;
            temp_r29 = M2C_FIELD(((u8 *)&lbl_12_data_9D0 + temp_r0), s16 *, 2);
            spC = fn_80015AB8(2);
            temp_r30 = *((u8 *)&lbl_12_data_9D0 + temp_r0);
            temp_r3 = fn_8003D1D4((u32) &lbl_802B2900, lbl_12_bss_38, -1U, 0x400U);
            if (temp_r3 != 0) {
                M2C_FIELD(temp_r3, s16 *, 0xE) = 0x130;
                M2C_FIELD(temp_r3, M2C_UNK **, 0x1C) = &lbl_12_rodata_B70;
                M2C_FIELD(temp_r3, M2C_UNK **, 0x20) = (int *)(&fn_12_1CB6C);
                M2C_FIELD(temp_r3, M2C_UNK **, 0x2C) = (int *)(&fn_12_1CB10);
                M2C_FIELD(temp_r3, M2C_UNK **, 0x28) = (int *)(&fn_12_1CB0C);
                M2C_FIELD(temp_r3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3, u16 *, 6) | 1);
                M2C_FIELD(temp_r3, f32 *, 0xC0) = temp_f28;
                M2C_FIELD(temp_r3, f32 *, 0xC4) = temp_f30_3;
                M2C_FIELD(temp_r3, f32 *, 0xC8) = temp_f31;
                M2C_FIELD(temp_r3, s16 *, 0xD8) = sp8;
                M2C_FIELD(temp_r3, s16 *, 0xDA) = spA;
                M2C_FIELD(temp_r3, s16 *, 0xDC) = spC;
                M2C_FIELD(temp_r3, s16 *, 0x126) = temp_r30;
                M2C_FIELD(temp_r3, s16 *, 0x124) = 1;
                M2C_FIELD(temp_r3, f32 *, 0x114) = (f32) lbl_12_rodata_B60;
                M2C_FIELD(temp_r3, f32 *, 0x118) = farg0;
                M2C_FIELD(temp_r3, f32 *, 0x11C) = var_f29;
                M2C_FIELD(temp_r3, f32 *, 0x120) = (f32) lbl_12_rodata_B78;
                if (temp_r29 > 0) {
                    M2C_FIELD(temp_r3, s16 *, 0x128) = fn_80067D2C((u32) temp_r29, temp_r3, temp_r3 + 0xE4, 0U, 0x107DU);
                }
                M2C_FIELD(temp_r3, f32 *, 0xCC) = (f32) lbl_12_rodata_B60;
                M2C_FIELD(temp_r3, f32 *, 0xD0) = (f32) lbl_12_rodata_B60;
                M2C_FIELD(temp_r3, f32 *, 0xD4) = (f32) lbl_12_rodata_B60;
                M2C_FIELD(temp_r3, s16 *, 0xDE) = 0;
                M2C_FIELD(temp_r3, s16 *, 0xE0) = 0;
                M2C_FIELD(temp_r3, s16 *, 0xE2) = 0;
                if (temp_r29 > 0) {
                    M2C_FIELD(temp_r3, s16 *, 0xDE) = (s16) ((s32) (lbl_80385AFC * (fn_80015AFC(2) - 0x80)) >> 7);
                    M2C_FIELD(temp_r3, s16 *, 0xE0) = (s16) ((s32) (lbl_80385AFC * (fn_80015AFC(2) - 0x80)) >> 7);
                    M2C_FIELD(temp_r3, s16 *, 0xE2) = (s16) ((s32) (lbl_80385AFC * (fn_80015AFC(2) - 0x80)) >> 7);
                }
            }
        }
    }
}
