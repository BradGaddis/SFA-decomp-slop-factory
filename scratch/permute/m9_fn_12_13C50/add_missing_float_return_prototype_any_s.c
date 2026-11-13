#include "types.h"

u32 fn_8011497C(f64 *, s16, f32 *, f32 *, f32, f32); /* extern */
__declspec(section ".data") extern M2C_UNK lbl_12_rodata_83C;
__declspec(section ".data") extern f32 lbl_12_rodata_864;
__declspec(section ".data") extern const f32 lbl_12_rodata_870;
__declspec(section ".data") extern const f32 lbl_12_rodata_874;
__declspec(section ".data") extern f32 lbl_12_rodata_87C;
__declspec(section ".data") extern f64 lbl_12_rodata_898;
__declspec(section ".data") extern f32 lbl_12_rodata_8A4;
__declspec(section ".data") extern f32 lbl_12_rodata_8B4;
__declspec(section ".data") extern const f32 lbl_12_rodata_8B8;
__declspec(section ".data") extern const f32 lbl_12_rodata_8BC;
__declspec(section ".data") extern const f32 lbl_12_rodata_8C0;
__declspec(section ".data") extern f32 lbl_12_rodata_8C4;
__declspec(section ".data") extern f32 lbl_12_rodata_8C8;
__declspec(section ".data") extern f64 lbl_12_rodata_8D0;
__declspec(section ".data") extern f32 lbl_12_rodata_8D8;
__declspec(section ".data") extern f32 lbl_12_rodata_8DC;
extern M2C_UNK lbl_802B2900;
extern f32 lbl_80385B08;

    extern M2C_UNK arg_sp28;
    extern M2C_UNK arg_sp24;
void fn_12_13C50(u32 arg0, void *arg_sp0, f32 arg_sp10, f32 arg_sp14, f32 arg_sp18, s32 arg_sp20, f32 arg_sp30, f32 arg_sp34, f32 arg_sp38, M2C_UNK arg_sp40) {
    f32 temp_f1;
    f32 temp_f31;
    f32 temp_f31_2;
    s16 temp_r4;
    u16 temp_r3_4;
    u16 temp_r3_5;
    u32 temp_r3_2;
    u32 temp_r3_6;
    u32 temp_ret;
    u8 temp_r0;
    void *temp_r3;
    void *temp_r3_3;

    u8 *sp;
    u32 saved_reg_r30;
    u32 saved_reg_r31;
    u32 saved_reg_f31;
    u32 saved_reg_lr;
    *(sp + (-0x80 - ((s32) sp & 0xF))) = (unsigned char) (sp);
    M2C_FIELD(sp, s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(sp, f64 *, -0x10) = (f64) saved_reg_f31;
    M2C_FIELD(sp, s32 *, -0x14) = (s32) saved_reg_r31;
    M2C_FIELD(sp, s32 *, -0x18) = (s32) saved_reg_r30;
    fn_8001DA20(0U, (u32) &arg_sp40);
    fn_80122B14(arg0);
    if ((s32) M2C_FIELD(arg0, u8 *, 0xFE) == 1) {
        if ((s8) M2C_FIELD(arg0, u8 *, 0x1F9) != 0) {
            M2C_FIELD(arg0, s16 *, 0x1E0) = (s16) (M2C_FIELD(arg0, s16 *, 0x1E0) * -1);
        }
        temp_r0 = M2C_FIELD(arg0, u8 *, 0x1F8);
        if ((s32) temp_r0 != 1) {
            if ((s32) temp_r0 < 1) {
                if ((s32) temp_r0 < 0) {

                } else {
                    fn_8015E8A8(&arg_sp40, &arg_sp40, arg0 + 0x80);
                    temp_f31 = M2C_BITWISE(f32, fn_8015ECE4(((s32)0), ((s32)0), ((s32)0), ((s32)0)));
                    fn_8015E904(&arg_sp30, &arg_sp40);
                    if (temp_f31 > lbl_12_rodata_8B4) {
                        fn_800315D8(arg0 + 0x110, (u32) &arg_sp30, 0x1AEU, ((s32)0), lbl_12_rodata_8B8, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                        temp_r3 = (void *) (arg0 + 0x110);
                        fn_8015E904(temp_r3, temp_r3);
                    } else {
                        M2C_FIELD(arg0, u8 *, 0x1F8) = 1U;
                        M2C_FIELD(arg0, f32 *, 0x11C) = (f32) lbl_12_rodata_870;
                        arg_sp20 = M2C_FIELD(&lbl_12_rodata_83C, s32 *, 0);
                        arg_sp24 = M2C_FIELD(&lbl_12_rodata_83C, s32 *, 4);
                        arg_sp28 = M2C_FIELD(&lbl_12_rodata_83C, s32 *, 8);
                        fn_80123C54(arg0, arg0 + 0x40, (u32) &arg_sp20, 0U, 1U, lbl_12_rodata_8BC);
                        M2C_FIELD(arg0, u32 *, 0x1F4) = fn_800911D4(0x1DU, arg0 + 0x80, 0U, 0U, ((s32)0), ((s32)0), ((s32)0), lbl_12_rodata_87C, lbl_12_rodata_870);
                    }
                }
            } else if ((s32) temp_r0 < 3) {
                M2C_FIELD(arg0, u16 *, 0x100) = (u16) (M2C_FIELD(arg0, u16 *, 0x100) | 0x800);
                M2C_FIELD(arg0, s16 *, 0x1E0) = (s16) ((lbl_12_rodata_8C8 * lbl_80385B08) + (f32) M2C_FIELD(arg0, s16 *, 0x1E0));
            }
        } else {
            fn_8015E8A8(&arg_sp40, &arg_sp40, arg0 + 0x80);
            temp_f31_2 = M2C_BITWISE(f32, fn_8015ECE4(((s32)0), ((s32)0), ((s32)0), ((s32)0)));
            fn_8015E904(&arg_sp30, &arg_sp40);
            if (((M2C_FIELD(arg0, f32 *, 0x118) * arg_sp38) + ((M2C_FIELD(arg0, f32 *, 0x110) * arg_sp30) + (M2C_FIELD(arg0, f32 *, 0x114) * arg_sp34))) < lbl_12_rodata_8C0) {
                M2C_FIELD(arg0, f32 *, 0x180) = (f32) -((lbl_12_rodata_864 * lbl_80385B08) - M2C_FIELD(arg0, f32 *, 0x180));
                ((s32)0);
                if (M2C_FIELD(arg0, f32 *, 0x180) == lbl_12_rodata_870) {
                    M2C_FIELD(arg0, f32 *, 0x180) = (f32) (lbl_12_rodata_8C4 * lbl_80385B08);
                }
            }
            if (temp_f31_2 > lbl_12_rodata_8A4) {
                M2C_FIELD(arg0, u16 *, 0x100) = (u16) (M2C_FIELD(arg0, u16 *, 0x100) | 0x800);
                temp_r4 = M2C_FIELD(arg0, s16 *, 0x1E0);
                M2C_FIELD(arg0, s16 *, 0x1E0) = (s16) ((lbl_12_rodata_8C8 * lbl_80385B08) + (f32) temp_r4);
                /* add `extern f32 fn_8011497C(s32);` at file scope if retail shows a bare `bl` with no conversion */
                temp_ret = fn_8011497C(&lbl_12_rodata_898, temp_r4, &lbl_80385B08, &lbl_12_rodata_8C8, lbl_80385B08, lbl_12_rodata_8C8);
                temp_r3_2 = temp_ret;
                if (temp_r3_2 != 0) {
                    if (fabs(M2C_BITWISE(f32, fn_8015ECE4(M2C_BITWISE(f32, temp_ret), ((s32)0), ((s32)0), ((s32)0)))) > (f32) lbl_12_rodata_8D0) {
                        fn_80030E34((u32) &arg_sp30, arg0 + 0x80, temp_r3_2, (u32) &arg_sp40, M2C_FIELD(arg0, f32 *, 0x180) / lbl_12_rodata_874, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                    } else {
                        arg_sp30 = M2C_FIELD(arg0, f32 *, 0x110);
                        arg_sp34 = M2C_FIELD(arg0, f32 *, 0x114);
                        arg_sp38 = M2C_FIELD(arg0, f32 *, 0x118);
                    }
                } else {
                    arg_sp30 = M2C_FIELD(arg0, f32 *, 0x110);
                    arg_sp34 = M2C_FIELD(arg0, f32 *, 0x114);
                    arg_sp38 = M2C_FIELD(arg0, f32 *, 0x118);
                }
                fn_800315D8(arg0 + 0x110, (u32) &arg_sp30, 0x2F8U, ((s32)0), lbl_12_rodata_8D8, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                temp_r3_3 = (void *) (arg0 + 0x110);
                fn_8015E904(temp_r3_3, temp_r3_3);
            } else {
                M2C_FIELD(arg0, u8 *, 0x1F8) = 2U;
            }
        }
        temp_r3_4 = M2C_FIELD(arg0, u16 *, 0x100);
        if (!(temp_r3_4 & 0x100) && (temp_r3_4 & 0x800)) {
            M2C_FIELD(arg0, u16 *, 0x100) = (u16) (temp_r3_4 | 0x4000);
            M2C_FIELD(arg0, u8 *, 0x1F8) = 2U;
        }
    }
    if ((s8) M2C_FIELD(arg0, u8 *, 0x1F9) != 0) {
        M2C_FIELD(arg0, s16 *, 0x1E0) = (s16) (M2C_FIELD(arg0, s16 *, 0x1E0) * -1);
    }
    if (!(M2C_FIELD(arg0, u16 *, 0x100) & 0x4000)) {
        if ((u8) M2C_FIELD(arg0, u8 *, 0x1F8) >= 1U) {
            M2C_FIELD(arg0, f32 *, 0x180) = (f32) ((lbl_12_rodata_8DC * lbl_80385B08) + M2C_FIELD(arg0, f32 *, 0x180));
            temp_f1 = M2C_FIELD(arg0, f32 *, 0x1F0);
            if (M2C_FIELD(arg0, f32 *, 0x180) > temp_f1) {
                M2C_FIELD(arg0, f32 *, 0x180) = temp_f1;
            }
        }
        fn_8015E8DC(&arg_sp10, arg0 + 0x110, ((s32)0));
        M2C_FIELD(arg0, f32 *, 0x80) = (f32) (M2C_FIELD(arg0, f32 *, 0x80) + arg_sp10);
        M2C_FIELD(arg0, f32 *, 0x84) = (f32) (M2C_FIELD(arg0, f32 *, 0x84) + arg_sp14);
        M2C_FIELD(arg0, f32 *, 0x88) = (f32) (M2C_FIELD(arg0, f32 *, 0x88) + arg_sp18);
        fn_80123F20(arg0 + 0x90, arg0 + 0x110);
        if (fn_80124060((s32) arg0, arg0 + 0x80, 0x3F, ((s32)0)) != 0) {
            M2C_FIELD(arg0, u16 *, 0x100) = (u16) (M2C_FIELD(arg0, u16 *, 0x100) | 0x6000);
            M2C_FIELD(arg0, u8 *, 0x1F8) = 2U;
        }
    }
    temp_r3_5 = M2C_FIELD(arg0, u16 *, 0x100);
    if (temp_r3_5 & 0x4000) {
        if (temp_r3_5 & 0x2000) {
            temp_r3_6 = M2C_FIELD(arg0, u32 *, 0x1F4);
            if ((s32) temp_r3_6 >= 0) {
                fn_80091020(temp_r3_6, lbl_12_rodata_870);
                M2C_FIELD(arg0, u32 *, 0x1F4) = -1U;
            }
            fn_80123D9C(arg0 + 0x80, M2C_FIELD(arg0, u32 *, 0xA8), 0x46U, 0x18U);
            fn_80121C0C(arg0 + 0x70, arg0 + 0x110, 0xAU);
            M2C_FIELD(arg0, u16 *, 0x100) = (u16) (M2C_FIELD(arg0, u16 *, 0x100) & 0xFFFFDFFF);
            if (((s8) M2C_FIELD(arg0, u8 *, 0x1F9) != 0) && ((s16) M2C_FIELD(arg0, s16 *, 0xDE) <= 0)) {
                fn_80121A08(arg0 + 0x80, 0x18);
            }
        }
        fn_8003CFD0((u32) &lbl_802B2900, arg0);
    }
}
