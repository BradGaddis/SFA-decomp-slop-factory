#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern s32 fn_11_3D8E0();                                  /* extern */
__declspec(section ".data") extern f32 lbl_11_rodata_1520;

f32 fn_11_38D38(u32 arg0, s32 arg1) {
    s32 temp_ctr;
    s32 temp_ctr_2;
    s32 temp_ctr_3;
    s32 temp_ctr_4;
    s32 temp_r30;
    s32 temp_r3_2;
    s32 temp_r3_4;
    s32 temp_r4;
    s32 temp_r4_2;
    void *temp_r3;
    void *temp_r3_3;
    u8 *temp_r7;
    u8 *temp_r7_2;
    s32 *phi_r5;
    s32 phi_ctr;
    s32 *phi_r6;
    s32 phi_ctr_2;
    s32 *phi_r5_2;
    s32 phi_ctr_3;
    s32 phi_ctr_4;
    s32 *phi_r6_2;

    if (arg0 != 0U) {
        temp_r30 = fn_11_3D8E0();
        temp_r3 = (void *) (fn_80126D5C());
        if (temp_r3 == NULL) {
            return lbl_11_rodata_1520;
        }
        temp_r7 = M2C_FIELD(temp_r3, void **, 0x240);
        if (temp_r7 == NULL) {
            return lbl_11_rodata_1520;
        }
        if (arg1 >= 0x18) {
            return lbl_11_rodata_1520;
        }
        temp_r4 = M2C_FIELD(temp_r7, s32 *, 0x14);
        temp_r3_2 = M2C_FIELD(temp_r7, s32 *, 0x10);
        phi_r5 = (int *) (temp_r7 + M2C_FIELD(temp_r7, s32 *, 8));
        phi_ctr = temp_r4;
        phi_r6 = (int *) (temp_r7 + M2C_FIELD(temp_r7, s32 *, 4));
        if ((temp_r4 > 0) != 0) {
loop_8:
            if ((s32) *phi_r5 == temp_r30) {
                return M2C_FIELD((phi_r5 + (arg1 * 4)), f32 *, 0xC);
            }
            temp_ctr = phi_ctr - 1;
            phi_r5 += 0x6C;
            phi_ctr = temp_ctr;
            if (temp_ctr == 0) {
                goto block_11;
            }
            goto loop_8;
        }
block_11:
        if ((arg1 < 0x10) != 0) {
            phi_ctr_2 = temp_r3_2;
            if (temp_r3_2 > 0) {
loop_13:
                if ((s32) *phi_r6 == temp_r30) {
                    return M2C_FIELD((phi_r6 + (arg1 * 4)), f32 *, 0xC);
                }
                temp_ctr_2 = phi_ctr_2 - 1;
                phi_r6 += 0x4C;
                phi_ctr_2 = temp_ctr_2;
                if (temp_ctr_2 == 0) {
                    }
                goto loop_13;
            }
        }
block_16:
        return lbl_11_rodata_1520;
    }
    temp_r3_3 = (void *) (fn_80126D5C());
    if (temp_r3_3 == NULL) {
        return lbl_11_rodata_1520;
    }
    temp_r7_2 = M2C_FIELD(temp_r3_3, void **, 0x240);
    if (temp_r7_2 == NULL) {
        return lbl_11_rodata_1520;
    }
    if (arg1 >= 0x18) {
        return lbl_11_rodata_1520;
    }
    temp_r4_2 = M2C_FIELD(temp_r7_2, s32 *, 0x14);
    temp_r3_4 = M2C_FIELD(temp_r7_2, s32 *, 0x10);
    phi_r5_2 = (int *) (temp_r7_2 + M2C_FIELD(temp_r7_2, s32 *, 8));
    phi_ctr_3 = temp_r4_2;
    phi_r6_2 = (int *) (temp_r7_2 + M2C_FIELD(temp_r7_2, s32 *, 4));
    if (temp_r4_2 > 0) {
loop_24:
        if ((s32) *phi_r5_2 == 0x2A) {
            return M2C_FIELD((phi_r5_2 + (arg1 * 4)), f32 *, 0xC);
        }
        temp_ctr_3 = phi_ctr_3 - 1;
        phi_r5_2 += 0x6C;
        phi_ctr_3 = temp_ctr_3;
        if (temp_ctr_3 == 0) {
            goto block_27;
        }
        goto loop_24;
    }
block_27:
    if (arg1 < 0x10) {
        phi_ctr_4 = temp_r3_4;
        if (temp_r3_4 > 0) {
loop_29:
            if ((s32) *phi_r6_2 == 0x2A) {
                return M2C_FIELD((phi_r6_2 + (arg1 * 4)), f32 *, 0xC);
            }
            temp_ctr_4 = phi_ctr_4 - 1;
            phi_r6_2 += 0x4C;
            phi_ctr_4 = temp_ctr_4;
            if (temp_ctr_4 == 0) {
                goto block_32;
            }
            goto loop_29;
        }
    }
block_32:
    return lbl_11_rodata_1520;
}
