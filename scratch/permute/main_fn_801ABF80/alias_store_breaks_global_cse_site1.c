#include "types.h"

__declspec(section ".data") extern s32 lbl_803636B0;
__declspec(section ".data") extern M2C_UNK lbl_803636B4;

u32 fn_801ABF80(u32 arg0) {
    M2C_UNK sp8;
    s32 temp_r0;
    s32 temp_r31;
    s32 temp_r3_3;
    s32 temp_r4;
    s32 temp_r5_2;
    s32 temp_r9;
    void **temp_r3;
    void **temp_r3_2;
    void *temp_r5;
    void *temp_r6;
    void *temp_r7;
    void *temp_r7_2;
    s32 phi_r9;
    s32 phi_r31;
    s32 phi_r28;
    u8 *phi_r29;
    u32 phi_r3;

    u32 saved_reg_r31;
    temp_r9 = M2C_FIELD(arg0, s32 *, 4);
    temp_r5 = (void *) (arg0 + ((s8) M2C_FIELD(arg0, u8 *, 3) * 4));
    temp_r7 = M2C_FIELD(temp_r5, void **, 4);
    phi_r9 = temp_r9;
    *((s32 *) &phi_r31) = saved_reg_r31;
    phi_r3 = arg0;
    if (temp_r7 != NULL) {
        temp_r4 = lbl_803636B0 + 1;
        temp_r0 = lbl_803636B0 * 4;
        temp_r5_2 = M2C_FIELD(temp_r7, s32 *, 0x1B2) - M2C_FIELD(temp_r5, s32 *, 0x14);
        lbl_803636B0 = temp_r4;
        *((u8 *)&lbl_803636B4 + temp_r0) = temp_r5_2;
        phi_r3 = (u32) &lbl_803636B4;
        if (temp_r4 == 0x20) {
            lbl_803636B0 = 0;
        }
        if ((temp_r5_2 < 0) || (temp_r5_2 > (s32) M2C_FIELD(arg0, s32 *, 0x20))) {
loop_5:
            goto loop_5;
        }
        if (temp_r9 == -1) {
            if (temp_r5_2 == 0) {
                phi_r31 = 0;
            } else {
                M2C_FIELD(arg0, s32 *, 4) = 0;
                phi_r9 = 0;
            }
        }
        if (phi_r9 != -1) {
            if (temp_r5_2 > phi_r9) {
                phi_r31 = temp_r5_2 - phi_r9;
            } else {
                phi_r31 = 0x1000 - (phi_r9 - temp_r5_2);
            }
        }
        temp_r31 = (phi_r31 / 2048) << 0xB;
        if (temp_r31 > 0) {
            phi_r28 = 0;
            phi_r29 = (void *) arg0;
loop_17:
            if (phi_r28 < (s8) M2C_FIELD(arg0, u8 *, 3)) {
                temp_r3 = M2C_FIELD(phi_r29, void ***, 0x38);
                temp_r7_2 = *temp_r3;
                M2C_FIELD(temp_r7_2, M2C_UNK (**)(void **, M2C_UNK, s32, M2C_UNK *, void *), 0x18)(temp_r3, 1, temp_r31 * 2, &sp8, temp_r7_2);
                temp_r3_2 = M2C_FIELD(phi_r29, void ***, 0x38);
                temp_r6 = *temp_r3_2;
                M2C_FIELD(temp_r6, M2C_UNK (**)(void **, M2C_UNK, M2C_UNK *, void *), 0x20)(temp_r3_2, 0, &sp8, temp_r6);
                phi_r28 += 1;
                phi_r29 += 4;
                goto loop_17;
            }
            M2C_FIELD(arg0, s32 *, 4) = (s32) (M2C_FIELD(arg0, s32 *, 4) + temp_r31);
            temp_r3_3 = M2C_FIELD(arg0, s32 *, 4);
            phi_r3 = (u32) temp_r3_3;
            if (temp_r3_3 >= 0x1000) {
                M2C_FIELD(arg0, s32 *, 4) = (s32) (temp_r3_3 - 0x1000);
            }
        }
        /* Duplicate return node #20. Try simplifying control flow for better match */
        return phi_r3;
    }
    return phi_r3;
}
