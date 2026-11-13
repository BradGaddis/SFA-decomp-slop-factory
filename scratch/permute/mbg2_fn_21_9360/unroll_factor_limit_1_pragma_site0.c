#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_21_bss_18;

u8 fn_21_9360(u16 arg0, u8 arg2, u8 arg3, u8 arg4) {
    u8 temp_r3;
    u8 temp_r3_2;
    u8 temp_r3_3;
    u8 temp_r3_4;
    u8 phi_r5;
    u8 phi_r7;
    u8 phi_r6;
    u8 phi_r7_2;
    u8 phi_r6_2;
    u8 phi_r5_2;
    u8 phi_r4;
    u8 phi_r0;

    phi_r5 = arg2;
    phi_r7 = arg4;
    phi_r6 = arg3;
    if (arg0 == 0x5015) {
        if ((u8) M2C_FIELD(((u8 *)&lbl_21_bss_18 + 0x358), u8 *, 6) == 0) {
            phi_r5 = M2C_FIELD(&lbl_21_bss_18, u8 *, 0x178);
        }
        if ((u8) M2C_FIELD(((u8 *)&lbl_21_bss_18 + 0x358), u8 *, 7) == 0) {
            phi_r6 = M2C_FIELD(&lbl_21_bss_18, u8 *, 0x1C4);
        }
        if ((u8) M2C_FIELD(((u8 *)&lbl_21_bss_18 + 0x358), u8 *, 8) == 0) {
            phi_r7 = M2C_FIELD(&lbl_21_bss_18, u8 *, 0x210);
        }
        return (u8) (phi_r5 | (((phi_r7 * 4) & 0x3FC) | ((phi_r6 * 2) & 0x1FE)));
    }
    if (arg0 == 0x4015) {
        phi_r7_2 = M2C_FIELD(&lbl_21_bss_18, u8 *, 0x24);
        if ((u8) M2C_FIELD(&lbl_21_bss_18, u8 *, 0x358) != 0) {
            phi_r7_2 = (u8) (M2C_FIELD(&lbl_21_bss_18, u8 *, 0x358) - 1);
        }
        temp_r3 = M2C_FIELD(((u8 *)&lbl_21_bss_18 + 0x358), u8 *, 1);
        phi_r6_2 = M2C_FIELD(&lbl_21_bss_18, u8 *, 0x70);
        if (temp_r3 != 0) {
            phi_r6_2 = (u8) (temp_r3 - 1);
        }
        temp_r3_2 = M2C_FIELD(((u8 *)&lbl_21_bss_18 + 0x358), u8 *, 2);
        phi_r5_2 = M2C_FIELD(&lbl_21_bss_18, u8 *, 0xBC);
        if (temp_r3_2 != 0) {
            phi_r5_2 = (u8) (temp_r3_2 - 1);
        }
        temp_r3_3 = M2C_FIELD(((u8 *)&lbl_21_bss_18 + 0x358), u8 *, 3);
        phi_r4 = M2C_FIELD(&lbl_21_bss_18, u8 *, 0x108);
        if (temp_r3_3 != 0) {
            phi_r4 = (u8) (temp_r3_3 - 1);
        }
        temp_r3_4 = M2C_FIELD(((u8 *)&lbl_21_bss_18 + 0x358), u8 *, 4);
        phi_r0 = M2C_FIELD(&lbl_21_bss_18, u8 *, 0x154);
        if (temp_r3_4 != 0) {
            phi_r0 = (u8) (temp_r3_4 - 1);
        }
        return (u8) (phi_r7_2 | (((phi_r6_2 * 2) & 0x1FE) | (((phi_r5_2 * 4) & 0x3FC) | (((phi_r4 * 8) & 0x7F8) | ((M2C_FIELD(((u8 *)&lbl_21_bss_18 + 0x154), u8 *, 0x20) << 7) | ((phi_r0 * 0x10) & 0xFF0))))));
    }
    if ((s32) (u8) arg0 != 0x91) {
        if ((s32) (u8) arg0 < 0x91) {
            if ((s32) (u8) arg0 < 0x90) {
                /* Duplicate return node #28. Try simplifying control flow for better match */
                return 0U;
            }
            return M2C_FIELD(((u8 *)&lbl_21_bss_18 + 0x2F4), u8 *, 0x2D);
        }
        if ((s32) (u8) arg0 < 0x93) {
            return M2C_FIELD(((u8 *)&lbl_21_bss_18 + 0x2F4), u8 *, 0x39);
        }
        /* Duplicate return node #28. Try simplifying control flow for better match */
        return 0U;
    }
    return 0U;
}