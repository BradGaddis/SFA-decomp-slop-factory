#include "types.h"

extern M2C_UNK memset();            /* extern */
__declspec(section ".data") extern M2C_UNK lbl_8021B150;
__declspec(section ".data") extern M2C_UNK lbl_802981A8;

u32 fn_801E167C(u32 arg0) {
    f32 temp_f2;
    s32 *temp_r3_11;
    s32 *temp_r3_19;
    s32 *temp_r3_26;
    s32 *temp_r3_2;
    s32 *temp_r3_33;
    s32 *temp_r3_3;
    s32 *temp_r3_40;
    s32 *temp_r3_47;
    s32 *temp_r3_54;
    s32 temp_r0;
    s32 temp_r23_2;
    s32 temp_r23_3;
    s32 temp_r24;
    s32 temp_r24_4;
    s32 temp_r24_5;
    s32 temp_r24_6;
    s32 temp_r24_7;
    s32 temp_r24_8;
    s32 temp_r24_9;
    s32 temp_r25;
    s32 temp_r25_3;
    s32 temp_r25_4;
    s32 temp_r25_5;
    s32 temp_r25_6;
    s32 temp_r25_7;
    s32 temp_r25_8;
    s32 temp_r25_9;
    s32 temp_r27;
    s32 temp_r3;
    s32 temp_r3_12;
    s32 temp_r4_5;
    s32 temp_ret_4;
    u32 temp_r23;
    u32 temp_r23_4;
    u32 temp_r23_5;
    u32 temp_r23_6;
    u32 temp_r23_7;
    u32 temp_r23_8;
    u32 temp_r23_9;
    u32 temp_r24_2;
    u32 temp_r24_3;
    u32 temp_r25_2;
    u32 temp_r3_10;
    u32 temp_r3_13;
    u32 temp_r3_15;
    u32 temp_r3_18;
    u32 temp_r3_20;
    u32 temp_r3_22;
    u32 temp_r3_25;
    u32 temp_r3_27;
    u32 temp_r3_29;
    u32 temp_r3_32;
    u32 temp_r3_34;
    u32 temp_r3_36;
    u32 temp_r3_39;
    u32 temp_r3_41;
    u32 temp_r3_43;
    u32 temp_r3_46;
    u32 temp_r3_48;
    u32 temp_r3_4;
    u32 temp_r3_50;
    u32 temp_r3_53;
    u32 temp_r3_5;
    u32 temp_r3_7;
    u32 temp_r4_11;
    u32 temp_r4_14;
    u32 temp_r4_17;
    u32 temp_r4_20;
    u32 temp_r4_23;
    u32 temp_r4_3;
    u32 temp_r4_8;
    u32 temp_r5;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 temp_ret_3;
    void **temp_r3_16;
    void **temp_r3_17;
    void **temp_r3_23;
    void **temp_r3_24;
    void **temp_r3_30;
    void **temp_r3_31;
    void **temp_r3_37;
    void **temp_r3_38;
    void **temp_r3_44;
    void **temp_r3_45;
    void **temp_r3_51;
    void **temp_r3_52;
    void **temp_r3_8;
    void **temp_r3_9;
    void *temp_r3_14;
    void *temp_r3_21;
    void *temp_r3_28;
    void *temp_r3_35;
    void *temp_r3_42;
    void *temp_r3_49;
    void *temp_r3_6;
    void *temp_r4;
    void *temp_r4_10;
    void *temp_r4_12;
    void *temp_r4_13;
    void *temp_r4_15;
    void *temp_r4_16;
    void *temp_r4_18;
    void *temp_r4_19;
    void *temp_r4_21;
    void *temp_r4_22;
    void *temp_r4_2;
    void *temp_r4_4;
    void *temp_r4_6;
    void *temp_r4_7;
    void *temp_r4_9;
    s32 phi_r0;
    s32 phi_r3;
    s32 phi_r4;
    s32 *phi_r29;
    s32 phi_r24;
    s32 phi_r4_2;
    u32 phi_r23;
    s32 phi_r24_2;
    s32 phi_r4_3;
    s32 phi_r24_3;
    s32 phi_r4_4;
    s32 phi_r27;
    s32 phi_r24_4;
    s32 phi_r4_5;
    s32 phi_r24_5;
    s32 phi_r4_6;
    s32 phi_r24_6;
    s32 phi_r4_7;
    s32 phi_r24_7;
    s32 phi_r4_8;
    s32 phi_r3_2;

    if (arg0 == 0) {
        fn_801E0538((s32) ((u8 *)&lbl_8021B150 + 0x18C), ((s32)0));
        return 0U;
    }
    temp_r3 = M2C_FIELD(arg0, s32 *, 0x24);
    phi_r0 = 1;
    if ((temp_r3 != 0) && (temp_r3 != 3)) {
        fn_801E0538((s32) ((u8 *)&lbl_8021B150 + 0x168), ((s32)0));
        phi_r0 = 0;
    }
    if (phi_r0 != 1) {
        return 0U;
    }
    temp_r3_2 = (int *) (fn_801E420C());
    phi_r3 = 0;
    phi_r29 = temp_r3_2 + 0x6C;
    if ((s32) M2C_FIELD(temp_r3_2, s32 *, 0x70) != 0) {
        phi_r3 = 1;
        phi_r29 = temp_r3_2 + 0x324;
        if ((s32) M2C_FIELD(temp_r3_2, s32 *, 0x328) != 0) {
            phi_r3 = 2;
            phi_r29 = temp_r3_2 + 0x5DC;
            if ((s32) M2C_FIELD(temp_r3_2, s32 *, 0x5E0) != 0) {
                phi_r3 = 3;
                phi_r29 = temp_r3_2 + 0x894;
                if ((s32) M2C_FIELD(temp_r3_2, s32 *, 0x898) != 0) {
                    phi_r3 = 4;
                    phi_r29 = temp_r3_2 + 0xB4C;
                    if ((s32) M2C_FIELD(temp_r3_2, s32 *, 0xB50) != 0) {
                        phi_r3 = 5;
                        phi_r29 = temp_r3_2 + 0xE04;
                        if ((s32) M2C_FIELD(temp_r3_2, s32 *, 0xE08) != 0) {
                            phi_r3 = 6;
                            phi_r29 = temp_r3_2 + 0x10BC;
                            if ((s32) M2C_FIELD(temp_r3_2, s32 *, 0x10C0) != 0) {
                                phi_r3 = 7;
                                phi_r29 = temp_r3_2 + 0x1374;
                                if ((s32) M2C_FIELD(temp_r3_2, s32 *, 0x1378) != 0) {
                                    phi_r3 = 8;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    if (phi_r3 == 8) {
        fn_801E0538((s32) ((u8 *)&lbl_8021B150 + 0x1B8), (s32) (u32) (u64) fn_801E3E14(-0xB));
        return 0U;
    }
    temp_r3_3 = (int *) (fn_801E420C());
    phi_r4 = 0;
    if ((u32) M2C_FIELD(arg0, u32 *, 0x18) == 0U) {
        if ((u32) M2C_FIELD(temp_r3_3, u32 *, 0x28) == 0U) {
            phi_r4 = -1;
        }
        if ((u32) M2C_FIELD(temp_r3_3, u32 *, 0x2C) == 0U) {
            phi_r4 = -1;
        }
    }
    if (phi_r4 == -1) {
        fn_801E0538((s32) ((u8 *)&lbl_8021B150 + 0x208), phi_r4);
        return 0U;
    }
    if (phi_r29 != NULL) {
        memset(phi_r29, 0, 0x2B8);
    }
    M2C_FIELD(phi_r29, u32 *, 0x200) = (u32) M2C_FIELD(arg0, u32 *, 0x18);
    M2C_FIELD(phi_r29, s32 *, 0x204) = (s32) M2C_FIELD(arg0, s32 *, 0x1C);
    M2C_FIELD(phi_r29, u32 *, 0x208) = (u32) M2C_FIELD(arg0, u32 *, 0x18);
    M2C_FIELD(phi_r29, s32 *, 0x20C) = 0;
    M2C_FIELD(phi_r29, s32 *, 0x210) = 0;
    if (0 < 0x20) {
        M2C_FIELD(phi_r29, s32 *, 0x214) = 0;
        M2C_FIELD(phi_r29, s32 *, 0x218) = 0;
        M2C_FIELD(phi_r29, s32 *, 0x21C) = 0;
        M2C_FIELD(phi_r29, s32 *, 0x220) = 0;
        M2C_FIELD(phi_r29, s32 *, 0x224) = 0;
        M2C_FIELD(phi_r29, s32 *, 0x228) = 0;
        M2C_FIELD(phi_r29, s32 *, 0x22C) = 0;
        M2C_FIELD(phi_r29, s32 *, 0x230) = 0;
        M2C_FIELD(phi_r29, s32 *, 0x234) = 0;
        M2C_FIELD(phi_r29, s32 *, 0x238) = 0;
        M2C_FIELD(phi_r29, s32 *, 0x23C) = 0;
        M2C_FIELD(phi_r29, s32 *, 0x240) = 0;
        M2C_FIELD(phi_r29, s32 *, 0x244) = 0;
        M2C_FIELD(phi_r29, s32 *, 0x248) = 0;
        M2C_FIELD(phi_r29, s32 *, 0x24C) = 0;
        M2C_FIELD(phi_r29, s32 *, 0x250) = 0;
        M2C_FIELD(phi_r29, s32 *, 0x254) = 0;
        M2C_FIELD(phi_r29, s32 *, 0x258) = 0;
        M2C_FIELD(phi_r29, s32 *, 0x25C) = 0;
        M2C_FIELD(phi_r29, s32 *, 0x260) = 0;
        M2C_FIELD(phi_r29, s32 *, 0x264) = 0;
        M2C_FIELD(phi_r29, s32 *, 0x268) = 0;
        M2C_FIELD(phi_r29, s32 *, 0x26C) = 0;
        M2C_FIELD(phi_r29, s32 *, 0x270) = 0;
        M2C_FIELD(phi_r29, s32 *, 0x274) = 0;
        M2C_FIELD(phi_r29, s32 *, 0x278) = 0;
        M2C_FIELD(phi_r29, s32 *, 0x27C) = 0;
        M2C_FIELD(phi_r29, s32 *, 0x280) = 0;
        M2C_FIELD(phi_r29, s32 *, 0x284) = 0;
        M2C_FIELD(phi_r29, s32 *, 0x288) = 0;
        M2C_FIELD(phi_r29, s32 *, 0x28C) = 0;
        M2C_FIELD(phi_r29, s32 *, 0x290) = 0;
    }
    M2C_FIELD(phi_r29, s32 *, 0xC) = (s32) M2C_FIELD(arg0, s32 *, 0);
    M2C_FIELD(phi_r29, s32 *, 0x10) = (s32) M2C_FIELD(arg0, s32 *, 4);
    M2C_FIELD(phi_r29, s32 *, 0x14) = (s32) M2C_FIELD(arg0, s32 *, 8);
    M2C_FIELD(phi_r29, s32 *, 0x18) = (s32) M2C_FIELD(arg0, s32 *, 0xC);
    M2C_FIELD(phi_r29, s32 *, 0x1C) = (s32) M2C_FIELD(arg0, s32 *, 0x10);
    M2C_FIELD(phi_r29, s32 *, 0x20) = (s32) M2C_FIELD(arg0, s32 *, 0x14);
    M2C_FIELD(phi_r29, u32 *, 0x24) = (u32) M2C_FIELD(arg0, u32 *, 0x18);
    M2C_FIELD(phi_r29, s32 *, 0x28) = (s32) M2C_FIELD(arg0, s32 *, 0x1C);
    M2C_FIELD(phi_r29, s32 *, 0x2C) = (s32) M2C_FIELD(arg0, s32 *, 0x20);
    M2C_FIELD(phi_r29, s32 *, 0x30) = (s32) M2C_FIELD(arg0, s32 *, 0x24);
    temp_r5 = M2C_FIELD(arg0, u32 *, 0x28);
    M2C_FIELD(phi_r29, u32 *, 0x34) = temp_r5;
    M2C_FIELD(phi_r29, s32 *, 0x38) = (s32) M2C_FIELD(arg0, s32 *, 0x2C);
    temp_ret = fn_801E27F4((u32) phi_r29, arg0, temp_r5, ((s32)0), ((s32)0), ((s32)0));
    temp_r3_4 = temp_ret;
    M2C_FIELD(phi_r29, u32 *, 0x40) = temp_r3_4;
    if ((u32) M2C_FIELD(phi_r29, u32 *, 0x40) == 0) {
        fn_801E0538((s32) ((u8 *)&lbl_8021B150 + 0x244), (s32) (u32) (u64) temp_ret);
        if (phi_r29 != NULL) {
            fn_801E4588(phi_r29);
            M2C_FIELD(phi_r29, s32 *, 4) = 0;
            fn_801E0D0C(phi_r29);
            temp_r3_5 = M2C_FIELD(phi_r29, u32 *, 0xAC);
            if (temp_r3_5 != 0U) {
                fn_801E1178((s32) temp_r3_5);
            }
            temp_r3_6 = M2C_FIELD(phi_r29, void **, 0x4C);
            if (temp_r3_6 != NULL) {
                fn_801A8644(temp_r3_6);
            }
            temp_r3_7 = M2C_FIELD(phi_r29, u32 *, 0x44);
            if (temp_r3_7 != 0U) {
                fn_801E088C((s32) temp_r3_7);
            }
            temp_r3_8 = M2C_FIELD(phi_r29, void ***, 0x1D4);
            if (temp_r3_8 != NULL) {
                temp_r4 = *temp_r3_8;
                M2C_FIELD(temp_r4, M2C_UNK (**)(void *), 0xC)(temp_r4);
            }
            temp_r3_9 = M2C_FIELD(phi_r29, void ***, 0x1F4);
            if (temp_r3_9 != NULL) {
                temp_r4_2 = *temp_r3_9;
                M2C_FIELD(temp_r4_2, M2C_UNK (**)(void *), 0xC)(temp_r4_2);
            }
            temp_r3_10 = M2C_FIELD(phi_r29, u32 *, 0x40);
            if ((temp_r3_10 != 0) && (fn_801D71A0(temp_r3_10) != 0)) {
                fn_801E0538((s32) ((u8 *)&lbl_8021B150 + 0xE4), (s32) (u32) (u64) fn_801E3E14(-0x132));
            }
            phi_r24 = 0;
            phi_r4_2 = (s32) (u32) (u64) fn_801E5BFC((u32) (phi_r29 + 0x294));
            do {
                temp_r25 = ((0x1F - phi_r24) * 4) + 0x214;
                temp_r23 = *(phi_r29 + temp_r25);
                if (temp_r23 != 0U) {
                    if ((u32) M2C_FIELD(phi_r29, u32 *, 0x200) == 0U) {
                        temp_r3_11 = (int *) (fn_801E420C());
                        temp_r4_3 = (u32) M2C_FIELD(temp_r3_11, u64 (**)(s32, u32), 0x2C)(M2C_FIELD(temp_r3_11, s32 *, 0x30), temp_r23);
                        phi_r4_2 = (s32) temp_r4_3;
                        phi_r4_2 = (s32) temp_r4_3;
                    }
                    M2C_FIELD(phi_r29, s32 *, 0x210) = (s32) (M2C_FIELD(phi_r29, s32 *, 0x210) - 1);
                    *(phi_r29 + temp_r25) = 0;
                }
                temp_r24 = phi_r24 + 1;
                phi_r24 = temp_r24;
            } while (temp_r24 < 0x20);
            if ((s32) M2C_FIELD(phi_r29, s32 *, 0x210) != 0) {
                fn_801E0538((s32) ((u8 *)&lbl_8021B150 + 0x104), phi_r4_2);
            }
            memset(phi_r29, 0, 0x2B8);
            M2C_FIELD(phi_r29, s32 *, 4) = 0;
            M2C_FIELD(phi_r29, M2C_UNK **, 0) = &lbl_802981A8;
        }
        return 0U;
    }
    temp_r4_4 = M2C_FIELD(phi_r29, void **, 0x17C);
    if (temp_r4_4 == NULL) {
        fn_801E0538((s32) ((u8 *)&lbl_8021B150 + 0x268), (s32) temp_r4_4);
    } else {
        temp_r27 = M2C_FIELD(phi_r29, s32 *, 0x1C);
        temp_r25_2 = M2C_FIELD(temp_r4_4, u32 *, 8);
        temp_r24_2 = M2C_FIELD(temp_r4_4, u32 *, 0);
        if ((s32) M2C_FIELD(temp_r4_4, s32 *, 4) < (s32) ((temp_r27 + 3) * temp_r25_2)) {
            fn_801E0538((s32) ((u8 *)&lbl_8021B150 + 0x2A0), (s32) temp_r4_4);
        } else if (fn_801E3EE8() == 1) {
            fn_801D5984(M2C_FIELD(phi_r29, u32 *, 0x40), temp_r24_2, temp_r27 + 3, temp_r25_2);
        }
    }
    temp_r3_12 = M2C_FIELD(arg0, s32 *, 0x14);
    temp_r4_5 = M2C_FIELD(arg0, s32 *, 0);
    temp_r0 = M2C_FIELD(arg0, s32 *, 4);
    phi_r3_2 = temp_r3_12;
    if (temp_r3_12 <= 0) {
        phi_r3_2 = 1;
    }
    if (temp_r4_5 == 2) {
        phi_r27 = phi_r3_2 * (((temp_r0 / 16384) + M2C_CARRY) << 0xB);
    } else if (temp_r4_5 == 3) {
        phi_r27 = phi_r3_2 * (((temp_r0 / 16384) + M2C_CARRY) << 0xB);
    } else {
        phi_r27 = phi_r3_2 * (((temp_r0 / 16384) + M2C_CARRY) << 0xB);
    }
    temp_r24_3 = M2C_FIELD(phi_r29, u32 *, 0x40);
    temp_r23_2 = M2C_FIELD(temp_r3_2, s32 *, 0xC);
    temp_r25_3 = M2C_FIELD(temp_r3_2, s32 *, 8);
    fn_801D95B8(temp_r24_3, 8U, 0U);
    fn_801D95B8(temp_r24_3, 1U, 1U);
    fn_801D95B8(temp_r24_3, 0U, 0U);
    fn_801D95B8(temp_r24_3, 0x17U, 4U);
    temp_f2 = M2C_FIELD(&lbl_8021B150, f32 *, 0x2DC) + (f32) (temp_r25_3 * temp_r23_2 * 0x3E8);
    temp_r23_3 = (s32) temp_f2;
    phi_r23 = (u32) temp_r23_3;
    if ((f32) temp_r23_3 > temp_f2) {
        phi_r23 = temp_r23_3 - 1;
    }
    fn_801D95B8(temp_r24_3, 0x2DU, phi_r23);
    fn_801D95B8(temp_r24_3, 0x2CU, phi_r23);
    fn_801D95B8(temp_r24_3, 0x2AU, phi_r23);
    fn_801D95B8(temp_r24_3, 0xFU, 2U);
    fn_801D95B8(temp_r24_3, 0x33U, 0U);
    fn_801D95B8(temp_r24_3, 0xEU, 0U);
    fn_801D95B8(temp_r24_3, 0x1CU, 0U);
    fn_801D5C94((s32) temp_r24_3, 5, 0);
    temp_ret_2 = fn_801AA304(M2C_FIELD(phi_r29, u32 *, 0x1D8), M2C_FIELD(phi_r29, u32 *, 0x1DC), M2C_FIELD(phi_r29, u32 *, 0x1E0));
    M2C_FIELD(phi_r29, void ***, 0x1D4) = (void **) (temp_ret_2);
    if ((void **) M2C_FIELD(phi_r29, void ***, 0x1D4) == NULL) {
        fn_801E0538((s32) ((u8 *)&lbl_8021B150 + 0x2E0), (s32) (u32) (u64) temp_ret_2);
        if (phi_r29 != NULL) {
            fn_801E4588(phi_r29);
            M2C_FIELD(phi_r29, s32 *, 4) = 0;
            fn_801E0D0C(phi_r29);
            temp_r3_13 = M2C_FIELD(phi_r29, u32 *, 0xAC);
            if (temp_r3_13 != 0U) {
                fn_801E1178((s32) temp_r3_13);
            }
            temp_r3_14 = M2C_FIELD(phi_r29, void **, 0x4C);
            if (temp_r3_14 != NULL) {
                fn_801A8644(temp_r3_14);
            }
            temp_r3_15 = M2C_FIELD(phi_r29, u32 *, 0x44);
            if (temp_r3_15 != 0U) {
                fn_801E088C((s32) temp_r3_15);
            }
            temp_r3_16 = M2C_FIELD(phi_r29, void ***, 0x1D4);
            if (temp_r3_16 != NULL) {
                temp_r4_6 = *temp_r3_16;
                M2C_FIELD(temp_r4_6, M2C_UNK (**)(void *), 0xC)(temp_r4_6);
            }
            temp_r3_17 = M2C_FIELD(phi_r29, void ***, 0x1F4);
            if (temp_r3_17 != NULL) {
                temp_r4_7 = *temp_r3_17;
                M2C_FIELD(temp_r4_7, M2C_UNK (**)(void *), 0xC)(temp_r4_7);
            }
            temp_r3_18 = M2C_FIELD(phi_r29, u32 *, 0x40);
            if ((temp_r3_18 != 0) && (fn_801D71A0(temp_r3_18) != 0)) {
                fn_801E0538((s32) ((u8 *)&lbl_8021B150 + 0xE4), (s32) (u32) (u64) fn_801E3E14(-0x132));
            }
            phi_r24_2 = 0;
            phi_r4_3 = (s32) (u32) (u64) fn_801E5BFC((u32) (phi_r29 + 0x294));
            do {
                temp_r25_4 = ((0x1F - phi_r24_2) * 4) + 0x214;
                temp_r23_4 = *(phi_r29 + temp_r25_4);
                if (temp_r23_4 != 0U) {
                    if ((u32) M2C_FIELD(phi_r29, u32 *, 0x200) == 0U) {
                        temp_r3_19 = (int *) (fn_801E420C());
                        temp_r4_8 = (u32) M2C_FIELD(temp_r3_19, u64 (**)(s32, u32), 0x2C)(M2C_FIELD(temp_r3_19, s32 *, 0x30), temp_r23_4);
                        phi_r4_3 = (s32) temp_r4_8;
                        phi_r4_3 = (s32) temp_r4_8;
                    }
                    M2C_FIELD(phi_r29, s32 *, 0x210) = (s32) (M2C_FIELD(phi_r29, s32 *, 0x210) - 1);
                    *(phi_r29 + temp_r25_4) = 0;
                }
                temp_r24_4 = phi_r24_2 + 1;
                phi_r24_2 = temp_r24_4;
            } while (temp_r24_4 < 0x20);
            if ((s32) M2C_FIELD(phi_r29, s32 *, 0x210) != 0) {
                fn_801E0538((s32) ((u8 *)&lbl_8021B150 + 0x104), phi_r4_3);
            }
            memset(phi_r29, 0, 0x2B8);
            M2C_FIELD(phi_r29, s32 *, 4) = 0;
            M2C_FIELD(phi_r29, M2C_UNK **, 0) = &lbl_802981A8;
        }
        return 0U;
    }
    temp_ret_3 = fn_801A94D4(0U, 0U);
    M2C_FIELD(phi_r29, void ***, 0x1F4) = (void **) (temp_ret_3);
    if ((void **) M2C_FIELD(phi_r29, void ***, 0x1F4) == NULL) {
        fn_801E0538((s32) ((u8 *)&lbl_8021B150 + 0x304), (s32) (u32) (u64) temp_ret_3);
        if (phi_r29 != NULL) {
            fn_801E4588(phi_r29);
            M2C_FIELD(phi_r29, s32 *, 4) = 0;
            fn_801E0D0C(phi_r29);
            temp_r3_20 = M2C_FIELD(phi_r29, u32 *, 0xAC);
            if (temp_r3_20 != 0U) {
                fn_801E1178((s32) temp_r3_20);
            }
            temp_r3_21 = M2C_FIELD(phi_r29, void **, 0x4C);
            if (temp_r3_21 != NULL) {
                fn_801A8644(temp_r3_21);
            }
            temp_r3_22 = M2C_FIELD(phi_r29, u32 *, 0x44);
            if (temp_r3_22 != 0U) {
                fn_801E088C((s32) temp_r3_22);
            }
            temp_r3_23 = M2C_FIELD(phi_r29, void ***, 0x1D4);
            if (temp_r3_23 != NULL) {
                temp_r4_9 = *temp_r3_23;
                M2C_FIELD(temp_r4_9, M2C_UNK (**)(void *), 0xC)(temp_r4_9);
            }
            temp_r3_24 = M2C_FIELD(phi_r29, void ***, 0x1F4);
            if (temp_r3_24 != NULL) {
                temp_r4_10 = *temp_r3_24;
                M2C_FIELD(temp_r4_10, M2C_UNK (**)(void *), 0xC)(temp_r4_10);
            }
            temp_r3_25 = M2C_FIELD(phi_r29, u32 *, 0x40);
            if ((temp_r3_25 != 0) && (fn_801D71A0(temp_r3_25) != 0)) {
                fn_801E0538((s32) ((u8 *)&lbl_8021B150 + 0xE4), (s32) (u32) (u64) fn_801E3E14(-0x132));
            }
            phi_r24_3 = 0;
            phi_r4_4 = (s32) (u32) (u64) fn_801E5BFC((u32) (phi_r29 + 0x294));
            do {
                temp_r25_5 = ((0x1F - phi_r24_3) * 4) + 0x214;
                temp_r23_5 = *(phi_r29 + temp_r25_5);
                if (temp_r23_5 != 0U) {
                    if ((u32) M2C_FIELD(phi_r29, u32 *, 0x200) == 0U) {
                        temp_r3_26 = (int *) (fn_801E420C());
                        temp_r4_11 = (u32) M2C_FIELD(temp_r3_26, u64 (**)(s32, u32), 0x2C)(M2C_FIELD(temp_r3_26, s32 *, 0x30), temp_r23_5);
                        phi_r4_4 = (s32) temp_r4_11;
                        phi_r4_4 = (s32) temp_r4_11;
                    }
                    M2C_FIELD(phi_r29, s32 *, 0x210) = (s32) (M2C_FIELD(phi_r29, s32 *, 0x210) - 1);
                    *(phi_r29 + temp_r25_5) = 0;
                }
                temp_r24_5 = phi_r24_3 + 1;
                phi_r24_3 = temp_r24_5;
            } while (temp_r24_5 < 0x20);
            if ((s32) M2C_FIELD(phi_r29, s32 *, 0x210) != 0) {
                fn_801E0538((s32) ((u8 *)&lbl_8021B150 + 0x104), phi_r4_4);
            }
            memset(phi_r29, 0, 0x2B8);
            M2C_FIELD(phi_r29, s32 *, 4) = 0;
            M2C_FIELD(phi_r29, M2C_UNK **, 0) = &lbl_802981A8;
        }
        return 0U;
    }
    M2C_FIELD(phi_r29, M2C_UNK **, 0) = &lbl_802981A8;
    M2C_FIELD(phi_r29, s32 *, 0x5C) = phi_r27;
    M2C_FIELD(phi_r29, s32 *, 0x3C) = 1;
    M2C_FIELD(phi_r29, s32 *, 0x6C) = 0;
    M2C_FIELD(phi_r29, s32 *, 8) = 0;
    M2C_FIELD(phi_r29, s32 *, 0x50) = (s32) M2C_FIELD(arg0, s32 *, 0x20);
    M2C_FIELD(phi_r29, s32 *, 0x54) = (s32) M2C_FIELD(arg0, s32 *, 0x20);
    if (fn_801D93E0((void *) temp_r3_4, 3, phi_r29 + 0x48) != 0) {
        M2C_FIELD(phi_r29, s32 *, 0x48) = 0;
    }
    M2C_FIELD(phi_r29, s32 *, 0x70) = 1;
    M2C_FIELD(phi_r29, s8 *, 0x74) = 0;
    M2C_FIELD(phi_r29, s8 *, 0x75) = 0;
    M2C_FIELD(phi_r29, s8 *, 0x76) = 0;
    M2C_FIELD(phi_r29, s8 *, 0x77) = 0;
    M2C_FIELD(phi_r29, s32 *, 0x60) = 0;
    fn_801E53E4(phi_r29, 0);
    fn_801E53DC(phi_r29, 0);
    M2C_FIELD(phi_r29, s32 *, 0x58) = 1;
    M2C_FIELD(phi_r29, s32 *, 0x88) = 0;
    fn_801E08AC((s32) M2C_FIELD(phi_r29, void ***, 0x1D4));
    M2C_FIELD(phi_r29, u32 *, 0x44) = (u32) ((s32)0);
    if ((u32) M2C_FIELD(phi_r29, u32 *, 0x44) == 0U) {
        if (phi_r29 != NULL) {
            fn_801E4588(phi_r29);
            M2C_FIELD(phi_r29, s32 *, 4) = 0;
            fn_801E0D0C(phi_r29);
            temp_r3_27 = M2C_FIELD(phi_r29, u32 *, 0xAC);
            if (temp_r3_27 != 0U) {
                fn_801E1178((s32) temp_r3_27);
            }
            temp_r3_28 = M2C_FIELD(phi_r29, void **, 0x4C);
            if (temp_r3_28 != NULL) {
                fn_801A8644(temp_r3_28);
            }
            temp_r3_29 = M2C_FIELD(phi_r29, u32 *, 0x44);
            if (temp_r3_29 != 0U) {
                fn_801E088C((s32) temp_r3_29);
            }
            temp_r3_30 = M2C_FIELD(phi_r29, void ***, 0x1D4);
            if (temp_r3_30 != NULL) {
                temp_r4_12 = *temp_r3_30;
                M2C_FIELD(temp_r4_12, M2C_UNK (**)(void *), 0xC)(temp_r4_12);
            }
            temp_r3_31 = M2C_FIELD(phi_r29, void ***, 0x1F4);
            if (temp_r3_31 != NULL) {
                temp_r4_13 = *temp_r3_31;
                M2C_FIELD(temp_r4_13, M2C_UNK (**)(void *), 0xC)(temp_r4_13);
            }
            temp_r3_32 = M2C_FIELD(phi_r29, u32 *, 0x40);
            if ((temp_r3_32 != 0) && (fn_801D71A0(temp_r3_32) != 0)) {
                fn_801E0538((s32) ((u8 *)&lbl_8021B150 + 0xE4), (s32) (u32) (u64) fn_801E3E14(-0x132));
            }
            phi_r24_4 = 0;
            phi_r4_5 = (s32) (u32) (u64) fn_801E5BFC((u32) (phi_r29 + 0x294));
            do {
                temp_r25_6 = ((0x1F - phi_r24_4) * 4) + 0x214;
                temp_r23_6 = *(phi_r29 + temp_r25_6);
                if (temp_r23_6 != 0U) {
                    if ((u32) M2C_FIELD(phi_r29, u32 *, 0x200) == 0U) {
                        temp_r3_33 = (int *) (fn_801E420C());
                        temp_r4_14 = (u32) M2C_FIELD(temp_r3_33, u64 (**)(s32, u32), 0x2C)(M2C_FIELD(temp_r3_33, s32 *, 0x30), temp_r23_6);
                        phi_r4_5 = (s32) temp_r4_14;
                        phi_r4_5 = (s32) temp_r4_14;
                    }
                    M2C_FIELD(phi_r29, s32 *, 0x210) = (s32) (M2C_FIELD(phi_r29, s32 *, 0x210) - 1);
                    *(phi_r29 + temp_r25_6) = 0;
                }
                temp_r24_6 = phi_r24_4 + 1;
                phi_r24_4 = temp_r24_6;
            } while (temp_r24_6 < 0x20);
            if ((s32) M2C_FIELD(phi_r29, s32 *, 0x210) != 0) {
                fn_801E0538((s32) ((u8 *)&lbl_8021B150 + 0x104), phi_r4_5);
            }
            memset(phi_r29, 0, 0x2B8);
            M2C_FIELD(phi_r29, s32 *, 4) = 0;
            M2C_FIELD(phi_r29, M2C_UNK **, 0) = &lbl_802981A8;
        }
        return 0U;
    }
    fn_801E4264((s32) phi_r29, ((s32)0));
    M2C_FIELD(phi_r29, void **, 0x4C) = (void *) (fn_801A871C((u32) M2C_FIELD(phi_r29, void ***, 0x1D4)));
    M2C_FIELD(phi_r29, s32 *, 0x78) = 0;
    fn_801A863C(M2C_FIELD(phi_r29, void **, 0x4C), (s32) M2C_FIELD(phi_r29, u32 *, 0x44));
    if (fn_801E13B8((u32) phi_r29) == -1) {
        if (phi_r29 != NULL) {
            fn_801E4588(phi_r29);
            M2C_FIELD(phi_r29, s32 *, 4) = 0;
            fn_801E0D0C(phi_r29);
            temp_r3_34 = M2C_FIELD(phi_r29, u32 *, 0xAC);
            if (temp_r3_34 != 0U) {
                fn_801E1178((s32) temp_r3_34);
            }
            temp_r3_35 = M2C_FIELD(phi_r29, void **, 0x4C);
            if (temp_r3_35 != NULL) {
                fn_801A8644(temp_r3_35);
            }
            temp_r3_36 = M2C_FIELD(phi_r29, u32 *, 0x44);
            if (temp_r3_36 != 0U) {
                fn_801E088C((s32) temp_r3_36);
            }
            temp_r3_37 = M2C_FIELD(phi_r29, void ***, 0x1D4);
            if (temp_r3_37 != NULL) {
                temp_r4_15 = *temp_r3_37;
                M2C_FIELD(temp_r4_15, M2C_UNK (**)(void *), 0xC)(temp_r4_15);
            }
            temp_r3_38 = M2C_FIELD(phi_r29, void ***, 0x1F4);
            if (temp_r3_38 != NULL) {
                temp_r4_16 = *temp_r3_38;
                M2C_FIELD(temp_r4_16, M2C_UNK (**)(void *), 0xC)(temp_r4_16);
            }
            temp_r3_39 = M2C_FIELD(phi_r29, u32 *, 0x40);
            if ((temp_r3_39 != 0) && (fn_801D71A0(temp_r3_39) != 0)) {
                fn_801E0538((s32) ((u8 *)&lbl_8021B150 + 0xE4), (s32) (u32) (u64) fn_801E3E14(-0x132));
            }
            phi_r24_5 = 0;
            phi_r4_6 = (s32) (u32) (u64) fn_801E5BFC((u32) (phi_r29 + 0x294));
            do {
                temp_r25_7 = ((0x1F - phi_r24_5) * 4) + 0x214;
                temp_r23_7 = *(temp_r25_7 + phi_r29);
                if (temp_r23_7 != 0U) {
                    if ((u32) M2C_FIELD(phi_r29, u32 *, 0x200) == 0U) {
                        temp_r3_40 = (int *) (fn_801E420C());
                        temp_r4_17 = (u32) M2C_FIELD(temp_r3_40, u64 (**)(s32, u32), 0x2C)(M2C_FIELD(temp_r3_40, s32 *, 0x30), temp_r23_7);
                        phi_r4_6 = (s32) temp_r4_17;
                        phi_r4_6 = (s32) temp_r4_17;
                    }
                    M2C_FIELD(phi_r29, s32 *, 0x210) = (s32) (M2C_FIELD(phi_r29, s32 *, 0x210) - 1);
                    *(phi_r29 + temp_r25_7) = 0;
                }
                temp_r24_7 = phi_r24_5 + 1;
                phi_r24_5 = temp_r24_7;
            } while (temp_r24_7 < 0x20);
            if ((s32) M2C_FIELD(phi_r29, s32 *, 0x210) != 0) {
                fn_801E0538((s32) ((u8 *)&lbl_8021B150 + 0x104), phi_r4_6);
            }
            memset(phi_r29, 0, 0x2B8);
            M2C_FIELD(phi_r29, s32 *, 4) = 0;
            M2C_FIELD(phi_r29, M2C_UNK **, 0) = &lbl_802981A8;
        }
        return 0U;
    }
    fn_801E1198(M2C_FIELD(phi_r29, s32 *, 0xB0), M2C_FIELD(phi_r29, s32 *, 0xB4));
    if ((u32) ((s32)0) == 0U) {
        fn_801E0538((s32) ((u8 *)&lbl_8021B150 + 0x328), ((s32)0));
        if (phi_r29 != NULL) {
            fn_801E4588(phi_r29);
            M2C_FIELD(phi_r29, s32 *, 4) = 0;
            fn_801E0D0C(phi_r29);
            temp_r3_41 = M2C_FIELD(phi_r29, u32 *, 0xAC);
            if (temp_r3_41 != 0U) {
                fn_801E1178((s32) temp_r3_41);
            }
            temp_r3_42 = M2C_FIELD(phi_r29, void **, 0x4C);
            if (temp_r3_42 != NULL) {
                fn_801A8644(temp_r3_42);
            }
            temp_r3_43 = M2C_FIELD(phi_r29, u32 *, 0x44);
            if (temp_r3_43 != 0U) {
                fn_801E088C((s32) temp_r3_43);
            }
            temp_r3_44 = M2C_FIELD(phi_r29, void ***, 0x1D4);
            if (temp_r3_44 != NULL) {
                temp_r4_18 = *temp_r3_44;
                M2C_FIELD(temp_r4_18, M2C_UNK (**)(void *), 0xC)(temp_r4_18);
            }
            temp_r3_45 = M2C_FIELD(phi_r29, void ***, 0x1F4);
            if (temp_r3_45 != NULL) {
                temp_r4_19 = *temp_r3_45;
                M2C_FIELD(temp_r4_19, M2C_UNK (**)(void *), 0xC)(temp_r4_19);
            }
            temp_r3_46 = M2C_FIELD(phi_r29, u32 *, 0x40);
            if ((temp_r3_46 != 0) && (fn_801D71A0(temp_r3_46) != 0)) {
                fn_801E0538((s32) ((u8 *)&lbl_8021B150 + 0xE4), (s32) (u32) (u64) fn_801E3E14(-0x132));
            }
            phi_r24_6 = 0;
            phi_r4_7 = (s32) (u32) (u64) fn_801E5BFC((u32) (phi_r29 + 0x294));
            do {
                temp_r25_8 = ((0x1F - phi_r24_6) * 4) + 0x214;
                temp_r23_8 = *(phi_r29 + temp_r25_8);
                if (temp_r23_8 != 0U) {
                    if ((u32) M2C_FIELD(phi_r29, u32 *, 0x200) == 0U) {
                        temp_r3_47 = (int *) (fn_801E420C());
                        temp_r4_20 = (u32) M2C_FIELD(temp_r3_47, u64 (**)(s32, u32), 0x2C)(M2C_FIELD(temp_r3_47, s32 *, 0x30), temp_r23_8);
                        phi_r4_7 = (s32) temp_r4_20;
                        phi_r4_7 = (s32) temp_r4_20;
                    }
                    M2C_FIELD(phi_r29, s32 *, 0x210) = (s32) (M2C_FIELD(phi_r29, s32 *, 0x210) - 1);
                    *(phi_r29 + temp_r25_8) = 0;
                }
                temp_r24_8 = phi_r24_6 + 1;
                phi_r24_6 = temp_r24_8;
            } while (temp_r24_8 < 0x20);
            if ((s32) M2C_FIELD(phi_r29, s32 *, 0x210) != 0) {
                fn_801E0538((s32) ((u8 *)&lbl_8021B150 + 0x104), phi_r4_7);
            }
            memset(phi_r29, 0, 0x2B8);
            M2C_FIELD(phi_r29, s32 *, 4) = 0;
            M2C_FIELD(phi_r29, M2C_UNK **, 0) = &lbl_802981A8;
        }
        return 0U;
    }
    M2C_FIELD(phi_r29, u32 *, 0xAC) = (u32) ((s32)0);
    fn_801E0EE0(phi_r29);
    M2C_FIELD(phi_r29, u32 *, 0x190) = fn_801E0D44((s32) phi_r29);
    /* add `extern f32 fn_801E0CA0(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_ret_4 = fn_801E0CA0(phi_r29);
    if (temp_ret_4 != 0) {
        fn_801E0538((s32) ((u8 *)&lbl_8021B150 + 0x344), (s32) (u32) (u64) temp_ret_4);
        if (phi_r29 != NULL) {
            fn_801E4588(phi_r29);
            M2C_FIELD(phi_r29, s32 *, 4) = 0;
            fn_801E0D0C(phi_r29);
            temp_r3_48 = M2C_FIELD(phi_r29, u32 *, 0xAC);
            if (temp_r3_48 != 0U) {
                fn_801E1178((s32) temp_r3_48);
            }
            temp_r3_49 = M2C_FIELD(phi_r29, void **, 0x4C);
            if (temp_r3_49 != NULL) {
                fn_801A8644(temp_r3_49);
            }
            temp_r3_50 = M2C_FIELD(phi_r29, u32 *, 0x44);
            if (temp_r3_50 != 0U) {
                fn_801E088C((s32) temp_r3_50);
            }
            temp_r3_51 = M2C_FIELD(phi_r29, void ***, 0x1D4);
            if (temp_r3_51 != NULL) {
                temp_r4_21 = *temp_r3_51;
                M2C_FIELD(temp_r4_21, M2C_UNK (**)(void *), 0xC)(temp_r4_21);
            }
            temp_r3_52 = M2C_FIELD(phi_r29, void ***, 0x1F4);
            if (temp_r3_52 != NULL) {
                temp_r4_22 = *temp_r3_52;
                M2C_FIELD(temp_r4_22, M2C_UNK (**)(void *), 0xC)(temp_r4_22);
            }
            temp_r3_53 = M2C_FIELD(phi_r29, u32 *, 0x40);
            if ((temp_r3_53 != 0) && (fn_801D71A0(temp_r3_53) != 0)) {
                fn_801E0538((s32) ((u8 *)&lbl_8021B150 + 0xE4), (s32) (u32) (u64) fn_801E3E14(-0x132));
            }
            phi_r24_7 = 0;
            phi_r4_8 = (s32) (u32) (u64) fn_801E5BFC((u32) (phi_r29 + 0x294));
            do {
                temp_r25_9 = ((0x1F - phi_r24_7) * 4) + 0x214;
                temp_r23_9 = *(phi_r29 + temp_r25_9);
                if (temp_r23_9 != 0U) {
                    if ((u32) M2C_FIELD(phi_r29, u32 *, 0x200) == 0U) {
                        temp_r3_54 = (int *) (fn_801E420C());
                        temp_r4_23 = (u32) M2C_FIELD(temp_r3_54, u64 (**)(s32, u32), 0x2C)(M2C_FIELD(temp_r3_54, s32 *, 0x30), temp_r23_9);
                        phi_r4_8 = (s32) temp_r4_23;
                        phi_r4_8 = (s32) temp_r4_23;
                    }
                    M2C_FIELD(phi_r29, s32 *, 0x210) = (s32) (M2C_FIELD(phi_r29, s32 *, 0x210) - 1);
                    *(phi_r29 + temp_r25_9) = 0;
                }
                temp_r24_9 = phi_r24_7 + 1;
                phi_r24_7 = temp_r24_9;
            } while (temp_r24_9 < 0x20);
            if ((s32) M2C_FIELD(phi_r29, s32 *, 0x210) != 0) {
                fn_801E0538((s32) ((u8 *)&lbl_8021B150 + 0x104), phi_r4_8);
            }
            memset(phi_r29, 0, 0x2B8);
            M2C_FIELD(phi_r29, s32 *, 4) = 0;
            M2C_FIELD(phi_r29, M2C_UNK **, 0) = &lbl_802981A8;
        }
        return 0U;
    }
    fn_801E0C84(phi_r29);
    fn_801DFB98(phi_r29);
    fn_801DFB40((s32) phi_r29);
    M2C_FIELD(phi_r29, s32 *, 4) = 1;
    return (u32) phi_r29;
}
