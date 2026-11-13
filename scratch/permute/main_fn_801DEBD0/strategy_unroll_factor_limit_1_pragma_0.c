#pragma ppc_unroll_factor_limit 1
#include "types.h"


u32 fn_801DEBD0(u32 arg0, u32 arg1) {
    s32 temp_ctr;
    s32 temp_ctr_2;
    s32 temp_r4;
    s32 temp_r4_2;
    s32 temp_r4_3;
    s32 temp_r4_4;
    u8 temp_r0;
    u8 temp_r0_2;
    s32 phi_r4;
    s32 phi_r4_2;
    s32 phi_r3;
    s32 phi_r3_2;
    u8 *phi_r8;
    s32 phi_ctr;
    void *phi_r4_3;
    u32 phi_r0;
    s32 phi_r0_2;
    s32 phi_r4_4;
    s32 phi_r3_3;
    s32 phi_r3_4;
    u8 *phi_r8_2;
    s32 phi_ctr_2;
    void *phi_r4_5;
    u32 phi_r0_3;
    s32 phi_r0_4;

    if ((s32) M2C_FIELD(arg0, s32 *, 0xC) < 0x6E) {
        return 0U;
    }
    if (((u8) arg1 >= 0xC0U) && ((u8) arg1 <= 0xDFU)) {
        phi_r4 = 0xC0;
    } else if (((u8) arg1 >= 0xE0U) && ((u8) arg1 <= 0xEFU)) {
        phi_r4 = 0xE0;
    } else if (((u8) arg1 == 0xBD) || ((u8) arg1 == 0xBF)) {
        phi_r4 = 0xBD;
    } else {
        phi_r4 = 0;
    }
    switch (phi_r4) {                               /* irregular */
    case 0xC0:
        temp_r4 = M2C_FIELD(arg0, s32 *, 0);
        phi_r8 = M2C_FIELD(arg0, void **, 4);
        if (temp_r4 < 2) {
            if (temp_r4 < -1) {
                goto block_20;
            }
            phi_r4_2 = 0;
        } else {
block_20:
            phi_r4_2 = 1;
        }
        if (phi_r4_2 == 0) {
            phi_r3_2 = 0;
        } else {
            temp_r4_2 = M2C_FIELD(arg0, s32 *, 0xC);
            phi_r3 = 0;
            if ((temp_r4_2 == 0x6B) || (temp_r4_2 >= 0x6E)) {
                phi_r3 = 1;
            }
            if (phi_r3 == 0) {
                phi_r3_2 = 0;
            } else {
                phi_r3_2 = 1;
            }
        }
        if (phi_r3_2 == 0) {
            phi_r4_3 = NULL;
        } else {
  phi_r4_3 = NULL;
             phi_ctr = 0xD;
loop_32:
            if ((u8) M2C_FIELD(phi_r8, u8 *, 0x198) == (u8) arg1) {
                phi_r4_3 = phi_r8 + 0x180;
            } else if ((u8) M2C_FIELD(phi_r8, u8 *, 0x1D8) == (u8) arg1) {
                phi_r4_3 = phi_r8 + 0x1C0;
            } else {
                temp_ctr = phi_ctr - 1;
                phi_r8 += 0x80;
                phi_ctr = temp_ctr;
                if (temp_ctr != 0) {
                    goto loop_32;
                }
            }
        }
        if (phi_r4_3 == NULL) {
            return 0U;
        }
        if (((u8) arg1 >= 0xC0U) && ((u8) arg1 <= 0xDFU)) {
            phi_r0 = 0xC0U;
        } else if (((u8) arg1 >= 0xE0U) && ((u8) arg1 <= 0xEFU)) {
            phi_r0 = 0xE0U;
        } else if (((u8) arg1 == 0xBD) || ((u8) arg1 == 0xBF)) {
            phi_r0 = 0xBDU;
        } else {
            phi_r0 = 0U;
        }
        if (phi_r0 != 0xC0U) {
            phi_r0_2 = 0;
        } else {
            temp_r0 = M2C_FIELD(phi_r4_3, u8 *, 0x20);
            if (temp_r0 > 1U) {
                phi_r0_2 = 0;
            } else if (temp_r0 == 0) {
                phi_r0_2 = 0;
            } else {
                phi_r0_2 = 1;
            }
        }
        *((u8 *)0) = phi_r0_2;
        return 1U;
    case 0xE0:
        temp_r4_3 = M2C_FIELD(arg0, s32 *, 0);
        phi_r8_2 = M2C_FIELD(arg0, void **, 4);
        if (temp_r4_3 < 2) {
            if (temp_r4_3 < -1) {
                goto block_61;
            }
            phi_r4_4 = 0;
        } else {
block_61:
            phi_r4_4 = 1;
        }
        if (phi_r4_4 == 0) {
            phi_r3_4 = 0;
        } else {
            temp_r4_4 = M2C_FIELD(arg0, s32 *, 0xC);
            phi_r3_3 = 0;
            if ((temp_r4_4 == 0x6B) || (temp_r4_4 >= 0x6E)) {
                phi_r3_3 = 1;
            }
            if (!phi_r3_3) {
                phi_r3_4 = 0;
            } else {
                phi_r3_4 = 1;
            }
        }
        if (phi_r3_4 == 0) {
            phi_r4_5 = NULL;
        } else {
            phi_ctr_2 = 0xD;
            phi_r4_5 = NULL;
loop_73:
            if ((u8) M2C_FIELD(phi_r8_2, u8 *, 0x198) == (u8) arg1) {
                phi_r4_5 = phi_r8_2 + 0x180;
            } else if ((u8) M2C_FIELD(phi_r8_2, u8 *, 0x1D8) == (u8) arg1) {
                phi_r4_5 = phi_r8_2 + 0x1C0;
            } else {
                temp_ctr_2 = phi_ctr_2 - 1;
                phi_r8_2 += 0x80;
                phi_ctr_2 = temp_ctr_2;
                if (temp_ctr_2 != 0) {
                    goto loop_73;
                }
            }
        }
        if (phi_r4_5 == NULL) {
            return 0U;
        }
        if (((u8) arg1 >= 0xC0U) && ((u8) arg1 <= 0xDFU)) {
            phi_r0_3 = 0xC0U;
        } else if (((u8) arg1 >= 0xE0U) && ((u8) arg1 <= 0xEFU)) {
            phi_r0_3 = 0xE0U;
        } else if (((u8) arg1 == 0xBD) || ((u8) arg1 == 0xBF)) {
            phi_r0_3 = 0xBDU;
        } else {
            phi_r0_3 = 0U;
        }
        if (phi_r0_3 != 0xE0U) {
            phi_r0_4 = 0;
        } else {
            temp_r0_2 = M2C_FIELD(phi_r4_5, u8 *, 0x20);
            if (temp_r0_2 > 1U) {
                phi_r0_4 = 0;
            } else if (temp_r0_2 == 0) {
                phi_r0_4 = 0;
            } else {
                phi_r0_4 = 1;
            }
        }
        *((u8 *)0) = phi_r0_4;
        /* Duplicate return node #99. Try simplifying control flow for better match */
        return 1U;
    default:
        return 0U;
    }
}
