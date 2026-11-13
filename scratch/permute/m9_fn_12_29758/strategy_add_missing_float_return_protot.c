#include "types.h"

extern void fn_12_20CF4();
extern void fn_12_20D20();
__declspec(section ".data") extern M2C_UNK lbl_12_data_F0C;
__declspec(section ".data") extern f32 lbl_12_rodata_D4C;
__declspec(section ".data") extern f32 lbl_12_rodata_D54;
__declspec(section ".data") extern f32 lbl_12_rodata_D58;
__declspec(section ".data") extern f32 lbl_12_rodata_D9C;
__declspec(section ".data") extern const f32 lbl_12_rodata_DA4;
__declspec(section ".data") extern f32 lbl_12_rodata_DF8;
__declspec(section ".data") extern f32 lbl_12_rodata_E04;
__declspec(section ".data") extern f32 lbl_12_rodata_E4C;
__declspec(section ".data") extern M2C_UNK lbl_12_rodata_EF8;
__declspec(section ".data") extern f32 lbl_12_rodata_EFC;
extern M2C_UNK lbl_802B2900;

u32 fn_12_29758(s32 arg0, void *arg1, void *arg2, void *arg3, void *arg4) {
    M2C_UNK sp20;
    u32 sp14;
    u8 phi_r4;
    u32 sp1C;
    u32 *sp10;
    u32 spC;
    u32 *sp8;
    f32 temp_f2;
    s32 temp_r30;
    u32 *temp_r3_2;
    u32 *temp_r5;
    u32 temp_r3;
    void *temp_r30_2;
    u32 *sp18;
    u8 phi_r4_2;
    u32 *phi_r5;

    u32 saved_reg_r30;
    /* add `extern f32 fn_8003D1D4(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_r3 = fn_8003D1D4((s32) &lbl_802B2900, arg0, -1, 0x400);
    if (temp_r3 != 0) {
        M2C_FIELD(temp_r3, s16 *, 0xE) = 0x140;
        M2C_FIELD(temp_r3, M2C_UNK **, 0x1C) = &lbl_12_rodata_EF8;
        M2C_FIELD(temp_r3, M2C_UNK **, 0x20) = (int *) (&fn_12_20D20);
        M2C_FIELD(temp_r3, M2C_UNK **, 0x28) = (int *) (&fn_12_20CF4);
        M2C_FIELD(temp_r3, s32 *, 0x128) = 0x25800;
        M2C_FIELD(temp_r3, f32 *, 0xC0) = (f32) M2C_FIELD(arg1, f32 *, 0);
        M2C_FIELD(temp_r3, f32 *, 0xC4) = (f32) M2C_FIELD(arg1, f32 *, 4);
        M2C_FIELD(temp_r3, f32 *, 0xC8) = (f32) lbl_12_rodata_D58;
        M2C_FIELD(temp_r3, f32 *, 0xD8) = (f32) lbl_12_rodata_D58;
        M2C_FIELD(temp_r3, f32 *, 0xDC) = (f32) lbl_12_rodata_D58;
        M2C_FIELD(temp_r3, f32 *, 0xE0) = (f32) M2C_FIELD(arg1, f32 *, 8);
        M2C_FIELD(temp_r3, f32 *, 0xCC) = (f32) M2C_FIELD(arg3, f32 *, 0);
        M2C_FIELD(temp_r3, f32 *, 0xD0) = (f32) M2C_FIELD(arg3, f32 *, 4);
        M2C_FIELD(temp_r3, f32 *, 0xD4) = (f32) M2C_FIELD(arg3, f32 *, 8);
        M2C_FIELD(temp_r3, s16 *, 0xE4) = (s16) M2C_FIELD(arg2, s16 *, 0);
        M2C_FIELD(temp_r3, s16 *, 0xE6) = (s16) M2C_FIELD(arg2, s16 *, 2);
        M2C_FIELD(temp_r3, s16 *, 0xE8) = (s16) M2C_FIELD(arg2, s16 *, 4);
        M2C_FIELD(temp_r3, s16 *, 0xEA) = (s16) M2C_FIELD(arg4, s16 *, 0);
        M2C_FIELD(temp_r3, s16 *, 0xEC) = (s16) M2C_FIELD(arg4, s16 *, 2);
        M2C_FIELD(temp_r3, s16 *, 0xEE) = (s16) M2C_FIELD(arg4, s16 *, 4);
        M2C_FIELD(temp_r3, s16 *, 0xF0) = 0;
        M2C_FIELD(temp_r3, s16 *, 0xF2) = 0;
        M2C_FIELD(temp_r3, s16 *, 0xF4) = 0;
        fn_8015EFD0(saved_reg_r30);
        fn_8015F068(saved_reg_r30);
        temp_r30 = ((fn_80015AFC(3) - 0x80) << 7) + 0x8000;
        fn_8015EFD0(temp_r30);
        fn_8015F068(temp_r30);
        M2C_FIELD(temp_r3, f32 *, 0x12C) = (f32) lbl_12_rodata_D58;
        fn_800D335C((u32) &sp20, temp_r3 + 0x130, temp_r3, 0x2A0U, 0U, 0U, 0U, 1U, lbl_12_rodata_D54);
        temp_r3_2 = M2C_FIELD(temp_r3, u32 **, 0x130);
        phi_r4 = 0U;
        if ((temp_r3_2 != NULL) && ((u32) *temp_r3_2 == (u32) M2C_FIELD(temp_r3, u32 *, 0x134))) {
            phi_r4 = 1U;
        }
        if (phi_r4 != 0) {
            sp18 = M2C_FIELD(temp_r3, u32 **, 0x130);
            sp1C = M2C_FIELD(temp_r3, u32 *, 0x134);
            fn_800D2EF8(&sp18, temp_r3 + 0x40);
            temp_f2 = lbl_12_rodata_EFC * (f32) fn_801F9500();
            sp10 = M2C_FIELD(temp_r3, u32 **, 0x130);
            sp14 = M2C_FIELD(temp_r3, u32 *, 0x134);
            fn_800D255C(lbl_12_rodata_D58, lbl_12_rodata_EFC + (temp_f2 / lbl_12_rodata_DF8), lbl_12_rodata_D58, lbl_12_rodata_EFC);
            sp8 = M2C_FIELD(temp_r3, u32 **, 0x130);
            spC = M2C_FIELD(temp_r3, u32 *, 0x134);
            fn_800D32DC(&sp8, 1, ((s32)0), ((s32)0));
            temp_r5 = M2C_FIELD(temp_r3, u32 **, 0x130);
            phi_r4_2 = 0U;
            phi_r5 = temp_r5;
            if ((temp_r5 != NULL) && ((u32) *temp_r5 == (u32) M2C_FIELD(temp_r3, u32 *, 0x134))) {
                phi_r4_2 = 1U;
            }
            if (phi_r4_2 != 0) {

            } else {
                phi_r5 = NULL;
            }
            temp_r30_2 = M2C_FIELD(phi_r5, void **, 0x1D8);
            fn_800EFBD0(temp_r30_2, 0, (s32) phi_r5, ((s32)0));
            fn_800EF1A0((u32) temp_r30_2, 2U, (u32) &lbl_12_data_F0C, 0xAU, 1U, lbl_12_rodata_D9C, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            fn_800EF830((u32) temp_r30_2, lbl_12_rodata_E4C, lbl_12_rodata_D4C + ((lbl_12_rodata_E04 * (f32) fn_801F9500()) / lbl_12_rodata_DF8));
        }
        M2C_FIELD(temp_r3, s16 *, 0x13C) = fn_800911D4(0x28U, temp_r3 + 0xC0, 0U, temp_r3, ((s32)0), ((s32)0), ((s32)0), lbl_12_rodata_D54, lbl_12_rodata_DA4);
    }
    return temp_r3;
}
