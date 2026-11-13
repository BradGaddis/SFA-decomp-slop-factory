#pragma ppc_unroll_factor_limit 1
#include "types.h"

M2C_UNK fn_21_7BA0(s32);                            /* extern */
M2C_UNK fn_21_7C00();                               /* extern */
M2C_UNK fn_21_7CC0();                               /* extern */
__declspec(section ".data") extern M2C_UNK lbl_21_bss_16C;
__declspec(section ".data") extern M2C_UNK lbl_21_data_7390;

void fn_21_7EC0(M2C_UNK arg_sp0) {
    u16 s0;
    s32 temp_r0;
    s32 temp_r5;
    u32 temp_r4;
    u8 temp_r3;
    u32 var_r28;

    if ((u8) M2C_FIELD(&lbl_21_bss_16C, u8 *, 0) != 0) {
        var_r28 = 0U;
        do {
            M2C_FIELD(&lbl_21_bss_16C, s32 *, 4) = (s32) (M2C_FIELD(&lbl_21_bss_16C, s32 *, 4) + M2C_FIELD(&lbl_21_bss_16C, s32 *, 8));
            if ((u16) M2C_FIELD(&lbl_21_bss_16C, s32 *, 4) != (u16) M2C_FIELD(&lbl_21_bss_16C, u16 *, 0x1A)) {
                temp_r5 = M2C_FIELD(&lbl_21_bss_16C, u16 *, 0x1A) & 7;
                if (temp_r5 == 0) {
                    temp_r4 = M2C_FIELD(&lbl_21_bss_16C, u16 *, 0x18) + (((u16) M2C_FIELD(&lbl_21_bss_16C, u16 *, 0x1A) >> 3U) & 0x1FFF);
                    if (temp_r4 < 0x2000U) {
                        M2C_FIELD(&lbl_21_bss_16C, u8 ***, 0x1C) = (unsigned char **) ((u8) *(M2C_FIELD(&lbl_21_data_7390, u8 ***, 0x3A0) + temp_r4));
                    } else {
                        M2C_FIELD(&lbl_21_bss_16C, u8 ***, 0x1C) = (unsigned char **) ((u8) *(M2C_FIELD(&lbl_21_data_7390, u8 ***, 0x3A4) + (temp_r4 - 0x2000)));
                    }
                }
                fn_21_7BA0((M2C_FIELD(&lbl_21_bss_16C, u8 *, 0x1C) << temp_r5) & 0x80);
                M2C_FIELD(&lbl_21_bss_16C, u16 *, 0x1A) = (u16) M2C_FIELD(&lbl_21_bss_16C, s32 *, 4);
                if ((u32) M2C_FIELD(&lbl_21_bss_16C, u32 *, 0x14) != 0) {
                    M2C_FIELD(&lbl_21_bss_16C, u32 *, 0x14) = (u32) (M2C_FIELD(&lbl_21_bss_16C, u32 *, 0x14) - 1);
                }
                if ((u32) M2C_FIELD(&lbl_21_bss_16C, u32 *, 0x14) == 0) {
                    temp_r3 = M2C_FIELD(((u8 *)&lbl_21_data_7390 + 0x60), u8 *, 0x10);
                    temp_r0 = (temp_r3 >> 6U) & 1;
                    if (temp_r0 != 1) {
                        if (temp_r0 < 1) {
                            if (temp_r0 < 0) {

                            } else {
                                M2C_FIELD(&lbl_21_bss_16C, u8 *, 0) = 0U;
                                if ((u32) ((temp_r3 >> 7U) & 1) == 1) {
                                    M2C_FIELD(&lbl_21_bss_16C, s8 *, 0x20) = 1;
                                }
                            }
                        }
                    } else {
                        M2C_FIELD(&lbl_21_bss_16C, s32 *, 4) = 0;
                        M2C_FIELD(&lbl_21_bss_16C, u16 *, 0x1A) = 0U;
                        M2C_FIELD(&lbl_21_bss_16C, u32 *, 0x14) = (u32) ((M2C_FIELD(&lbl_21_bss_16C, s32 *, 0x10) + 1) * 8);
                    }
                }
            }
            var_r28 += 1;
        } while (var_r28 < 2U);
    }
    fn_21_7C00();
    fn_21_7CC0();
}
