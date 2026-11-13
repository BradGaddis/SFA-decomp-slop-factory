#pragma ppc_unroll_factor_limit 1
#include "types.h"


u32 fn_801F6CC4(u32 arg0, u32 arg1, u32 arg2) {
    s32 temp_r3;
    u16 phi_r30;
    s32 phi_r0;
    u32 phi_r30_2;
    u16 phi_r30_3;
    u8 *phi_r4;
    u16 phi_r30_4;
    u8 *phi_r4_2;

    phi_r30 = 0U;
    phi_r30_2 = 0U;
    phi_r30_3 = 0U;
    phi_r30_4 = 0U;
    if (arg1 == 0) {

    } else if (arg2 == 0) {
        phi_r30_2 = -1U;
    } else {
        temp_r3 = is_utf8_complete((void *) arg1, (s32) arg2);
        if (temp_r3 < 0) {
            phi_r30_2 = -1U;
        } else {
            phi_r4 = (u8 *) arg1;
            phi_r4_2 = (u8 *) arg1;
            if (temp_r3 != 2) {
                if (temp_r3 < 2) {
                    if (temp_r3 < 1) {

                    } else {
                        goto block_13;
                    }
                } else if (temp_r3 < 4) {
                    phi_r30_4 = (M2C_FIELD(arg1, M2C_UNK *, 0) << 6) & 0x3C0;
                    phi_r4_2 = (unsigned char *) (arg1 + 1);
                    goto block_12;
                }
            } else {
block_12:
                phi_r30_3 = ((phi_r30_4 | (*phi_r4_2 & 0x3F)) << 6) & 0xFFC0;
                phi_r4 = 1 + phi_r4_2;
block_13:
                phi_r30 = (u16) (phi_r30_3 | (*phi_r4 & 0x7F));
            }
            if (phi_r30 == 0) {
                phi_r0 = 0;
            } else if (phi_r30 < 0x80U) {
                phi_r0 = 1;
            } else if (phi_r30 < 0x800U) {
                phi_r0 = 2;
            } else {
                phi_r0 = 3;
            }
            if (phi_r0 != temp_r3) {
                phi_r30_2 = -1U;
            } else {
                if (arg0 != 0) {
                    M2C_FIELD(arg0, M2C_UNK *, 0) = phi_r30;
                }
                phi_r30_2 = (u32) temp_r3;
            }
        }
    }
    return phi_r30_2;
}
