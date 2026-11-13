#include "types.h"

extern s32 fn_8013CA64();                       /* extern */
__declspec(section ".data") extern M2C_UNK lbl_802995B0;
__declspec(section ".data") extern M2C_UNK lbl_8029C640;
__declspec(section ".data") extern M2C_UNK lbl_803358E8;
extern s32 lbl_80385AFC;
extern s32 lbl_80385C40;
extern s32 lbl_80385C4C;
extern s32 lbl_80385C50;
extern s32 lbl_80385C54;

u32 fn_8001A24C(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4) {
    s16 temp_r0;
    s32 temp_r0_2;
    s32 temp_r28;
    s32 temp_r30;
    s32 temp_r30_2;
    s32 temp_r31;
    s32 temp_r31_2;
    s32 temp_r3_2;
    s32 temp_r4_3;
    s32 temp_r4_4;
    s32 temp_r7;
    u32 temp_r4;
    u32 temp_r4_2;
    void *temp_r29;
    void *temp_r29_2;
    void *temp_r29_3;
    void *temp_r3;
    s32 phi_r28;
    s32 phi_r30;
    s32 phi_r30_2;
    s32 phi_r30_3;
    s32 phi_r7;
    M2C_UNK *phi_r30_4;
    s32 phi_r31;

    if ((s32) lbl_80385C50 == 0) {
        temp_r31 = lbl_80385C4C;
        temp_r28 = temp_r31 - 1;
        phi_r28 = temp_r28;
        if (temp_r28 < 0) {
            phi_r28 = 0x5F;
        }
        temp_r4 = phi_r28 * 0x44;
        temp_r29 = (u8 *)&lbl_8029C640 + temp_r4;
        if (((s16) M2C_FIELD(temp_r29, s16 *, 0x38) != 2) && ((s16) M2C_FIELD(temp_r29, s16 *, 0x3C) == 1)) {
            phi_r30 = 0;
            if (((s32 (*)(s32)) M2C_FIELD(temp_r29, s32 (**)(s32), 8)) != NULL) {
                fn_80135BAC((u32) &lbl_802995B0, temp_r4);
                temp_r30 = M2C_FIELD(temp_r29, s32 (**)(s32), 8)(phi_r28);
                fn_80135BAC((u32) &lbl_802995B0, (u32) &lbl_802995B0);
                phi_r30 = temp_r30;
            }
            if (!phi_r30) {
                M2C_FIELD(temp_r29, s16 *, 0x3C) = 3;
                M2C_FIELD(temp_r29, s32 *, 0x10) = -1;
                lbl_80385C40 -= 1;
            } else if (phi_r30 < 0) {
                M2C_FIELD(temp_r29, s16 *, 0x3C) = -1;
                M2C_FIELD(temp_r29, s32 *, 0x10) = -1;
                lbl_80385C40 -= 1;
            }
        } else {
            temp_r3 = (u8 *)&lbl_8029C640 + (temp_r31 * 0x44);
            if (((s16) M2C_FIELD(temp_r3, s16 *, 0x38) == 1) || ((s16) M2C_FIELD(temp_r3, s16 *, 0x3C) == 1)) {
                if ((s32) lbl_80385C40 <= 0) {
                    phi_r30_3 = -1;
                } else if ((temp_r31 < 0) || (temp_r31 >= 0x60)) {
                    phi_r30_3 = -2;
                } else {
                    temp_r4_2 = temp_r31 * 0x44;
                    temp_r29_2 = (u8 *)&lbl_8029C640 + temp_r4_2;
                    temp_r0 = M2C_FIELD(temp_r29_2, s16 *, 0x38);
                    if ((temp_r0 != 1) && (temp_r0 != 2)) {
                        phi_r30_2 = 0;
                        phi_r30_3 = 0;
                        if (((s32 (*)(s32)) M2C_FIELD(temp_r29_2, s32 (**)(s32), 8)) != NULL) {
                            fn_80135BAC((u32) &lbl_802995B0, temp_r4_2);
                            temp_r30_2 = M2C_FIELD(temp_r29_2, s32 (**)(s32), 8)(temp_r31);
                            fn_80135BAC((u32) &lbl_802995B0, (u32) &lbl_802995B0);
                            phi_r30_2 = temp_r30_2;
                            phi_r30_3 = temp_r30_2;
                        }
                        if (phi_r30_2 == 0) {
                            M2C_FIELD(temp_r29_2, s16 *, 0x3C) = 3;
                            M2C_FIELD(temp_r29_2, s32 *, 0x10) = -1;
                            lbl_80385C40 -= 1;
                        } else if (phi_r30_2 < 0) {
                            M2C_FIELD(temp_r29_2, s16 *, 0x3C) = -1;
                            M2C_FIELD(temp_r29_2, s32 *, 0x10) = -1;
                            lbl_80385C40 -= 1;
                        }
                    } else {
                        phi_r30_3 = fn_80019F64((u32) temp_r31, temp_r4_2);
                    }
                }
                lbl_80385C54 = phi_r30_3;
                temp_r0_2 = lbl_80385C4C + 1;
                lbl_80385C4C = temp_r0_2;
                if (temp_r0_2 >= 0x60) {
                    lbl_80385C4C = 0;
                }
            }
        }
    } else {
        temp_r7 = lbl_80385C4C - 1;
        phi_r7 = temp_r7;
        if (temp_r7 < 0) {
            phi_r7 = 0x5F;
        }
        temp_r29_3 = (u8 *)&lbl_8029C640 + (phi_r7 * 0x44);
        if ((s16) M2C_FIELD(temp_r29_3, s16 *, 0x3A) != 1) {

        } else {
            fn_80194EF4(M2C_FIELD(temp_r29_3, u32 *, 0x10), M2C_FIELD(temp_r29_3, s32 *, 0) + M2C_FIELD(temp_r29_3, s32 *, 0x1C), M2C_FIELD(temp_r29_3, u32 *, 0x20));
            M2C_FIELD(temp_r29_3, s16 *, 0x3A) = 2;
        }
    }
    phi_r30_4 = &lbl_8029C640;
    phi_r31 = 0;
    do {
        temp_r3_2 = M2C_FIELD(phi_r30_4, s32 *, 0x10);
        if (temp_r3_2 >= 0) {
            M2C_FIELD(phi_r30_4, s32 *, 0x40) = fn_801953FC(temp_r3_2);
            if (fn_801953FC(M2C_FIELD(phi_r30_4, s32 *, 0x10)) != 0) {
                temp_r4_3 = M2C_FIELD(phi_r30_4, s32 *, 0x10);
                M2C_FIELD(phi_r30_4, s32 *, 0x24) = fn_8013CA64((u8 *)&lbl_803358E8 + (temp_r4_3 * 0x5C), temp_r4_3);
            }
            temp_r4_4 = M2C_FIELD(phi_r30_4, s32 *, 0x2C);
            if (temp_r4_4 > 0) {
                M2C_FIELD(phi_r30_4, s32 *, 0x28) = (s32) (M2C_FIELD(phi_r30_4, s32 *, 0x28) + temp_r4_4);
                M2C_FIELD(phi_r30_4, s32 *, 0x2C) = 0;
            }
            M2C_FIELD(phi_r30_4, s32 *, 0x18) = (s32) (M2C_FIELD(phi_r30_4, s32 *, 0x28) + M2C_FIELD(phi_r30_4, s32 *, 0x24));
            M2C_FIELD(phi_r30_4, s32 *, 0x34) = DVDGetCommandBlockStatus((u8 *)&lbl_803358E8 + (M2C_FIELD(phi_r30_4, s32 *, 0x10) * 0x5C));
            M2C_FIELD(phi_r30_4, s32 *, 0x30) = (s32) (M2C_FIELD(phi_r30_4, s32 *, 0x30) + lbl_80385AFC);
        }
        temp_r31_2 = phi_r31 + 1;
        phi_r30_4 += 0x44;
        phi_r31 = temp_r31_2;
    } while (temp_r31_2 < 0x60);
    return (u32) lbl_80385C50;
}
