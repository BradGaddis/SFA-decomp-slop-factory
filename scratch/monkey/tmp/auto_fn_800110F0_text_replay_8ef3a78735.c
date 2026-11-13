#include "types.h"

extern s32 fn_8001A128();                                  /* extern */
__declspec(section ".data") extern M2C_UNK lbl_80200BB0;
__declspec(section ".data") extern M2C_UNK lbl_8029A8B0;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern f32 lbl_80385AF8;
extern f32 lbl_80385B00;
extern s8 lbl_80386148;
extern const f32 lbl_80386C48;
extern const f32 lbl_80386C50;
extern const f32 lbl_80386C54;
extern const f32 lbl_80386C58;
extern f32 lbl_80386C5C;
extern const f32 lbl_80386C60;
extern const f32 lbl_80386C64;
extern f32 lbl_80386C68;
extern f32 lbl_80386C6C;

    extern M2C_UNK jumptable_8021D170;
u32 fn_800110F0(u32 arg0) {
    f32 temp_f1;
    f32 temp_f1_10;
    f32 temp_f1_11;
    f32 temp_f1_12;
    f32 temp_f1_13;
    f32 temp_f1_14;
    f32 temp_f1_15;
    f32 temp_f1_16;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f1_5;
    f32 temp_f1_6;
    f32 temp_f1_7;
    f32 temp_f1_8;
    f32 temp_f1_9;
    s32 temp_r3_15;
    u32 temp_r0;
    u32 temp_r3;
    u32 temp_r3_10;
    u32 temp_r3_11;
    u32 temp_r3_12;
    u32 temp_r3_13;
    u32 temp_r3_14;
    u32 temp_r3_16;
    u32 temp_r3_2;
    u32 temp_r3_3;
    u32 temp_r3_4;
    u32 temp_r3_5;
    u32 temp_r3_6;
    u32 temp_r3_7;
    u32 temp_r3_8;
    u32 temp_r3_9;
    u32 phi_r3;
    s32 phi_r0;
    s32 phi_r0_2;
    s32 phi_r0_3;
    s32 phi_r0_4;
    s32 phi_r0_5;
    s32 phi_r0_6;
    s32 phi_r0_7;
    s32 phi_r0_8;
    s32 phi_r0_9;
    s32 phi_r0_10;
    s32 phi_r0_11;
    s32 phi_r0_12;
    s32 phi_r0_13;
    u32 phi_r3_2;

    temp_r0 = M2C_FIELD(arg0, u32 *, 0x34);
    phi_r3_2 = arg0;
    if (temp_r0 <= 0xFU) {
        phi_r3 = (u32) &jumptable_8021D170;
        phi_r3_2 = (u32) &jumptable_8021D170;
        switch (temp_r0) {
        case 0:
            M2C_FIELD(arg0, s32 *, 0x7C) = fn_80017B64();
            lbl_80386148 = 0;
            fn_8001A884(M2C_FIELD(arg0, s32 *, 0x7C), (s32) &lbl_80200BB0, fn_80017B74(), 0);
            M2C_FIELD(arg0, f32 *, 0x64) = (f32) lbl_80386C54;
            temp_r3_14 = M2C_FIELD(arg0, u32 *, 0x34);
            M2C_FIELD(arg0, u32 *, 0x34) = (u32) (temp_r3_14 + 1);
            phi_r3 = temp_r3_14;
            /* fallthrough */
        case 1:
            fn_8001A24C(phi_r3, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            temp_r3_15 = fn_8001A128();
            phi_r3_2 = (u32) temp_r3_15;
            if (temp_r3_15 <= 0) {
                temp_f1 = M2C_FIELD(arg0, f32 *, 0x64) - lbl_80386C50;
                M2C_FIELD(arg0, f32 *, 0x64) = temp_f1;
                ((s32)0);
                if (temp_f1 == lbl_80386C48) {
                    fn_8017AF20((u32) M2C_FIELD(arg0, s32 *, 0x7C), 0U, 0U, 0xFFU);
                    M2C_FIELD(arg0, f32 *, 0x60) = (f32) lbl_80386C58;
                    M2C_FIELD(arg0, f32 *, 0x64) = (f32) lbl_80386C58;
                    temp_r3_16 = M2C_FIELD(arg0, u32 *, 0x34);
                    M2C_FIELD(arg0, u32 *, 0x34) = (u32) (temp_r3_16 + 1);
                    phi_r3_2 = temp_r3_16;
                case 2:
                    temp_f1_2 = M2C_FIELD(arg0, f32 *, 0x64) - lbl_80385B00;
                    M2C_FIELD(arg0, f32 *, 0x64) = temp_f1_2;
                    if (temp_f1_2 < lbl_80386C48) {
                        M2C_FIELD(arg0, f32 *, 0x64) = (f32) lbl_80386C48;
                        phi_r0 = 1;
                    } else {
                        phi_r0 = 0;
                    }
                    M2C_FIELD(arg0, f32 *, 0x68) = (f32) (lbl_80386C50 - (M2C_FIELD(arg0, f32 *, 0x64) / M2C_FIELD(arg0, f32 *, 0x60)));
                    if (phi_r0 != 0) {
                        M2C_FIELD(arg0, f32 *, 0x60) = (f32) lbl_80386C5C;
                        M2C_FIELD(arg0, f32 *, 0x64) = (f32) lbl_80386C5C;
                        temp_r3 = M2C_FIELD(arg0, u32 *, 0x34);
                        M2C_FIELD(arg0, u32 *, 0x34) = (u32) (temp_r3 + 1);
                        return temp_r3;
                    }
                    /* Duplicate return node #76. Try simplifying control flow for better match */
                    return phi_r3_2;
                }
            }
            /* Duplicate return node #76. Try simplifying control flow for better match */
            return phi_r3_2;
        case 3:
            temp_f1_3 = M2C_FIELD(arg0, f32 *, 0x64) - lbl_80385B00;
            M2C_FIELD(arg0, f32 *, 0x64) = temp_f1_3;
            if (temp_f1_3 < lbl_80386C48) {
                M2C_FIELD(arg0, f32 *, 0x64) = (f32) lbl_80386C48;
                phi_r0_2 = 1;
            } else {
                phi_r0_2 = 0;
            }
            M2C_FIELD(arg0, f32 *, 0x68) = (f32) lbl_80386C50;
            if (phi_r0_2 != 0) {
                M2C_FIELD(arg0, f32 *, 0x60) = (f32) lbl_80386C60;
                M2C_FIELD(arg0, f32 *, 0x64) = (f32) lbl_80386C60;
                temp_r3_2 = M2C_FIELD(arg0, u32 *, 0x34);
                M2C_FIELD(arg0, u32 *, 0x34) = (u32) (temp_r3_2 + 1);
                return temp_r3_2;
            }
            /* Duplicate return node #76. Try simplifying control flow for better match */
            return phi_r3_2;
        case 4:
            temp_f1_4 = M2C_FIELD(arg0, f32 *, 0x64) - lbl_80385B00;
            M2C_FIELD(arg0, f32 *, 0x64) = temp_f1_4;
            if (temp_f1_4 < lbl_80386C48) {
                M2C_FIELD(arg0, f32 *, 0x64) = (f32) lbl_80386C48;
                phi_r0_3 = 1;
            } else {
                phi_r0_3 = 0;
            }
            M2C_FIELD(arg0, f32 *, 0x68) = (f32) lbl_80386C50;
            if (phi_r0_3 != 0) {
                M2C_FIELD(arg0, f32 *, 0x60) = (f32) lbl_80386C58;
                M2C_FIELD(arg0, f32 *, 0x64) = (f32) lbl_80386C58;
                M2C_FIELD(arg0, u32 *, 0x34) = (u32) (M2C_FIELD(arg0, u32 *, 0x34) + 1);
            }
            temp_f1_5 = M2C_FIELD(arg0, f32 *, 0x6C) + (f32) (s32) (lbl_80386C64 * (lbl_80386C68 / lbl_80385AF8));
            M2C_FIELD(arg0, f32 *, 0x6C) = temp_f1_5;
            temp_f1_6 = fn_8015F068((s32) temp_f1_5);
            M2C_FIELD(arg0, f32 *, 0x70) = temp_f1_6;
            if (temp_f1_6 < lbl_80386C48) {
                M2C_FIELD(arg0, f32 *, 0x70) = (f32) -M2C_FIELD(arg0, f32 *, 0x70);
            }
            phi_r3_2 = (u32) &lbl_8029A8B0;
            if ((s32) M2C_FIELD(&lbl_8029A8B0, s32 *, 0x10) != 0) {
                M2C_FIELD(arg0, f32 *, 0x60) = (f32) lbl_80386C58;
                M2C_FIELD(arg0, f32 *, 0x64) = (f32) lbl_80386C58;
                temp_r3_3 = M2C_FIELD(arg0, u32 *, 0x34);
                M2C_FIELD(arg0, u32 *, 0x34) = (u32) (temp_r3_3 + 1);
                return temp_r3_3;
            }
            /* Duplicate return node #76. Try simplifying control flow for better match */
            return phi_r3_2;
        case 5:
            temp_f1_7 = M2C_FIELD(arg0, f32 *, 0x64) - lbl_80385B00;
            M2C_FIELD(arg0, f32 *, 0x64) = temp_f1_7;
            if (temp_f1_7 < lbl_80386C48) {
                M2C_FIELD(arg0, f32 *, 0x64) = (f32) lbl_80386C48;
                phi_r0_4 = 1;
            } else {
                phi_r0_4 = 0;
            }
            M2C_FIELD(arg0, f32 *, 0x68) = (f32) (M2C_FIELD(arg0, f32 *, 0x64) / M2C_FIELD(arg0, f32 *, 0x60));
            if (phi_r0_4 != 0) {
                M2C_FIELD(arg0, f32 *, 0x60) = (f32) lbl_80386C58;
                M2C_FIELD(arg0, f32 *, 0x64) = (f32) lbl_80386C58;
                temp_r3_4 = M2C_FIELD(arg0, u32 *, 0x34);
                M2C_FIELD(arg0, u32 *, 0x34) = (u32) (temp_r3_4 + 1);
                return temp_r3_4;
            }
            /* Duplicate return node #76. Try simplifying control flow for better match */
            return phi_r3_2;
        case 6:
            temp_f1_8 = M2C_FIELD(arg0, f32 *, 0x64) - lbl_80385B00;
            M2C_FIELD(arg0, f32 *, 0x64) = temp_f1_8;
            if (temp_f1_8 < lbl_80386C48) {
                M2C_FIELD(arg0, f32 *, 0x64) = (f32) lbl_80386C48;
                phi_r0_5 = 1;
            } else {
                phi_r0_5 = 0;
            }
            M2C_FIELD(arg0, f32 *, 0x68) = (f32) (lbl_80386C50 - (M2C_FIELD(arg0, f32 *, 0x64) / M2C_FIELD(arg0, f32 *, 0x60)));
            if (phi_r0_5 != 0) {
                M2C_FIELD(arg0, f32 *, 0x60) = (f32) lbl_80386C6C;
                M2C_FIELD(arg0, f32 *, 0x64) = (f32) lbl_80386C6C;
                temp_r3_5 = M2C_FIELD(arg0, u32 *, 0x34);
                M2C_FIELD(arg0, u32 *, 0x34) = (u32) (temp_r3_5 + 1);
                return temp_r3_5;
            }
            /* Duplicate return node #76. Try simplifying control flow for better match */
            return phi_r3_2;
        case 7:
            temp_f1_9 = M2C_FIELD(arg0, f32 *, 0x64) - lbl_80385B00;
            M2C_FIELD(arg0, f32 *, 0x64) = temp_f1_9;
            if (temp_f1_9 < lbl_80386C48) {
                M2C_FIELD(arg0, f32 *, 0x64) = (f32) lbl_80386C48;
                phi_r0_6 = 1;
            } else {
                phi_r0_6 = 0;
            }
            M2C_FIELD(arg0, f32 *, 0x68) = (f32) lbl_80386C50;
            if (phi_r0_6 != 0) {
                M2C_FIELD(arg0, f32 *, 0x60) = (f32) lbl_80386C58;
                M2C_FIELD(arg0, f32 *, 0x64) = (f32) lbl_80386C58;
                temp_r3_6 = M2C_FIELD(arg0, u32 *, 0x34);
                M2C_FIELD(arg0, u32 *, 0x34) = (u32) (temp_r3_6 + 1);
                return temp_r3_6;
            }
            /* Duplicate return node #76. Try simplifying control flow for better match */
            return phi_r3_2;
        case 8:
            temp_f1_10 = M2C_FIELD(arg0, f32 *, 0x64) - lbl_80385B00;
            M2C_FIELD(arg0, f32 *, 0x64) = temp_f1_10;
            if (temp_f1_10 < lbl_80386C48) {
                M2C_FIELD(arg0, f32 *, 0x64) = (f32) lbl_80386C48;
                phi_r0_7 = 1;
            } else {
                phi_r0_7 = 0;
            }
            M2C_FIELD(arg0, f32 *, 0x68) = (f32) (M2C_FIELD(arg0, f32 *, 0x64) / M2C_FIELD(arg0, f32 *, 0x60));
            if (phi_r0_7 != 0) {
                M2C_FIELD(arg0, f32 *, 0x60) = (f32) lbl_80386C58;
                M2C_FIELD(arg0, f32 *, 0x64) = (f32) lbl_80386C58;
                temp_r3_7 = M2C_FIELD(arg0, u32 *, 0x34);
                M2C_FIELD(arg0, u32 *, 0x34) = (u32) (temp_r3_7 + 1);
                return temp_r3_7;
            }
            /* Duplicate return node #76. Try simplifying control flow for better match */
            return phi_r3_2;
        case 9:
            temp_f1_11 = M2C_FIELD(arg0, f32 *, 0x64) - lbl_80385B00;
            M2C_FIELD(arg0, f32 *, 0x64) = temp_f1_11;
            if (temp_f1_11 < lbl_80386C48) {
                M2C_FIELD(arg0, f32 *, 0x64) = (f32) lbl_80386C48;
                phi_r0_8 = 1;
            } else {
                phi_r0_8 = 0;
            }
            M2C_FIELD(arg0, f32 *, 0x68) = (f32) (lbl_80386C50 - (M2C_FIELD(arg0, f32 *, 0x64) / M2C_FIELD(arg0, f32 *, 0x60)));
            if (phi_r0_8 != 0) {
                M2C_FIELD(arg0, f32 *, 0x60) = (f32) lbl_80386C6C;
                M2C_FIELD(arg0, f32 *, 0x64) = (f32) lbl_80386C6C;
                temp_r3_8 = M2C_FIELD(arg0, u32 *, 0x34);
                M2C_FIELD(arg0, u32 *, 0x34) = (u32) (temp_r3_8 + 1);
                return temp_r3_8;
            }
            /* Duplicate return node #76. Try simplifying control flow for better match */
            return phi_r3_2;
        case 10:
            temp_f1_12 = M2C_FIELD(arg0, f32 *, 0x64) - lbl_80385B00;
            M2C_FIELD(arg0, f32 *, 0x64) = temp_f1_12;
            if (temp_f1_12 < lbl_80386C48) {
                M2C_FIELD(arg0, f32 *, 0x64) = (f32) lbl_80386C48;
                phi_r0_9 = 1;
            } else {
                phi_r0_9 = 0;
            }
            M2C_FIELD(arg0, f32 *, 0x68) = (f32) lbl_80386C50;
            if (phi_r0_9 != 0) {
                M2C_FIELD(arg0, f32 *, 0x60) = (f32) lbl_80386C58;
                M2C_FIELD(arg0, f32 *, 0x64) = (f32) lbl_80386C58;
                temp_r3_9 = M2C_FIELD(arg0, u32 *, 0x34);
                M2C_FIELD(arg0, u32 *, 0x34) = (u32) (temp_r3_9 + 1);
                return temp_r3_9;
            }
            /* Duplicate return node #76. Try simplifying control flow for better match */
            return phi_r3_2;
        case 11:
            temp_f1_13 = M2C_FIELD(arg0, f32 *, 0x64) - lbl_80385B00;
            M2C_FIELD(arg0, f32 *, 0x64) = temp_f1_13;
            if (temp_f1_13 < lbl_80386C48) {
                M2C_FIELD(arg0, f32 *, 0x64) = (f32) lbl_80386C48;
                phi_r0_10 = 1;
            } else {
                phi_r0_10 = 0;
            }
            M2C_FIELD(arg0, f32 *, 0x68) = (f32) (M2C_FIELD(arg0, f32 *, 0x64) / M2C_FIELD(arg0, f32 *, 0x60));
            if (phi_r0_10 != 0) {
                M2C_FIELD(arg0, f32 *, 0x60) = (f32) lbl_80386C58;
                M2C_FIELD(arg0, f32 *, 0x64) = (f32) lbl_80386C58;
                temp_r3_10 = M2C_FIELD(arg0, u32 *, 0x34);
                M2C_FIELD(arg0, u32 *, 0x34) = (u32) (temp_r3_10 + 1);
                return temp_r3_10;
            }
            /* Duplicate return node #76. Try simplifying control flow for better match */
            return phi_r3_2;
        case 12:
            temp_f1_14 = M2C_FIELD(arg0, f32 *, 0x64) - lbl_80385B00;
            M2C_FIELD(arg0, f32 *, 0x64) = temp_f1_14;
            if (temp_f1_14 < lbl_80386C48) {
                M2C_FIELD(arg0, f32 *, 0x64) = (f32) lbl_80386C48;
                phi_r0_11 = 1;
            } else {
                phi_r0_11 = 0;
            }
            M2C_FIELD(arg0, f32 *, 0x68) = (f32) (lbl_80386C50 - (M2C_FIELD(arg0, f32 *, 0x64) / M2C_FIELD(arg0, f32 *, 0x60)));
            if (phi_r0_11 != 0) {
                M2C_FIELD(arg0, f32 *, 0x60) = (f32) lbl_80386C6C;
                M2C_FIELD(arg0, f32 *, 0x64) = (f32) lbl_80386C6C;
                temp_r3_11 = M2C_FIELD(arg0, u32 *, 0x34);
                M2C_FIELD(arg0, u32 *, 0x34) = (u32) (temp_r3_11 + 1);
                return temp_r3_11;
            }
            /* Duplicate return node #76. Try simplifying control flow for better match */
            return phi_r3_2;
        case 13:
            temp_f1_15 = M2C_FIELD(arg0, f32 *, 0x64) - lbl_80385B00;
            M2C_FIELD(arg0, f32 *, 0x64) = temp_f1_15;
            if (temp_f1_15 < lbl_80386C48) {
                M2C_FIELD(arg0, f32 *, 0x64) = (f32) lbl_80386C48;
                phi_r0_12 = 1;
            } else {
                phi_r0_12 = 0;
            }
            M2C_FIELD(arg0, f32 *, 0x68) = (f32) lbl_80386C50;
            if (phi_r0_12 != 0) {
                M2C_FIELD(arg0, f32 *, 0x60) = (f32) lbl_80386C58;
                M2C_FIELD(arg0, f32 *, 0x64) = (f32) lbl_80386C58;
                temp_r3_12 = M2C_FIELD(arg0, u32 *, 0x34);
                M2C_FIELD(arg0, u32 *, 0x34) = (u32) (temp_r3_12 + 1);
                return temp_r3_12;
            }
            /* Duplicate return node #76. Try simplifying control flow for better match */
            return phi_r3_2;
        case 14:
            temp_f1_16 = M2C_FIELD(arg0, f32 *, 0x64) - lbl_80385B00;
            M2C_FIELD(arg0, f32 *, 0x64) = temp_f1_16;
            if (temp_f1_16 < lbl_80386C48) {
                M2C_FIELD(arg0, f32 *, 0x64) = (f32) lbl_80386C48;
                phi_r0_13 = 1;
            } else {
                phi_r0_13 = 0;
            }
            M2C_FIELD(arg0, f32 *, 0x68) = (f32) (M2C_FIELD(arg0, f32 *, 0x64) / M2C_FIELD(arg0, f32 *, 0x60));
            if (phi_r0_13 != 0) {
                M2C_FIELD(arg0, f32 *, 0x60) = (f32) lbl_80386C48;
                M2C_FIELD(arg0, f32 *, 0x64) = (f32) lbl_80386C48;
                temp_r3_13 = M2C_FIELD(arg0, u32 *, 0x34);
                M2C_FIELD(arg0, u32 *, 0x34) = (u32) (temp_r3_13 + 1);
                return temp_r3_13;
            }
            /* Duplicate return node #76. Try simplifying control flow for better match */
            return phi_r3_2;
        case 15:
            phi_r3_2 = fn_8003CFD0((u32) &lbl_802B2900, arg0);
            /* Duplicate return node #76. Try simplifying control flow for better match */
            return phi_r3_2;
        }
    } else {
        return phi_r3_2;
    }
}
