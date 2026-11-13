#include "types.h"

extern void *lbl_6_bss_260;
__declspec(section ".data") extern M2C_UNK lbl_6_data_5DC;
__declspec(section ".data") extern f32 lbl_6_rodata_510;
__declspec(section ".data") extern f32 lbl_6_rodata_514;
__declspec(section ".data") extern f32 lbl_6_rodata_57C;
__declspec(section ".data") extern f32 lbl_6_rodata_738;
extern M2C_UNK lbl_8029E460;

void fn_6_AD04(s32 arg0, s32 arg1, f32 farg0) {
    f32 temp_f28;
    f32 temp_f28_2;
    f32 temp_f28_3;
    f32 temp_f28_4;
    s32 temp_r27;
    s32 temp_r28;
    s32 temp_r29;
    s32 temp_r31;
    s32 temp_r31_2;
    s32 temp_r31_3;
    s32 temp_r31_4;
    u32 temp_r0_2;
    u32 temp_r0_3;
    u32 temp_r0_4;
    u32 temp_r0_5;
    u32 temp_r0_6;
    u32 temp_r0_7;
    u32 temp_r3;
    u32 temp_r3_2;
    u32 temp_r3_3;
    u32 temp_r3_4;
    u32 temp_r3_5;
    u32 temp_r3_6;
    u32 temp_r3_7;
    u32 temp_r3_8;
    u32 temp_r4;
    u32 temp_r4_2;
    u32 temp_r4_3;
    u32 temp_r5;
    u32 temp_r6;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 temp_ret_3;
    u32 temp_ret_4;
    u8 temp_r0;
    s32 phi_r27;
    s32 phi_r22;
    s32 phi_r4;
    s32 phi_r31;
    s32 phi_r22_2;
    s32 phi_r4_2;
    s32 phi_r31_2;
    f32 phi_f29;
    s32 phi_r4_3;
    s32 phi_r31_3;
    s32 phi_r22_4;
    s32 phi_r4_4;
    s32 phi_r31_4;
    s32 phi_r31_5;
    u32 phi_r30;
    f32 phi_f28;
    s32 phi_r22_3;

    u32 saved_reg_f28;
    u32 saved_reg_r31;
    temp_r0 = M2C_FIELD(lbl_6_bss_260, u8 *, 0x50);
    phi_r31_5 = saved_reg_r31;
    phi_f28 = saved_reg_f28;
    phi_f29 = farg0;
    if ((temp_r0 == 0x40) || (temp_r0 == 0x41)) {
        phi_f29 = farg0 * lbl_6_rodata_57C;
    }
    temp_r0_2 = arg0 + 7;
    temp_r4 = arg0 + 9;
    temp_r6 = temp_r0_2 >> 0x1FU;
    temp_r4_2 = temp_r4 >> 0x1FU;
    temp_r5 = (temp_r0_2 << 0x1D) - temp_r6;
    temp_r0_3 = (temp_r4 << 0x1D) - temp_r4_2;
    temp_r29 = ((temp_r5 << 3) | (temp_r5 >> 0x1DU)) + temp_r6;
    temp_r28 = ((temp_r0_3 << 3) | (temp_r0_3 >> 0x1DU)) + temp_r4_2;
    phi_r27 = 0;
    phi_r4 = (s32) temp_r4_2;
    phi_r4_2 = (s32) temp_r4_2;
    phi_r4_3 = (s32) temp_r4_2;
    phi_r4_4 = (s32) temp_r4_2;
    phi_r30 = arg1 - 0x9A;
    do {
        if (phi_r27 != 2) {
            if (phi_r27 < 2) {
                if (phi_r27 != 0) {
                    if (phi_r27 < 0) {

                    } else {
                        if (arg1 < 0) {
                            temp_f28 = phi_f29 * (lbl_6_rodata_510 + ((f32) arg1 / lbl_6_rodata_738));
                            phi_r4 = (s32) &lbl_6_rodata_510;
                            phi_f28 = temp_f28;
                            phi_f28 = temp_f28;
                        } else {
                            phi_f28 = phi_f29;
                            phi_f28 = phi_f29;
                        }
                        phi_r22 = temp_r29;
                        phi_r31 = 0;
loop_25:
                        if ((s8) M2C_FIELD((&lbl_8029E460 + phi_r22), u8 *, 0xBA) == 0) {
block_24:
                            temp_r3 = 7 + phi_r22;
                            temp_r3_2 = temp_r3 >> 0x1FU;
                            temp_r0_4 = (temp_r3 << 0x1D) - temp_r3_2;
                            phi_r22 = ((temp_r0_4 << 3) | (temp_r0_4 >> 0x1DU)) + temp_r3_2;
                            goto loop_25;
                        }
                        temp_ret = fn_801F6038(-1, phi_r4);
                        temp_r31 = phi_r31 + 1;
                        phi_r4 = (s32) (u32) (u64) temp_ret;
                        phi_r31 = temp_r31;
                        if (temp_r31 < temp_ret) {
                            goto block_24;
                        }
                        phi_r31_5 = phi_r22;
                        phi_r31_5 = phi_r22;
                    }
                } else {
                    if (arg1 > 0) {
                        temp_f28_2 = (phi_f29 * (f32) arg1) / lbl_6_rodata_738;
                        phi_f28 = temp_f28_2;
                        phi_f28 = temp_f28_2;
                    } else {
                        phi_f28 = lbl_6_rodata_514;
                        phi_f28 = lbl_6_rodata_514;
                    }
                    phi_r22_2 = temp_r29;
                    phi_r31_2 = 0;
loop_17:
                    if ((s8) M2C_FIELD((&lbl_8029E460 + phi_r22_2), u8 *, 0xBA) == 0) {
block_16:
                        temp_r3_3 = phi_r22_2 + 7;
                        temp_r3_4 = temp_r3_3 >> 0x1FU;
                        temp_r0_5 = (temp_r3_3 << 0x1D) - temp_r3_4;
                        phi_r22_2 = ((temp_r0_5 << 3) | (temp_r0_5 >> 0x1DU)) + temp_r3_4;
                        goto loop_17;
                    }
                    temp_ret_2 = fn_801F6038(-2, phi_r4_2);
                    temp_r31_2 = phi_r31_2 + 1;
                    phi_r4_2 = (s32) (u32) (u64) temp_ret_2;
                    phi_r31_2 = temp_r31_2;
                    if (temp_r31_2 < temp_ret_2) {
                        goto block_16;
                    }
                    phi_r31_5 = phi_r22_2;
                    phi_r31_5 = phi_r22_2;
                }
            } else if (phi_r27 != 4) {
                if (phi_r27 < 4) {
                    if (arg1 > 0) {
                        temp_f28_3 = phi_f29 * (lbl_6_rodata_510 - ((f32) arg1 / lbl_6_rodata_738));
                        phi_r4_3 = (s32) &lbl_6_rodata_510;
                        phi_f28 = temp_f28_3;
                        phi_f28 = temp_f28_3;
                    } else {
                        phi_f28 = phi_f29;
                        phi_f28 = phi_f29;
                    }
                    phi_r22_3 = temp_r28;
                    phi_r31_3 = 0;
loop_34:
                    if ((s8) M2C_FIELD((&lbl_8029E460 + phi_r22_3), u8 *, 0xBA) == 0) {
block_33:
                        temp_r3_5 = phi_r22_3 + 9;
                        temp_r3_6 = temp_r3_5 >> 0x1FU;
                        temp_r0_6 = (temp_r3_5 << 0x1D) - temp_r3_6;
                        phi_r22_3 = ((temp_r0_6 << 3) | (temp_r0_6 >> 0x1DU)) + temp_r3_6;
                        goto loop_34;
                    }
                    temp_ret_3 = fn_801F6038(1, phi_r4_3);
                    temp_r31_3 = phi_r31_3 + 1;
                    phi_r4_3 = (s32) (u32) (u64) temp_ret_3;
                    phi_r31_3 = temp_r31_3;
                    if (temp_r31_3 < temp_ret_3) {
                        goto block_33;
                    }
                    phi_r31_5 = phi_r22_3;
                    phi_r31_5 = phi_r22_3;
                }
            } else {
                if (arg1 < 0) {
                    temp_f28_4 = phi_f29 * (-(f32) arg1 / lbl_6_rodata_738);
                    phi_f28 = temp_f28_4;
                    phi_f28 = temp_f28_4;
                } else {
                    phi_f28 = lbl_6_rodata_514;
                    phi_f28 = lbl_6_rodata_514;
                }
                phi_r22_4 = temp_r28;
                phi_r31_4 = 0;
loop_42:
                if ((s8) M2C_FIELD((&lbl_8029E460 + phi_r22_4), u8 *, 0xBA) == 0) {
block_41:
                    temp_r3_7 = phi_r22_4 + 9;
                    temp_r3_8 = temp_r3_7 >> 0x1FU;
                    temp_r0_7 = (temp_r3_7 << 0x1D) - temp_r3_8;
                    phi_r22_4 = ((temp_r0_7 << 3) | (temp_r0_7 >> 0x1DU)) + temp_r3_8;
                    goto loop_42;
                }
                /* add `extern f32 fn_801F6038(s32);` at file scope if retail shows a bare `bl` with no conversion */
                temp_ret_4 = fn_801F6038(2, phi_r4_4);
                temp_r31_4 = phi_r31_4 + 1;
                phi_r4_4 = (s32) (u32) (u64) temp_ret_4;
                phi_r31_4 = temp_r31_4;
                if (temp_r31_4 < temp_ret_4) {
                    goto block_41;
                }
                phi_r31_5 = phi_r22_4;
                phi_r31_5 = phi_r22_4;
            }
        } else {
            phi_r31_5 = arg0;
            phi_r31_5 = arg0;
            phi_f28 = phi_f29;
            phi_f28 = phi_f29;
        }
        temp_r4_3 = (u32) (u64) fn_800A1160(M2C_FIELD(((u8 *)&lbl_6_data_5DC + (phi_r31_5 * 0xC)), u32 *, 4), phi_r30, 0x60U, ((s32)0), ((s32)0), phi_f28, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        temp_r27 = phi_r27 + 1;
        phi_r27 = temp_r27;
        phi_r4 = (s32) temp_r4_3;
        phi_r4_2 = (s32) temp_r4_3;
        phi_r4_3 = (s32) temp_r4_3;
        phi_r4_4 = (s32) temp_r4_3;
        phi_r30 += 0xC2;
    } while (temp_r27 < 5);
}
