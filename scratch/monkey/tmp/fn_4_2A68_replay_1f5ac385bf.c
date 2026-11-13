#include "types.h"

extern M2C_UNK memset();        /* extern */
__declspec(section ".data") extern f32 lbl_4_rodata_118;
__declspec(section ".data") extern f32 lbl_4_rodata_120;
extern f32 lbl_80385B08;

void fn_4_2A68(u8 *arg0) {
    s32 *sp8[];
    s32 *temp_r4;
    s32 temp_ctr;
    s32 temp_ctr_2;
    s32 temp_r28;
    s32 temp_r29;
    u16 temp_r25;
    u32 *temp_r3;
    void *temp_r5;
    s32 phi_r31;
    s32 *phi_r26;
    s32 *(*phi_r29)[];
    s32 phi_r28;
    u8 *phi_r31_2;
    u32 *phi_r3;
    s32 phi_r28_2;
    s32 *(*phi_r3_2)[];
    s32 phi_r4;
    s32 phi_ctr;
    u32 *phi_r25;
    s32 phi_r29_2;
    s32 phi_r6;
    s32 *(*phi_r30)[];
    s32 phi_r7;
    u8 *phi_r3_3;
    s32 phi_r8;
    s32 phi_ctr_2;

    memset(sp8, 0, 0x30);
    temp_r25 = M2C_FIELD(arg0, u16 *, 8);
    phi_r31 = 0;
    phi_r26 = M2C_FIELD(arg0, void **, 0x18);
    phi_r29 = sp8;
    phi_r28 = 0;
    phi_r28_2 = 0;
    phi_r30 = sp8;
loop_5:
    if (phi_r31 < (s32) temp_r25) {
        if (!(M2C_FIELD(phi_r26, u8 *, 5) & 0x10) || (fn_8003AE70(phi_r26) == 0) || (temp_r28 = phi_r28 + 1, phi_r29[0][0] = phi_r26, phi_r29 += 4, phi_r28 = temp_r28, phi_r28_2 = temp_r28, phi_r28_2 = temp_r28, ((temp_r28 < 0xC) != 0))) {
            fn_8003C9F8(phi_r26);
            phi_r31 += 1;
            phi_r26 = M2C_ERROR(/* Read from unset register $r3 */);
            goto loop_5;
        }
    }
    phi_r31_2 = arg0;
    phi_r29_2 = 0;
    do {
        temp_r3 = M2C_FIELD(phi_r31_2, u32 **, 0x38);
        phi_r3 = temp_r3;
        if ((temp_r3 != NULL) && ((u32) *temp_r3 == (u32) M2C_FIELD(phi_r31_2, u32 *, 0x3C))) {

        } else {
            phi_r3 = NULL;
        }
        phi_r25 = phi_r3;
        if (phi_r3 != NULL) {
            if (fn_8003AE70(phi_r3) != 0) {
                phi_r3_2 = sp8;
                phi_r4 = 0;
                phi_ctr = phi_r28_2;
                if (phi_r28_2 > 0) {
loop_14:
                    if ((u32) phi_r3_2[0][0] == phi_r3) {
                        (*sp8)[phi_r4] = NULL;
                    } else {
                        temp_ctr = phi_ctr - 1;
                        phi_r3_2 += 4;
                        phi_r4 += 1;
                        phi_ctr = temp_ctr;
                        if (temp_ctr != 0) {
                            goto loop_14;
                        }
                    }
                }
                M2C_FIELD(phi_r31_2, f32 *, 0x40) = (f32) (M2C_FIELD(phi_r31_2, f32 *, 0x40) - lbl_80385B08);
                M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
                if (M2C_FIELD(phi_r31_2, f32 *, 0x40) == lbl_4_rodata_118) {
                    M2C_FIELD(phi_r3, s8 *, 0xF9) = 1;
                    phi_r25 = NULL;
                }
            } else {
                phi_r25 = NULL;
            }
        }
        if (phi_r25 == NULL) {
            M2C_FIELD(phi_r31_2, u32 **, 0x38) = NULL;
        }
        temp_r29 = phi_r29_2 + 1;
        phi_r31_2 += 0xC;
        phi_r29_2 = temp_r29;
    } while (temp_r29 < 8);
    phi_r6 = 0;
    phi_r7 = 0;
loop_33:
    if (phi_r6 < phi_r28_2) {
        temp_r4 = phi_r30[0][0];
        if (temp_r4 != NULL) {
            phi_r3_3 = arg0 + (phi_r7 * 0xC);
            phi_r8 = phi_r7;
            phi_ctr_2 = 8 - phi_r7;
            if (phi_r7 < 8) {
loop_27:
                if ((u32) M2C_FIELD(phi_r3_3, u32 *, 0x38) == 0U) {
                    temp_r5 = arg0 + (phi_r8 * 0xC);
                    M2C_FIELD(temp_r5, s32 **, 0x38) = temp_r4;
                    if (temp_r4 != NULL) {
                        M2C_FIELD(temp_r5, s32 *, 0x3C) = (s32) *temp_r4;
                    }
                    M2C_FIELD(temp_r5, f32 *, 0x40) = (f32) lbl_4_rodata_120;
                    phi_r7 = phi_r8 + 1;
                } else {
                    temp_ctr_2 = phi_ctr_2 - 1;
                    phi_r3_3 += 0xC;
                    phi_r8 += 1;
                    phi_ctr_2 = temp_ctr_2;
                    if (temp_ctr_2 != 0) {
                        goto loop_27;
                    }
                }
            }
        }
        phi_r6 += 1;
        phi_r30 += 4;
        goto loop_33;
    }
}