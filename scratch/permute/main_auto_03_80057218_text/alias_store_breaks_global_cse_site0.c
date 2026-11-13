#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802A2D20;
extern u8 *lbl_80385D68;

void fn_80057218(void *arg0, void **arg1) {
    u8 temp_r0;
    void *temp_r4;
    void *temp_r4_2;
    u32 phi_r5;

    temp_r4 = *arg1;
    if (temp_r4 != NULL) {
        temp_r0 = M2C_FIELD(temp_r4, u8 *, 4);
        phi_r5 = 0U;
        if ((s32) temp_r0 != 5) {
            if (((s32) temp_r0 >= 5) && ((s32) temp_r0 < 8)) {
                temp_r4_2 = M2C_FIELD(temp_r4, void **, 0xF0);
                if ((temp_r4_2 != NULL) && ((s8) M2C_FIELD(temp_r4_2, u8 *, 0x1FB) == 0)) {
                    phi_r5 = 1U;
                }
            }
        } else if ((s8) M2C_FIELD(temp_r4, u8 *, 0x1FB) == 0) {
            phi_r5 = 1U;
        }
        if (phi_r5 != 0U) {
            M2C_FIELD(&lbl_802A2D20, u8 *, 0x21) = (u8) M2C_FIELD(arg0, u8 *, 0x2B0);
            M2C_FIELD(&lbl_802A2D20, u8 *, 0x20) = (u8) (M2C_FIELD(&lbl_802A2D20, u8 *, 0x20) + 1);
        }
    }
}

s32 fn_8005729C(void) {
    return 0;
}

u32 fn_800572A4(u32 arg0) {
    s32 temp_ctr;
    s32 temp_ctr_2;
    s32 temp_r6;
    void *temp_r3;
    u8 *phi_r4;
    s32 phi_ctr;
    u8 *phi_r4_2;
    s32 phi_r6;
    s32 phi_ctr_2;

    if ((void *) lbl_80385D68 != NULL) {
        *((s32 *) &phi_r4) = lbl_80385D68;
        phi_ctr = 2;
loop_2:
        if (((u32) M2C_FIELD(phi_r4, u32 *, 0x38) != arg0) && ((u32) M2C_FIELD(phi_r4, u32 *, 0x3C) != arg0) && ((u32) M2C_FIELD(phi_r4, u32 *, 0x40) != arg0) && ((u32) M2C_FIELD(phi_r4, u32 *, 0x44) != arg0) && ((u32) M2C_FIELD(phi_r4, u32 *, 0x48) != arg0) && ((u32) M2C_FIELD(phi_r4, u32 *, 0x4C) != arg0) && ((u32) M2C_FIELD(phi_r4, u32 *, 0x50) != arg0) && ((u32) M2C_FIELD(phi_r4, u32 *, 0x54) != arg0)) {
            temp_ctr = phi_ctr - 1;
            phi_r4 += 0x20;
            phi_ctr = temp_ctr;
            if (temp_ctr == 0) {
                phi_r4_2 = lbl_80385D68;
                phi_r6 = 0;
                phi_ctr_2 = 0x10;
loop_12:
                if ((u32) M2C_FIELD(phi_r4_2, u32 *, 0x38) == 0U) {
                    temp_r6 = phi_r6 * 4;
                    M2C_FIELD((lbl_80385D68 + temp_r6), u32 *, 0x38) = arg0;
                    temp_r3 = lbl_80385D68 + temp_r6;
                    M2C_FIELD(temp_r3, u8 ***, 0x78) = (unsigned char **) ((s32) M2C_FIELD(arg0, M2C_UNK *, 0));
                    return (u32) temp_r3;
                }
                temp_ctr_2 = phi_ctr_2 - 1;
                phi_r4_2 += 4;
                phi_r6 += 1;
                phi_ctr_2 = temp_ctr_2;
                if (temp_ctr_2 == 0) {
                    return arg0;
                }
                goto loop_12;
            }
            goto loop_2;
        }
        /* Duplicate return node #17. Try simplifying control flow for better match */
        return arg0;
    }
    return arg0;
}
