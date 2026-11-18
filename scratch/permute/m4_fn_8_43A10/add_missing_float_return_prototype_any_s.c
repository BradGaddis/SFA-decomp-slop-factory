#include "types.h"
u32 sp28;

extern M2C_UNK fn_8_271E0();                  /* extern */
extern s32 fn_8_4A34C();                /* extern */
__declspec(section ".data") extern u32 lbl_8_bss_10;
__declspec(section ".data") extern s32 lbl_8_bss_14;
__declspec(section ".data") extern u32 lbl_8_bss_18;
extern u8 *lbl_8_bss_1C;
extern u8 *lbl_8_bss_24;
extern u8 *lbl_8_bss_28;
extern u32 lbl_8_bss_2C;
__declspec(section ".data") extern s32 lbl_8_bss_30;
__declspec(section ".data") extern u32 lbl_8_bss_34;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_304;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_330;
__declspec(section ".data") extern M2C_UNK lbl_8_rodata_364;

s32 fn_8_43A10(u8 *arg0, u8 **arg1) {
    u32 sp10;
    u32 sp1C;
    u32 sp14;
    u32 sp20;
    u32 sp8;
    f32 temp_f1;
    f32 temp_f1_2;
    s32 temp_cr0_eq;
    s32 temp_cr0_eq_2;
    s32 temp_cr0_eq_3;
    s32 temp_ret;
    s32 temp_ret_2;
    u32 temp_r3;
    u32 temp_r3_2;
    u32 temp_r3_3;
    u32 temp_r7;
    u32 temp_r7_2;
    u32 temp_r7_3;
    u8 **temp_r4;
    u8 **temp_r4_3;
    u8 **temp_r4_5;
    u8 *temp_r4_2;
    u8 *temp_r4_4;
    u8 *temp_r4_6;
    f32 phi_f1;
    s32 phi_r6;
    f32 phi_f1_2;
    s32 phi_r6_2;
    f32 phi_f1_3;
    s32 phi_r6_3;
    s32 phi_r31;
    s32 phi_r31_2;

    f32 __m2c_bw1;
    f32 __m2c_bw2;
    f32 __m2c_bw3;
    if ((u8) M2C_FIELD(arg0, u8 *, 8) != 0) {
        phi_f1 = M2C_FIELD(*arg1, f32 (*)(u32 *), 0x58)(&sp20);
        phi_r31 = 0;
        if ((u32) M2C_FIELD(arg0, u32 *, 0x1C) == sp20) {
            temp_ret = fn_8_4A34C(arg0 + 0x1C, 0, sp28);
            phi_f1 = (*( f32 *)(u8 *)&(temp_ret));
            if (temp_ret == 0) {
                phi_r31 = 1;
            }
        }
        temp_cr0_eq = sp28 == 0U;
        if ((temp_cr0_eq == 0) && (temp_cr0_eq == 0)) {
            temp_r3 = sp28 - 0x10;
            if (temp_r3 & 0xF) {
                fn_801F75F0((u32) &lbl_8_rodata_304, phi_f1);
            } else if ((s32) M2C_FIELD(temp_r3, s32 *, 0xC) != 0) {
                fn_801F75F0((u32) &lbl_8_rodata_330, phi_f1);
            } else if ((sp28 < (u32) lbl_8_bss_10) || (sp28 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
                fn_801F75F0((u32) &lbl_8_rodata_364, phi_f1);
            } else {
                temp_r4 = M2C_FIELD(temp_r3, u8 ***, 4);
                if (temp_r4 != 0) {
                    *temp_r4 = M2C_FIELD(temp_r3, u8 **, 0);
                }
                temp_r4_2 = M2C_FIELD(temp_r3, u8 **, 0);
                if (temp_r4_2 != 0) {
                    M2C_FIELD(temp_r4_2, u8 ***, 4) = (u8 **) M2C_FIELD(temp_r3, u8 ***, 4);
                }
                if ((u32)((u8 *) lbl_8_bss_2C) == (u32)(temp_r3)) {
                    lbl_8_bss_2C = (unsigned int)(M2C_FIELD(temp_r3, u8 **, 0));
                }
                temp_r7 = M2C_FIELD(temp_r3, u32 *, 8);
                phi_r6 = (1 << (temp_r7 + (lbl_8_bss_30 + 1))) + 0x10;
                if (temp_r7 >= (u32) lbl_8_bss_34) {
                    phi_r6 = ((temp_r7 + 0xF) & 0xFFFFFFF0) + 0x10;
                }
                if ((u32) lbl_8_bss_18 == (u32) (temp_r3 + phi_r6)) {
                    lbl_8_bss_18 = temp_r3;
                    lbl_8_bss_1C += phi_r6;
                } else if (temp_r7 >= (u32) lbl_8_bss_34) {
                    if ((u8 *) lbl_8_bss_28 != 0) {
                        M2C_FIELD(lbl_8_bss_28, u32 *, 4) = temp_r3;
                    }
                    M2C_FIELD(temp_r3, u8 ***, 4) = 0;
                    M2C_FIELD(temp_r3, u8 **, 0) = (u8 *) lbl_8_bss_28;
                    lbl_8_bss_28 = (u8 *) temp_r3;
                } else {
                    M2C_FIELD(temp_r3, u8 **, 0) = (u8 *) *(lbl_8_bss_24 + (temp_r7 * 4));
                    *(lbl_8_bss_24 + (M2C_FIELD(temp_r3, u32 *, 8) * 4)) = temp_r3;
                }
            }
        }
        return phi_r31;
    }
    fn_8_271E0(&sp14, arg0 + 0xC);
    temp_f1 = M2C_FIELD(*arg1, f32 (*)(u32 *, u8 **), 0x58)(&sp8, arg1);
    phi_f1_2 = temp_f1;
    phi_f1_3 = temp_f1;
    phi_r31_2 = 0;
    if (sp14 == sp8) {
        /* add `extern f32 fn_8_4A34C(s32);` at file scope if retail shows a bare `bl` with no conversion */
        temp_ret_2 = fn_8_4A34C(&sp14, 0, sp10);
        temp_f1_2 = (*( f32 *)(u8 *)&(temp_ret_2));
        phi_f1_2 = temp_f1_2;
        phi_f1_3 = temp_f1_2;
        if (temp_ret_2 == 0) {
            phi_r31_2 = 1;
        }
    }
    temp_cr0_eq_2 = sp10 == 0U;
    if ((temp_cr0_eq_2 == 0) && (temp_cr0_eq_2 == 0)) {
        temp_r3_2 = sp10 - 0x10;
        if (temp_r3_2 & 0xF) {
            __m2c_bw1 = (fn_801F75F0((u32) &lbl_8_rodata_304, phi_f1_2));
            phi_f1_3 = (*( f32 *)(u8 *)&__m2c_bw1);
        } else if ((s32) M2C_FIELD(temp_r3_2, s32 *, 0xC) != 0) {
            __m2c_bw2 = (fn_801F75F0((u32) &lbl_8_rodata_330, phi_f1_2));
            phi_f1_3 = (*( f32 *)(u8 *)&__m2c_bw2);
        } else if ((sp10 < (u32) lbl_8_bss_10) || (sp10 >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
            __m2c_bw3 = (fn_801F75F0((u32) &lbl_8_rodata_364, phi_f1_2));
            phi_f1_3 = (*( f32 *)(u8 *)&__m2c_bw3);
        } else {
            temp_r4_3 = M2C_FIELD(temp_r3_2, u8 ***, 4);
            if (temp_r4_3 != 0) {
                *temp_r4_3 = M2C_FIELD(temp_r3_2, u8 **, 0);
            }
            temp_r4_4 = M2C_FIELD(temp_r3_2, u8 **, 0);
            if (temp_r4_4 != 0) {
                M2C_FIELD(temp_r4_4, u8 ***, 4) = (u8 **) M2C_FIELD(temp_r3_2, u8 ***, 4);
            }
            if ((u32)((u8 *) lbl_8_bss_2C) == (u32)(temp_r3_2)) {
                lbl_8_bss_2C = (unsigned int)(M2C_FIELD(temp_r3_2, u8 **, 0));
            }
            temp_r7_2 = M2C_FIELD(temp_r3_2, u32 *, 8);
            phi_r6_2 = (1 << (temp_r7_2 + (lbl_8_bss_30 + 1))) + 0x10;
            if (temp_r7_2 >= (u32) lbl_8_bss_34) {
                phi_r6_2 = ((temp_r7_2 + 0xF) & 0xFFFFFFF0) + 0x10;
            }
            if ((u32) lbl_8_bss_18 == (u32) (temp_r3_2 + phi_r6_2)) {
                lbl_8_bss_18 = temp_r3_2;
                lbl_8_bss_1C += phi_r6_2;
            } else if (temp_r7_2 >= (u32) lbl_8_bss_34) {
                if ((u8 *) lbl_8_bss_28 != 0) {
                    M2C_FIELD(lbl_8_bss_28, u32 *, 4) = temp_r3_2;
                }
                M2C_FIELD(temp_r3_2, u8 ***, 4) = 0;
                M2C_FIELD(temp_r3_2, u8 **, 0) = (u8 *) lbl_8_bss_28;
                lbl_8_bss_28 = (u8 *) temp_r3_2;
            } else {
                M2C_FIELD(temp_r3_2, u8 **, 0) = (u8 *) *(lbl_8_bss_24 + (temp_r7_2 * 4));
                *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_2, u32 *, 8) * 4)) = temp_r3_2;
            }
        }
    }
    temp_cr0_eq_3 = sp1C == 0U;
    if ((temp_cr0_eq_3 == 0) && (temp_cr0_eq_3 == 0)) {
        temp_r3_3 = sp1C - 0x10;
        if (temp_r3_3 & 0xF) {
            fn_801F75F0((u32) &lbl_8_rodata_304, phi_f1_3);
        } else if ((s32) M2C_FIELD(temp_r3_3, s32 *, 0xC) != 0) {
            fn_801F75F0((u32) &lbl_8_rodata_330, phi_f1_3);
        } else if ((sp1C < (u32) lbl_8_bss_10) || (sp1C >= (u32) (lbl_8_bss_10 + lbl_8_bss_14))) {
            fn_801F75F0((u32) &lbl_8_rodata_364, phi_f1_3);
        } else {
            temp_r4_5 = M2C_FIELD(temp_r3_3, u8 ***, 4);
            if (temp_r4_5 != 0) {
                *temp_r4_5 = M2C_FIELD(temp_r3_3, u8 **, 0);
            }
            temp_r4_6 = M2C_FIELD(temp_r3_3, u8 **, 0);
            if (temp_r4_6 != 0) {
                M2C_FIELD(temp_r4_6, u8 ***, 4) = (u8 **) M2C_FIELD(temp_r3_3, u8 ***, 4);
            }
            if ((u32)((u8 *) lbl_8_bss_2C) == (u32)(temp_r3_3)) {
                lbl_8_bss_2C = (unsigned int)(M2C_FIELD(temp_r3_3, u8 **, 0));
            }
            temp_r7_3 = M2C_FIELD(temp_r3_3, u32 *, 8);
            phi_r6_3 = (1 << (temp_r7_3 + (lbl_8_bss_30 + 1))) + 0x10;
            if (temp_r7_3 >= (u32) lbl_8_bss_34) {
                phi_r6_3 = ((temp_r7_3 + 0xF) & 0xFFFFFFF0) + 0x10;
            }
            if ((u32) lbl_8_bss_18 == (u32) (temp_r3_3 + phi_r6_3)) {
                lbl_8_bss_18 = temp_r3_3;
                lbl_8_bss_1C += phi_r6_3;
            } else if (temp_r7_3 >= (u32) lbl_8_bss_34) {
                if ((u8 *) lbl_8_bss_28 != 0) {
                    M2C_FIELD(lbl_8_bss_28, u32 *, 4) = temp_r3_3;
                }
                M2C_FIELD(temp_r3_3, u8 ***, 4) = 0;
                M2C_FIELD(temp_r3_3, u8 **, 0) = (u8 *) lbl_8_bss_28;
                lbl_8_bss_28 = (u8 *) temp_r3_3;
            } else {
                M2C_FIELD(temp_r3_3, u8 **, 0) = (u8 *) *(lbl_8_bss_24 + (temp_r7_3 * 4));
                *(lbl_8_bss_24 + (M2C_FIELD(temp_r3_3, u32 *, 8) * 4)) = temp_r3_3;
            }
        }
    }
    return phi_r31_2;
}
