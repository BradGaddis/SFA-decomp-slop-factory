#include "types.h"

void *fn_8011497C();                                /* extern */
__declspec(section ".data") extern M2C_UNK lbl_12_rodata_330;
__declspec(section ".data") extern M2C_UNK lbl_12_rodata_33C;
__declspec(section ".data") extern const f32 lbl_12_rodata_3B8;
__declspec(section ".data") extern const f32 lbl_12_rodata_3C4;
__declspec(section ".data") extern f32 lbl_12_rodata_3D0;
__declspec(section ".data") extern f32 lbl_12_rodata_46C;
__declspec(section ".data") extern f32 lbl_12_rodata_484;
__declspec(section ".data") extern f32 lbl_12_rodata_4CC;
extern M2C_UNK lbl_802B2900;
extern const f32 lbl_80385B08;

    extern M2C_UNK arg_sp4C;
    extern M2C_UNK arg_sp48;
    extern M2C_UNK arg_sp44;
    extern M2C_UNK arg_sp38;
    extern M2C_UNK arg_sp34;
    extern M2C_UNK arg_sp54;
    extern M2C_UNK arg_sp50;
void fn_12_A350(u32 arg0, void *arg_sp0, M2C_UNK arg_sp10, M2C_UNK arg_sp20, s32 arg_sp30, s32 arg_sp40) {
    f32 temp_f1;
    s32 temp_r0;
    s32 temp_r29;
    s32 var_r0;
    u16 temp_r3_2;
    u16 temp_r3_4;
    void *temp_r3;
    void *temp_r3_3;

    u8 *sp;
    u32 saved_reg_r29;
    u32 saved_reg_r30;
    u32 saved_reg_r31;
    u32 saved_reg_lr;
    *(sp + (-0x70 - ((s32) sp & ~0xFFFFFFF0))) = (unsigned char) (sp);
    M2C_FIELD(sp, s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(sp, s32 *, -4) = (s32) saved_reg_r31;
    M2C_FIELD(sp, s32 *, -8) = (s32) saved_reg_r30;
    M2C_FIELD(sp, s32 *, -0xC) = (s32) saved_reg_r29;
    fn_8008E61C(0x573, arg0 + 0x40);
    if ((fn_80122B14(arg0) != 0) && ((s32) M2C_FIELD(arg0, u8 *, 0xFE) == 1)) {
        fn_80124060((s32) arg0, arg0 + 0x80, 0x3F, ((s32)0));
        temp_r0 = M2C_FIELD(arg0, s16 *, 0x1F8);
        if (temp_r0 != 3) {
            if (3 > temp_r0) {
                if (temp_r0 != 1) {
                    if (temp_r0 < 1) {
                        if (temp_r0 < 0) {

                        } else {
                            arg_sp30 = M2C_FIELD(&lbl_12_rodata_330, s32 *, 0);
                            arg_sp34 = M2C_FIELD(&lbl_12_rodata_330, s32 *, 4);
                            arg_sp38 = M2C_FIELD(&lbl_12_rodata_330, s32 *, 8);
                            fn_8012270C((void *) arg0, &arg_sp30);
                        }
                    } else {
                        M2C_FIELD(arg0, u32 *, 0x1F4) = fn_80031934(M2C_FIELD(arg0, u32 *, 0x1F4), -0x3000U, 0x2F8U, 0U);
                        var_r0 = (s16) M2C_FIELD(arg0, u32 *, 0x1F4) + 0x3000;
                        if (0 > var_r0) {
                            var_r0 = -var_r0;
                        }
                        if (var_r0 < 0x100) {
                            M2C_FIELD(arg0, u32 *, 0x1F4) = -0x3000U;
                            M2C_FIELD(arg0, f32 *, 0x11C) = (f32) lbl_12_rodata_3B8;
                            M2C_FIELD(arg0, s16 *, 0x1F8) = (s16) (M2C_FIELD(arg0, s16 *, 0x1F8) + 1);
                        }
                    }
                } else {
                    fn_8001DA20(0U, (u32) &arg_sp20);
                    fn_8015E8A8(&arg_sp20, &arg_sp20, arg0 + 0x80);
                    if ((M2C_BITWISE(f32, fn_8015ECE4(((s32)0), ((s32)0), ((s32)0), ((s32)0))) < lbl_12_rodata_4CC) && (M2C_FIELD(arg0, u16 *, 0x100) & 0x100)) {
                        fn_8015E904(&arg_sp20, &arg_sp20);
                        if (fn_8015ECBC(arg0 + 0x110, &arg_sp20) > M2C_FIELD(arg0, f32 *, 0x1CC)) {
                            M2C_FIELD(arg0, s16 *, 0x1F8) = (s16) (M2C_FIELD(arg0, s16 *, 0x1F8) + 1);
                        }
                    }
                }
            } else if (temp_r0 != 5) {
                if (temp_r0 < 5) {
                    if ((u8) M2C_FIELD(arg0, u8 *, 0x174) != 2) {
                        /* add `extern f32 fn_8011497C(s32);` at file scope if retail shows a bare `bl` with no conversion */
                        temp_r3 = fn_8011497C();
                        if (temp_r3 != NULL) {
                            M2C_FIELD(arg0, f32 *, 0x80) = (f32) (M2C_FIELD(arg0, f32 *, 0x80) + (M2C_FIELD(temp_r3, f32 *, 0) * lbl_80385B08));
                            M2C_FIELD(arg0, f32 *, 0x84) = (f32) (M2C_FIELD(arg0, f32 *, 0x84) + (M2C_FIELD(temp_r3, f32 *, 4) * lbl_80385B08));
                            M2C_FIELD(arg0, f32 *, 0x88) = (f32) (M2C_FIELD(arg0, f32 *, 0x88) + (M2C_FIELD(temp_r3, f32 *, 8) * lbl_80385B08));
                        }
                    }
                    temp_r3_2 = M2C_FIELD(arg0, u16 *, 0x100);
                    if (!(temp_r3_2 & ~0xFFFFFEFF) && !(temp_r3_2 & 1)) {
                        M2C_FIELD(arg0, u8 *, 0x1FA) = (u8) (M2C_FIELD(arg0, u8 *, 0x1FA) + 1);
                    } else {
                        arg_sp40 = M2C_FIELD(&lbl_12_rodata_33C, s32 *, 0);
                        arg_sp44 = M2C_FIELD(&lbl_12_rodata_33C, s32 *, 4);
                        arg_sp48 = M2C_FIELD(&lbl_12_rodata_33C, s32 *, 8);
                        arg_sp4C = M2C_FIELD(&lbl_12_rodata_33C, s32 *, 0xC);
                        arg_sp50 = M2C_FIELD(&lbl_12_rodata_33C, s32 *, 0x10);
                        arg_sp54 = M2C_FIELD(&lbl_12_rodata_33C, s32 *, 0x14);
                        M2C_FIELD(arg0, f32 *, 0x11C) = (f32) (M2C_FIELD(arg0, f32 *, 0x11C) - lbl_80385B08);
                        ((s32)0);
                        if (M2C_FIELD(arg0, f32 *, 0x11C) == lbl_12_rodata_3B8) {
                            temp_r3_3 = (void *) (fn_80114BE8());
                            if (temp_r3_3 != NULL) {
                                fn_80124194(&arg_sp10, &arg_sp40 + ((M2C_FIELD(arg0, u8 *, 0x1FA) & 1) * 0xC), arg0 + 0x70, arg0 + 0x90);
                                temp_r29 = M2C_FIELD(arg0, s16 *, 0x1C4);
                                fn_800CF3D0(arg0, (u32) temp_r29, 0U, (u32) &arg_sp10, 1U, lbl_12_rodata_3C4);
                                fn_80125C0C((u32) temp_r3_3, (u32) &arg_sp10, arg0 + 0x110, (u32) temp_r29);
                                fn_8009145C(3U, (u32) &arg_sp10, 0U, 0U, ((s32)0), ((s32)0), ((s32)0), lbl_12_rodata_3C4, lbl_12_rodata_3B8);
                                M2C_FIELD(arg0, f32 *, 0x11C) = (f32) lbl_12_rodata_3D0;
                                M2C_FIELD(arg0, u8 *, 0x1FA) = (u8) (M2C_FIELD(arg0, u8 *, 0x1FA) + 1);
                                if ((s8) M2C_FIELD(arg0, u8 *, 0x1FA) >= 4) {
                                    M2C_FIELD(arg0, u8 *, 0x1FA) = 0U;
                                    M2C_FIELD(arg0, f32 *, 0x11C) = (f32) lbl_12_rodata_3C4;
                                    M2C_FIELD(arg0, s16 *, 0x1F8) = (s16) (M2C_FIELD(arg0, s16 *, 0x1F8) + 1);
                                }
                            }
                        }
                    }
                }
            } else {
                M2C_FIELD(arg0, f32 *, 0x180) = (f32) ((lbl_12_rodata_46C * lbl_80385B08) + M2C_FIELD(arg0, f32 *, 0x180));
                temp_f1 = M2C_FIELD(arg0, f32 *, 0x1F0);
                if (M2C_FIELD(arg0, f32 *, 0x180) > temp_f1) {
                    M2C_FIELD(arg0, f32 *, 0x180) = temp_f1;
                }
            }
        } else {
            M2C_FIELD(arg0, f32 *, 0x180) = (f32) -((lbl_12_rodata_484 * lbl_80385B08) - M2C_FIELD(arg0, f32 *, 0x180));
            ((s32)0);
            if (M2C_FIELD(arg0, f32 *, 0x180) == lbl_12_rodata_3B8) {
                M2C_FIELD(arg0, f32 *, 0x180) = (f32) lbl_12_rodata_3B8;
                M2C_FIELD(arg0, u8 *, 0x1FA) = 0U;
                M2C_FIELD(arg0, s16 *, 0x1F8) = (s16) (M2C_FIELD(arg0, s16 *, 0x1F8) + 1);
            }
        }
    }
    temp_r3_4 = M2C_FIELD(arg0, u16 *, 0x100);
    if (temp_r3_4 & ~0xFFFFBFFF) {
        if (temp_r3_4 & 0x2000) {
            fn_80123D9C(arg0 + 0x80, M2C_FIELD(arg0, u32 *, 0xA8), 0x46U, 0x222U);
            fn_80121C0C(arg0 + 0x80, arg0 + 0x110, 0U);
            M2C_FIELD(arg0, u16 *, 0x100) = (u16) (M2C_FIELD(arg0, u16 *, 0x100) & 0xFFFFDFFF);
            return;
        }
        fn_8003CFD0((u32) &lbl_802B2900, arg0);
    }
}
