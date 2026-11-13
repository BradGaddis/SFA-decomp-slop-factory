#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80328460;
extern s32 lbl_80386B30;

u32 fn_8018DC98(u32 arg0, u32 arg1) {
    s32 temp_r29_2;
    s32 temp_r30;
    u16 temp_r0;
    u16 temp_r0_2;
    void *temp_r29;
    void *temp_r30_2;
    void *temp_r3;
    void *temp_r3_2;
    void *temp_r3_3;
    void *temp_r3_4;
    void *temp_r3_5;
    void *temp_r3_6;
    void *temp_r3_7;
    void *temp_r3_8;
    void *temp_r3_9;
    s32 phi_r29;
    M2C_UNK *phi_r30;

    if ((s32) arg0 == -1) {
        phi_r29 = 0;
        phi_r30 = &lbl_80328460;
loop_21:
        if (phi_r29 < (s32) lbl_80386B30) {
            if (((s32) arg1 != 0) && ((temp_r0 = M2C_FIELD(phi_r30, u16 *, 0x10), ((temp_r0 == 3) != 0)) || (temp_r0 == 2) || (temp_r0 == 1))) {
                temp_r3 = M2C_FIELD(phi_r30, void **, 0x4C);
                if (temp_r3 != NULL) {
                    fn_801488D8(temp_r3, 0);
                }
                temp_r3_2 = M2C_FIELD(phi_r30, void **, 0x50);
                if (temp_r3_2 != NULL) {
                    fn_801488D8(temp_r3_2, 0);
                }
                M2C_FIELD(phi_r30, u16 *, 0x10) = 4U;
            } else if (((s32) !arg1) && ((u16) M2C_FIELD(phi_r30, u16 *, 0x10) == 4)) {
                if ((s32) M2C_FIELD(phi_r30, s32 *, 0xE8) == 1) {
                    temp_r3_3 = M2C_FIELD(phi_r30, void **, 0x4C);
                    if (temp_r3_3 != NULL) {
                        fn_801488D8(temp_r3_3, 1);
                    }
                    temp_r3_4 = M2C_FIELD(phi_r30, void **, 0x50);
                    if (temp_r3_4 != NULL) {
                        fn_801488D8(temp_r3_4, 1);
                    }
                    M2C_FIELD(phi_r30, u16 *, 0x10) = 3U;
                } else {
                    M2C_FIELD(phi_r30, u16 *, 0x10) = 1U;
                }
            }
            phi_r29 += 1;
            phi_r30 += 0x114;
            goto loop_21;
        }
    } else if (((s32) arg1 != 0) && ((temp_r30 = arg0 * 0x114, temp_r29 = (u8 *)&temp_r30 + lbl_80328460, temp_r0_2 = M2C_FIELD(temp_r29, u16 *, 0x10), ((temp_r0_2 == 3) != 0)) || (temp_r0_2 == 2) || (temp_r0_2 == 1))) {
        temp_r3_5 = M2C_FIELD(((u8 *)&lbl_80328460 + temp_r30), void **, 0x4C);
        if (temp_r3_5 != NULL) {
            fn_801488D8(temp_r3_5, 0);
        }
        temp_r3_6 = M2C_FIELD(((u8 *)&lbl_80328460 + temp_r30), void **, 0x50);
        if (temp_r3_6 != NULL) {
            fn_801488D8(temp_r3_6, 0);
        }
        M2C_FIELD(temp_r29, u16 *, 0x10) = 4U;
    } else if ((s32) arg1 == 0) {
        temp_r29_2 = arg0 * 0x114;
        temp_r30_2 = (u8 *)&lbl_80328460 + temp_r29_2;
        if ((u16) M2C_FIELD(temp_r30_2, u16 *, 0x10) == 4) {
            temp_r3_7 = (u8 *)&lbl_80328460 + temp_r29_2;
            if ((s32) M2C_FIELD(temp_r3_7, s32 *, 0xE8) == 1) {
                temp_r3_8 = M2C_FIELD(temp_r3_7, void **, 0x4C);
                if (temp_r3_8 != NULL) {
                    fn_801488D8(temp_r3_8, 1);
                }
                temp_r3_9 = M2C_FIELD(((u8 *)&lbl_80328460 + temp_r29_2), void **, 0x50);
                if (temp_r3_9 != NULL) {
                    fn_801488D8(temp_r3_9, 1);
                }
                M2C_FIELD(temp_r30_2, u16 *, 0x10) = 3U;
            } else {
                M2C_FIELD(temp_r30_2, u16 *, 0x10) = 1U;
            }
        }
    }
    return 0U;
}
