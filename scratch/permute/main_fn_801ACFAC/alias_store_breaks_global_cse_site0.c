#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80219BE8;
__declspec(section ".data") extern M2C_UNK lbl_8036560C;

s32 *fn_801ACFAC(void) {
    s32 *temp_r3;
    s32 temp_ctr;
    s32 temp_r4;
    s32 temp_r4_2;
    s32 temp_r4_3;
    s32 temp_r4_4;
    s32 temp_r4_5;
    s32 temp_r4_6;
    s32 temp_r4_7;
    s32 temp_r4_8;
    u8 *temp_r3_2;
    u8 *temp_r3_3;
    u8 *temp_r3_4;
    u8 *temp_r3_5;
    u8 *temp_r3_6;
    u8 *temp_r3_7;
    M2C_UNK *phi_r3;
    s32 phi_ctr;
    s32 phi_r4;
    s32 phi_r4_2;

    phi_r3 = &lbl_8036560C;
    phi_ctr = 4;
    phi_r4 = 0;
    phi_r4_2 = 0;
loop_1:
    if ((s32) M2C_FIELD(phi_r3, s32 *, 0) != 0) {
        temp_r4 = phi_r4_2 + 1;
        temp_r3_2 = (unsigned char *) (phi_r3 + 0xC);
        *((s32 *) &phi_r4) = temp_r4;
        if ((s32) M2C_FIELD(phi_r3, s32 *, 0xC) != 0) {
            temp_r4_2 = 1 + temp_r4;
            temp_r3_3 = temp_r3_2 + 0xC;
            phi_r4 = temp_r4_2;
            if ((s32) M2C_FIELD(temp_r3_2, s32 *, 0xC) != 0) {
                temp_r4_3 = 1 + temp_r4_2;
                temp_r3_4 = temp_r3_3 + 0xC;
                phi_r4 = temp_r4_3;
                if ((s32) M2C_FIELD(temp_r3_3, s32 *, 0xC) != 0) {
                    temp_r4_4 = temp_r4_3 + 1;
                    temp_r3_5 = temp_r3_4 + 0xC;
                    phi_r4 = temp_r4_4;
                    if ((s32) M2C_FIELD(temp_r3_4, s32 *, 0xC) != 0) {
                        temp_r4_5 = temp_r4_4 + 1;
                        temp_r3_6 = temp_r3_5 + 0xC;
                        phi_r4 = temp_r4_5;
                        if ((s32) M2C_FIELD(temp_r3_5, s32 *, 0xC) != 0) {
                            temp_r4_6 = temp_r4_5 + 1;
                            temp_r3_7 = temp_r3_6 + 0xC;
                            phi_r4 = temp_r4_6;
                            if ((s32) M2C_FIELD(temp_r3_6, s32 *, 0xC) != 0) {
                                temp_r4_7 = temp_r4_6 + 1;
                                phi_r4 = temp_r4_7;
                                if ((s32) M2C_FIELD(temp_r3_7, s32 *, 0xC) != 0) {
                                    temp_r4_8 = temp_r4_7 + 1;
                                    temp_ctr = phi_ctr - 1;
                                    phi_r3 = (int *) (temp_r3_7 + 0xC + 0xC);
                                    phi_ctr = temp_ctr;
                                    phi_r4 = temp_r4_8;
                                    phi_r4 = temp_r4_8;
                                    phi_r4_2 = temp_r4_8;
                                    if (temp_ctr != 0) {
                                        goto loop_1;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    if (phi_r4 == 0x20) {
        fn_801AB68C((s32) &lbl_80219BE8);
        return NULL;
    }
    temp_r3 = (int *) ((u8 *)&lbl_8036560C + (phi_r4 * 0xC));
    *temp_r3 = 1;
    return temp_r3;
}
