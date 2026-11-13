#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802C07B0;
extern u32 lbl_80385F2C;
extern const f32 lbl_803885E8;
extern const f32 lbl_80388600;
extern const f32 lbl_80388604;

u32 fn_80091020(u32 arg0, f32 farg0) {
    M2C_UNK *temp_r5_8;
    s16 temp_r0;
    s32 temp_ctr;
    s32 temp_r4;
    s32 temp_r4_2;
    s32 temp_r4_3;
    s32 temp_r4_4;
    s32 temp_r4_5;
    s32 temp_r4_6;
    s32 temp_r4_7;
    s32 temp_r4_8;
    s32 temp_r4_9;
    void *temp_r31;
    u8 *temp_r5;
    u8 *temp_r5_2;
    u8 *temp_r5_3;
    u8 *temp_r5_4;
    u8 *temp_r5_5;
    u8 *temp_r5_6;
    u8 *temp_r5_7;
    M2C_UNK *phi_r5;
    s32 phi_ctr;
    s32 phi_r4;
    s32 phi_r4_2;
    s32 phi_r5_2;

    phi_r5 = &lbl_802C07B0;
    phi_ctr = 0x10;
    phi_r4 = 0;
    phi_r5_2 = (s32) &lbl_802C07B0;
    phi_r4_2 = 0;
loop_1:
    if ((s32) arg0 == (s32) M2C_FIELD(phi_r5, s32 *, 0x68)) {

    } else {
        temp_r4 = phi_r4_2 + 1;
        temp_r5 = (unsigned char *) (phi_r5 + 0x74);
        phi_r4 = temp_r4;
        phi_r5_2 = (s32) temp_r5;
        if ((s32) arg0 == (s32) M2C_FIELD(phi_r5, s32 *, 0xDC)) {

        } else {
            temp_r4_2 = temp_r4 + 1;
            temp_r5_2 = temp_r5 + 0x74;
            phi_r4 = temp_r4_2;
            phi_r5_2 = (s32) temp_r5_2;
            if ((s32) arg0 == (s32) M2C_FIELD(temp_r5, s32 *, 0xDC)) {

            } else {
                temp_r4_3 = temp_r4_2 + 1;
                temp_r5_3 = temp_r5_2 + 0x74;
                phi_r4 = temp_r4_3;
                phi_r5_2 = (s32) temp_r5_3;
                if ((s32) arg0 == (s32) M2C_FIELD(temp_r5_2, s32 *, 0xDC)) {

                } else {
                    temp_r4_4 = temp_r4_3 + 1;
                    temp_r5_4 = temp_r5_3 + 0x74;
                    phi_r4 = temp_r4_4;
                    phi_r5_2 = (s32) temp_r5_4;
                    if ((s32) arg0 == (s32) M2C_FIELD(temp_r5_3, s32 *, 0xDC)) {

                    } else {
                        temp_r4_5 = temp_r4_4 + 1;
                        temp_r5_5 = temp_r5_4 + 0x74;
                        phi_r4 = temp_r4_5;
                        phi_r5_2 = (s32) temp_r5_5;
                        if ((s32) arg0 == (s32) M2C_FIELD(temp_r5_4, s32 *, 0xDC)) {

                        } else {
                            temp_r4_6 = temp_r4_5 + 1;
                            temp_r5_6 = temp_r5_5 + 0x74;
                            phi_r4 = temp_r4_6;
                            phi_r5_2 = (s32) temp_r5_6;
                            if ((s32) arg0 == (s32) M2C_FIELD(temp_r5_5, s32 *, 0xDC)) {

                            } else {
                                temp_r4_7 = temp_r4_6 + 1;
                                temp_r5_7 = temp_r5_6 + 0x74;
                                phi_r4 = temp_r4_7;
                                phi_r5_2 = (s32) temp_r5_7;
                                if ((s32) arg0 == (s32) M2C_FIELD(temp_r5_6, s32 *, 0xDC)) {

                                } else {
                                    temp_r5_8 = (int *) (temp_r5_7 + 0x74);
                                    temp_r4_8 = temp_r4_7 + 1;
                                    temp_ctr = phi_ctr - 1;
                                    phi_r5 = temp_r5_8;
                                    phi_ctr = temp_ctr;
                                    phi_r4 = temp_r4_8;
                                    phi_r5_2 = (s32) temp_r5_8;
                                    phi_r5_2 = (s32) temp_r5_8;
                                    phi_r4_2 = temp_r4_8;
                                    if (temp_ctr == 0) {
                                        phi_r4 = -1;
                                    } else {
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
    if (((u32) lbl_80385F2C == 0U) || (phi_r4 < 0) || (phi_r4 >= 0x80)) {
        return -1U;
    }
    temp_r4_9 = phi_r4 * 0x74;
    temp_r31 = (u8 *)&temp_r4_9 + lbl_802C07B0;
    temp_r0 = M2C_FIELD(temp_r31, s16 *, 0x24);
    if (temp_r0 != 2) {
        if (temp_r0 < 2) {
            goto block_28;
        }
        if (temp_r0 < 4) {

        } else {
block_28:
            M2C_FIELD(temp_r31, s16 *, 0x24) = 0;
        }
    } else {
        ((s32)0);
        if (farg0 == lbl_803885E8) {
            fn_8018A940(temp_r31, temp_r4_9, phi_r5_2);
            M2C_FIELD(temp_r31, s16 *, 0x24) = 0;
        } else {
            fn_8018AFFC((s32) ((lbl_80388600 * farg0) / lbl_80388604), (s32) temp_r31, phi_r5_2, ((s32)0), ((s32)0), ((s32)0));
            M2C_FIELD(temp_r31, s16 *, 0x24) = 3;
        }
    }
    return -1U;
}
