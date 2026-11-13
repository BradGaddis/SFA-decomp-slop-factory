#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802B2BC0;
extern f32 lbl_80385B08;
extern const f32 lbl_80387918;
extern const f32 lbl_80387934;
extern f32 lbl_8038795C;

u32 fn_80054264(u32 arg0, f32 farg0, f32 farg1) {
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f0_4;
    s16 temp_r0_2;
    s16 temp_r3_3;
    s16 temp_r3_6;
    s16 temp_r3_9;
    s32 temp_r4_2;
    u32 temp_r3;
    u8 temp_r0;
    u8 temp_r3_2;
    u8 temp_r3_4;
    u8 temp_r3_5;
    u8 temp_r3_7;
    u8 temp_r3_8;
    u8 temp_r4;
    u8 temp_r4_3;
    u8 temp_r5_2;
    u8 temp_r5_3;
    void *temp_r5;
    void *temp_r6;
    void *temp_r6_2;
    void *temp_r7;
    f32 phi_f0;
    s8 phi_r3;
    s8 phi_r3_2;
    s8 phi_r3_3;
    u32 phi_r5;
    f32 phi_f0_2;
    s8 phi_r3_4;
    s8 phi_r3_5;
    s8 phi_r3_6;
    u32 phi_r5_2;
    f32 phi_f2;
    f32 phi_f2_2;
    u32 phi_r3_7;

    temp_r0 = M2C_FIELD(arg0, u8 *, 0x39A);
    phi_r3_7 = arg0;
    if (temp_r0 <= 0xDU) {
        phi_r3_7 = (u32) &jumptable_80227B20;
        switch (temp_r0) {                          /* switch 1 */
        case 0:                                     /* switch 1 */
            if ((u8) M2C_FIELD(arg0, u8 *, 0x3A4) != 0) {
                fn_80040D3C(&lbl_802B2BC0, arg0 + 0x3B0);
                temp_r3 = fn_8004363C((u32) M2C_FIELD(arg0, u8 *, 0xE6), 5U, (u32) M2C_FIELD(arg0, u8 *, 0x3A5), 1U, M2C_FIELD(arg0, f32 *, 0x3A8));
                M2C_FIELD(arg0, f32 *, 0x3AC) = (f32) M2C_FIELD(arg0, f32 *, 0x3A8);
                M2C_FIELD(arg0, u8 *, 0x39A) = 0xBU;
                phi_r3_7 = temp_r3;
            } else if (((s16) M2C_FIELD(arg0, s16 *, 0x38C) < (s16) M2C_FIELD(arg0, s16 *, 0x38E)) && (temp_r6 = fn_8010734C(0) + (M2C_FIELD(arg0, s16 *, 0x38C) * 0x48), ((temp_r6 == NULL) == 0)) && (temp_r5 = M2C_FIELD(arg0, void **, 0x2B0), M2C_ERROR(/* unknown instruction: cror eq, gt, eq */), (((M2C_FIELD(temp_r5, f32 *, 0x70) + (f32) M2C_FIELD(temp_r5, s32 *, 0x6C)) == (M2C_FIELD(temp_r6, f32 *, 8) + (f32) M2C_FIELD(temp_r6, s32 *, 0))) != 0))) {
                M2C_FIELD(&lbl_802B2BC0, f32 *, 0) = (f32) M2C_FIELD(temp_r6, f32 *, 0x10);
                M2C_FIELD(&lbl_802B2BC0, f32 *, 4) = (f32) M2C_FIELD(temp_r6, f32 *, 0x14);
                M2C_FIELD(&lbl_802B2BC0, f32 *, 8) = (f32) M2C_FIELD(temp_r6, f32 *, 0x18);
                M2C_FIELD(&lbl_802B2BC0, s32 *, 0xC) = (s32) M2C_FIELD(temp_r6, s32 *, 0x1C);
                M2C_FIELD(&lbl_802B2BC0, s32 *, 0x10) = (s32) M2C_FIELD(temp_r6, s32 *, 0x20);
                M2C_FIELD(&lbl_802B2BC0, f32 *, 0x14) = (f32) M2C_FIELD(temp_r6, f32 *, 0x24);
                M2C_FIELD(&lbl_802B2BC0, f32 *, 0x18) = (f32) M2C_FIELD(temp_r6, f32 *, 0x28);
                M2C_FIELD(&lbl_802B2BC0, f32 *, 0x1C) = (f32) M2C_FIELD(temp_r6, f32 *, 0x2C);
                temp_f0 = M2C_FIELD(temp_r6, f32 *, 0x30);
                M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
                if (lbl_80385B08 == temp_f0) {
                    phi_f0 = lbl_80387934;
                } else {
                    phi_f0 = lbl_80385B08 / temp_f0;
                }
                M2C_FIELD(arg0, f32 *, 0x394) = phi_f0;
                temp_r4 = M2C_FIELD(temp_r6, u8 *, 0x40);
                phi_r3 = 1;
                if ((s8) temp_r4 >= 1) {
                    phi_r3 = (s8) temp_r4;
                }
                if (phi_r3 > 6) {
                    phi_r3_2 = 6;
                } else {
                    phi_r3_2 = 1;
                    if ((s8) temp_r4 >= 1) {
                        phi_r3_2 = (s8) temp_r4;
                    }
                }
                M2C_FIELD(arg0, s8 *, 0x398) = phi_r3_2;
                M2C_FIELD(arg0, u8 *, 0x399) = (u8) M2C_FIELD(temp_r6, u8 *, 0x45);
                M2C_FIELD(arg0, f32 *, 0x39C) = (f32) M2C_FIELD(temp_r6, f32 *, 0x34);
                temp_r5_2 = M2C_FIELD(temp_r6, u8 *, 0x41);
                phi_r3_3 = 1;
                if ((s8) temp_r5_2 >= 1) {
                    phi_r3_3 = (s8) temp_r5_2;
                }
                if (phi_r3_3 > 6) {
                    phi_r5 = 6U;
                } else {
                    phi_r5 = 1U;
                    if ((s8) temp_r5_2 >= 1) {
                        phi_r5 = (u32) (s8) temp_r5_2;
                    }
                }
                fn_8004363C((u32) M2C_FIELD(arg0, u8 *, 0xE6), 5U, phi_r5, 1U, M2C_FIELD(temp_r6, f32 *, 0x34));
                temp_r3_2 = M2C_FIELD(arg0, u8 *, 0x39A);
                M2C_FIELD(arg0, u8 *, 0x39A) = (u8) (temp_r3_2 + 1);
                phi_r3_7 = (u32) temp_r3_2;
            } else {
                temp_r3_3 = M2C_FIELD(arg0, s16 *, 0x384);
                phi_r3_7 = (u32) temp_r3_3;
                if ((s32) M2C_FIELD(arg0, u8 *, 0x39B) != temp_r3_3) {
                    M2C_FIELD(arg0, u8 *, 0x39B) = (u8) temp_r3_3;
                    temp_r0_2 = M2C_FIELD(arg0, s16 *, 0x384);
                    switch (temp_r0_2) {            /* switch 2; irregular */
                    case 0:                         /* switch 2 */
                        phi_r3_7 = fn_8004363C((u32) M2C_FIELD(arg0, u8 *, 0xE6), 0U, 6U, (u32) M2C_FIELD(arg0, u8 *, 0x386), lbl_8038795C);
                        break;
                    case 1:                         /* switch 2 */
                        phi_r3_7 = fn_8004363C((u32) M2C_FIELD(arg0, u8 *, 0xE6), 1U, 1U, (u32) M2C_FIELD(arg0, u8 *, 0x386), lbl_8038795C);
                        break;
                    case 2:                         /* switch 2 */
                        phi_r3_7 = fn_8004363C((u32) M2C_FIELD(arg0, u8 *, 0xE6), 2U, 6U, (u32) M2C_FIELD(arg0, u8 *, 0x386), lbl_8038795C);
                        break;
                    }
                }
            }
            break;
        case 1:                                     /* switch 1 */
            M2C_FIELD(arg0, f32 *, 0x39C) = (f32) (M2C_FIELD(arg0, f32 *, 0x39C) - lbl_80385B08);
            if (M2C_FIELD(arg0, f32 *, 0x39C) < lbl_80387918) {
                temp_r3_4 = M2C_FIELD(arg0, u8 *, 0x39A);
                M2C_FIELD(arg0, u8 *, 0x39A) = (u8) (temp_r3_4 + 1);
                phi_r3_7 = (u32) temp_r3_4;
            }
            break;
        case 2:                                     /* switch 1 */
            temp_r6_2 = M2C_FIELD(arg0, void **, 0x2B0);
            temp_r4_2 = M2C_FIELD(temp_r6_2, s32 *, 0x6C);
            temp_r7 = fn_8010734C(0) + (M2C_FIELD(arg0, s16 *, 0x38C) * 0x48);
            M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
            phi_r3_7 = temp_r4_2 ^ 0x80000000;
            if ((M2C_FIELD(temp_r6_2, f32 *, 0x70) + (f32) temp_r4_2) == (M2C_FIELD(temp_r7, f32 *, 0xC) + (f32) M2C_FIELD(temp_r7, s32 *, 4))) {
                temp_f0_2 = M2C_FIELD(temp_r7, f32 *, 0x38);
                M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
                if (lbl_80385B08 == temp_f0_2) {
                    phi_f0_2 = lbl_80387934;
                } else {
                    phi_f0_2 = lbl_80385B08 / temp_f0_2;
                }
                M2C_FIELD(arg0, f32 *, 0x394) = phi_f0_2;
                temp_r4_3 = M2C_FIELD(temp_r7, u8 *, 0x42);
                phi_r3_4 = 1;
                if ((s8) temp_r4_3 >= 1) {
                    phi_r3_4 = (s8) temp_r4_3;
                }
                if (phi_r3_4 > 6) {
                    phi_r3_5 = 6;
                } else {
                    phi_r3_5 = 1;
                    if ((s8) temp_r4_3 >= 1) {
                        phi_r3_5 = (s8) temp_r4_3;
                    }
                }
                M2C_FIELD(arg0, s8 *, 0x398) = phi_r3_5;
                M2C_FIELD(arg0, u8 *, 0x399) = 0U;
                M2C_FIELD(arg0, f32 *, 0x39C) = (f32) M2C_FIELD(temp_r7, f32 *, 0x3C);
                temp_r5_3 = M2C_FIELD(temp_r7, u8 *, 0x43);
                phi_r3_6 = 1;
                if ((s8) temp_r5_3 >= 1) {
                    phi_r3_6 = (s8) temp_r5_3;
                }
                if (phi_r3_6 > 6) {
                    phi_r5_2 = 6U;
                } else {
                    phi_r5_2 = 1U;
                    if ((s8) temp_r5_3 >= 1) {
                        phi_r5_2 = (u32) (s8) temp_r5_3;
                    }
                }
                fn_8004363C((u32) M2C_FIELD(arg0, u8 *, 0xE6), 1U, phi_r5_2, 1U, M2C_FIELD(temp_r7, f32 *, 0x3C));
                temp_r3_5 = M2C_FIELD(arg0, u8 *, 0x39A);
                M2C_FIELD(arg0, u8 *, 0x39A) = (u8) (temp_r3_5 + 1);
                phi_r3_7 = (u32) temp_r3_5;
            }
            break;
        case 3:                                     /* switch 1 */
            M2C_FIELD(arg0, f32 *, 0x39C) = (f32) (M2C_FIELD(arg0, f32 *, 0x39C) - lbl_80385B08);
            if (M2C_FIELD(arg0, f32 *, 0x39C) < lbl_80387918) {
                M2C_FIELD(arg0, s16 *, 0x38C) = (s16) (M2C_FIELD(arg0, s16 *, 0x38C) + 1);
                temp_r3_6 = M2C_FIELD(arg0, s16 *, 0x384);
                M2C_FIELD(arg0, u8 *, 0x39B) = (u8) temp_r3_6;
                M2C_FIELD(arg0, u8 *, 0x39A) = 0U;
                phi_r3_7 = (u32) temp_r3_6;
            }
            break;
        case 11:                                    /* switch 1 */
            M2C_FIELD(arg0, f32 *, 0x3AC) = (f32) (M2C_FIELD(arg0, f32 *, 0x3AC) - lbl_80385B08);
            if (M2C_FIELD(arg0, f32 *, 0x3AC) < lbl_80387918) {
                temp_r3_7 = M2C_FIELD(arg0, u8 *, 0x39A);
                M2C_FIELD(arg0, u8 *, 0x39A) = (u8) (temp_r3_7 + 1);
                phi_r3_7 = (u32) temp_r3_7;
            }
            break;
        case 12:                                    /* switch 1 */
            if ((u8) M2C_FIELD(arg0, u8 *, 0x3A4) == 0) {
                fn_8004363C((u32) M2C_FIELD(arg0, u8 *, 0xE6), 1U, (u32) M2C_FIELD(arg0, u8 *, 0x3A5), 1U, M2C_FIELD(arg0, f32 *, 0x3A8));
                M2C_FIELD(arg0, f32 *, 0x3AC) = (f32) M2C_FIELD(arg0, f32 *, 0x3A8);
                temp_r3_8 = M2C_FIELD(arg0, u8 *, 0x39A);
                M2C_FIELD(arg0, u8 *, 0x39A) = (u8) (temp_r3_8 + 1);
                phi_r3_7 = (u32) temp_r3_8;
            }
            break;
        case 13:                                    /* switch 1 */
            M2C_FIELD(arg0, f32 *, 0x3AC) = (f32) (M2C_FIELD(arg0, f32 *, 0x3AC) - lbl_80385B08);
            if (M2C_FIELD(arg0, f32 *, 0x3AC) < lbl_80387918) {
                temp_r3_9 = M2C_FIELD(arg0, s16 *, 0x384);
                M2C_FIELD(arg0, u8 *, 0x39B) = (u8) temp_r3_9;
                M2C_FIELD(arg0, u8 *, 0x39A) = 0U;
                phi_r3_7 = (u32) temp_r3_9;
            }
            break;
        }
    }
    if ((u8) M2C_FIELD(arg0, u8 *, 0x399) == 0) {
        M2C_FIELD(arg0, f32 *, 0x390) = (f32) (M2C_FIELD(arg0, f32 *, 0x390) - M2C_FIELD(arg0, f32 *, 0x394));
        temp_f0_3 = M2C_FIELD(arg0, f32 *, 0x390);
        phi_f2 = lbl_80387918;
        if (lbl_80387918 > temp_f0_3) {

        } else {
            phi_f2 = temp_f0_3;
        }
        M2C_FIELD(arg0, f32 *, 0x390) = phi_f2;
        return phi_r3_7;
    }
    M2C_FIELD(arg0, f32 *, 0x390) = (f32) (M2C_FIELD(arg0, f32 *, 0x390) + M2C_FIELD(arg0, f32 *, 0x394));
    temp_f0_4 = M2C_FIELD(arg0, f32 *, 0x390);
    phi_f2_2 = lbl_80387934;
    if (temp_f0_4 > lbl_80387934) {

    } else {
        phi_f2_2 = temp_f0_4;
    }
    M2C_FIELD(arg0, f32 *, 0x390) = phi_f2_2;
    return phi_r3_7;
}