#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802A2B60;

u32 fn_80115C20(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4) {
    s16 temp_r3_2;
    s16 temp_r3_4;
    s32 temp_ctr;
    s32 temp_r3;
    s32 temp_r3_3;
    s32 temp_r7;
    s32 temp_r7_2;
    void *temp_r5;
    void *temp_r5_2;
    M2C_UNK *phi_r4;
    s32 phi_r7;
    s32 phi_r7_2;
    s32 phi_ctr;
    u32 phi_r3;

    phi_r4 = &lbl_802A2B60;
    phi_ctr = 2;
    phi_r3 = (u32) &lbl_802A2B60;
    do {
        temp_r5 = phi_r4 + 0x34;
        if ((s16) M2C_FIELD(phi_r4, s16 *, 0x38) > 0) {
            temp_r3 = M2C_FIELD(temp_r5, s32 *, 8);
            phi_r3 = (u32) temp_r3;
            phi_r3 = (u32) temp_r3;
            if (temp_r3 > 0) {
                M2C_FIELD(temp_r5, s32 *, 8) = (s32) (temp_r3 - 1);
            } else {
                temp_r7 = (u8) M2C_FIELD(phi_r4, s32 *, 0x34) - M2C_FIELD(temp_r5, s16 *, 6);
                phi_r7 = temp_r7;
                if ((temp_r7 <= 0) != 0) {
                    M2C_FIELD(temp_r5, s16 *, 4) = 0;
                    phi_r7 = 0;
                }
                M2C_FIELD(phi_r4, s32 *, 0x34) = (s32) ((phi_r7 & ~0xFFFFFF00) | (M2C_FIELD(phi_r4, s32 *, 0x34) & 0xFFFFFF00));
                temp_r3_2 = M2C_FIELD(temp_r5, s16 *, 4);
                M2C_FIELD(temp_r5, s16 *, 4) = (s16) (temp_r3_2 - 1);
                phi_r3 = (u32) temp_r3_2;
                phi_r3 = (u32) temp_r3_2;
            }
        }
        temp_r5_2 = phi_r4 + 0x7C;
        if ((s16) M2C_FIELD(phi_r4, s16 *, 0x80) > 0) {
            temp_r3_3 = M2C_FIELD(temp_r5_2, s32 *, 8);
            phi_r3 = (u32) temp_r3_3;
            phi_r3 = (u32) temp_r3_3;
            if ((temp_r3_3 > 0) != 0) {
                M2C_FIELD(temp_r5_2, s32 *, 8) = (s32) (temp_r3_3 - 1);
            } else {
                temp_r7_2 = (u8) M2C_FIELD(phi_r4, s32 *, 0x7C) - M2C_FIELD(temp_r5_2, s16 *, 6);
                *((s32 *) &phi_r7_2) = temp_r7_2;
                if (temp_r7_2 <= 0) {
                    M2C_FIELD(temp_r5_2, s16 *, 4) = 0;
                    phi_r7_2 = 0;
                }
                M2C_FIELD(phi_r4, s32 *, 0x7C) = (s32) ((phi_r7_2 & ~0xFFFFFF00) | (M2C_FIELD(phi_r4, s32 *, 0x7C) & 0xFFFFFF00));
                temp_r3_4 = M2C_FIELD(temp_r5_2, s16 *, 4);
                M2C_FIELD(temp_r5_2, s16 *, 4) = (s16) (temp_r3_4 - 1);
                phi_r3 = (u32) temp_r3_4;
                phi_r3 = (u32) temp_r3_4;
            }
        }
        temp_ctr = phi_ctr - 1;
        phi_r4 = phi_r4 + 0x48 + 0x48;
        phi_ctr = temp_ctr;
    } while (temp_ctr != 0);
    return phi_r3;
}
