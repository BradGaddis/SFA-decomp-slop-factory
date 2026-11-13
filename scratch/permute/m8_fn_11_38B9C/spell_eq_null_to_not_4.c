#include "types.h"

extern s32 fn_11_3D8E0();                                  /* extern */
__declspec(section ".data") extern f32 lbl_11_rodata_1520;

s16 fn_11_38B9C(u32 arg0) {
    s16 temp_r3_5;
    s32 temp_cr0_eq;
    s32 temp_ctr;
    s32 temp_ctr_2;
    s32 temp_ctr_3;
    s32 temp_ctr_4;
    s32 temp_r31;
    s32 temp_r3_2;
    s32 temp_r3_4;
    s32 temp_r4;
    s32 temp_r4_2;
    void *temp_r3;
    void *temp_r3_3;
    u8 *temp_r7;
    u8 *temp_r7_2;
    u8 *phi_r5;
    s32 phi_ctr;
    u8 *phi_r6;
    s32 phi_ctr_2;
    u8 *phi_r5_2;
    s32 phi_ctr_3;
    u8 *phi_r6_2;
    s32 phi_ctr_4;
    f32 phi_f0;
    s16 phi_r3;

    temp_cr0_eq = arg0 == 0U;
    if (temp_cr0_eq != 0) {
        return 1;
    }
    if (temp_cr0_eq == 0) {
        temp_r31 = fn_11_3D8E0();
        temp_r3 = (void *) (fn_80126D5C());
        if (temp_r3 == NULL) {
            phi_f0 = lbl_11_rodata_1520;
        } else {
            temp_r7 = M2C_FIELD(temp_r3, void **, 0x240);
            if (temp_r7 == NULL) {
                phi_f0 = lbl_11_rodata_1520;
            } else {
                temp_r4 = M2C_FIELD(temp_r7, s32 *, 0x14);
                temp_r3_2 = M2C_FIELD(temp_r7, s32 *, 0x10);
                phi_r5 = temp_r7 + M2C_FIELD(temp_r7, s32 *, 8);
                phi_ctr = temp_r4;
                phi_r6 = temp_r7 + M2C_FIELD(temp_r7, s32 *, 4);
                if (temp_r4 > 0) {
loop_8:
                    if ((s32) M2C_FIELD(phi_r5, s32 *, 0) == temp_r31) {
                        phi_f0 = M2C_FIELD(phi_r5, f32 *, 0xC);
                    } else {
                        temp_ctr = phi_ctr - 1;
                        phi_r5 += 0x6C;
                        phi_ctr = temp_ctr;
                        if (temp_ctr == 0) {
                            goto block_11;
                        }
                        goto loop_8;
                    }
                } else {
block_11:
                    phi_ctr_2 = temp_r3_2;
                    if (temp_r3_2 > 0) {
loop_12:
                        if ((s32) M2C_FIELD(phi_r6, s32 *, 0) == temp_r31) {
                            phi_f0 = M2C_FIELD(phi_r6, f32 *, 0xC);
                        } else {
                            temp_ctr_2 = phi_ctr_2 - 1;
                            phi_r6 += 0x4C;
                            phi_ctr_2 = temp_ctr_2;
                            if (!temp_ctr_2) {
                                goto block_15;
                            }
                            goto loop_12;
                        }
                    } else {
block_15:
                        phi_f0 = lbl_11_rodata_1520;
                    }
                }
            }
        }
    } else {
        temp_r3_3 = (void *) (fn_80126D5C());
        if (temp_r3_3 == NULL) {
            phi_f0 = lbl_11_rodata_1520;
        } else {
            temp_r7_2 = M2C_FIELD(temp_r3_3, void **, 0x240);
            if (temp_r7_2 == NULL) {
                phi_f0 = lbl_11_rodata_1520;
            } else {
                temp_r4_2 = M2C_FIELD(temp_r7_2, s32 *, 0x14);
                temp_r3_4 = M2C_FIELD(temp_r7_2, s32 *, 0x10);
                phi_r5_2 = temp_r7_2 + M2C_FIELD(temp_r7_2, s32 *, 8);
                phi_ctr_3 = temp_r4_2;
                phi_r6_2 = temp_r7_2 + M2C_FIELD(temp_r7_2, s32 *, 4);
                if (temp_r4_2 > 0) {
loop_21:
                    if ((s32) M2C_FIELD(phi_r5_2, s32 *, 0) == 0x2A) {
                        phi_f0 = M2C_FIELD(phi_r5_2, f32 *, 0xC);
                    } else {
                        temp_ctr_3 = phi_ctr_3 - 1;
                        phi_r5_2 += 0x6C;
                        phi_ctr_3 = temp_ctr_3;
                        if (temp_ctr_3 == 0) {
                            goto block_24;
                        }
                        goto loop_21;
                    }
                } else {
block_24:
                    phi_ctr_4 = temp_r3_4;
                    if (temp_r3_4 > 0) {
loop_25:
                        if ((s32) M2C_FIELD(phi_r6_2, s32 *, 0) == 0x2A) {
                            phi_f0 = M2C_FIELD(phi_r6_2, f32 *, 0xC);
                        } else {
                            temp_ctr_4 = phi_ctr_4 - 1;
                            phi_r6_2 += 0x4C;
                            phi_ctr_4 = temp_ctr_4;
                            if (temp_ctr_4 == 0) {
                                goto block_28;
                            }
                            goto loop_25;
                        }
                    } else {
block_28:
                        phi_f0 = lbl_11_rodata_1520;
                    }
                }
            }
        }
    }
    temp_r3_5 = (s16) phi_f0;
    phi_r3 = temp_r3_5;
    if (temp_r3_5 <= 0) {
        phi_r3 = 1;
    }
    return phi_r3;
}
