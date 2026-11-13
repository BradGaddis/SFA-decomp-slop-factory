#pragma ppc_unroll_factor_limit 1
#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern s32 fn_11_346C0();                               /* extern */
extern M2C_UNK fn_11_3846C();               /* extern */
extern s16 fn_11_3D840();                      /* extern */
extern s32 fn_11_3FA40();                          /* extern */
extern void fn_11_36FC8();
extern void fn_11_36FCC();
extern void fn_11_37118();
__declspec(section ".data") extern M2C_UNK lbl_11_data_1300;
__declspec(section ".data") extern const f32 lbl_11_rodata_14B0;
__declspec(section ".data") extern f32 lbl_11_rodata_14B4;
__declspec(section ".data") extern f32 lbl_11_rodata_14B8;
__declspec(section ".data") extern f32 lbl_11_rodata_14BC;
extern M2C_UNK lbl_80223460;
extern M2C_UNK lbl_802A2B50;
extern M2C_UNK lbl_802B2900;
extern u8 *lbl_80386450;

void fn_11_3607C(s32 arg0, s16 arg1, void *arg2, void *arg3, s32 arg4) {
    s16 temp_r0;
    s16 temp_r0_2;
    s16 temp_r3_10;
    s16 temp_r3_11;
    s16 temp_r3_12;
    s16 temp_r3_13;
    s16 temp_r3_14;
    s16 temp_r3_15;
    s16 temp_r3_16;
    s16 temp_r3_17;
    s16 temp_r3_18;
    s16 temp_r3_19;
    s16 temp_r3_20;
    s16 temp_r3_21;
    s16 temp_r3_22;
    s16 temp_r3_23;
    s16 temp_r3_24;
    s16 temp_r3_25;
    s16 temp_r3_26;
    s16 temp_r3_27;
    s16 temp_r3_28;
    s16 temp_r3_29;
    s16 temp_r3_2;
    s16 temp_r3_30;
    s16 temp_r3_31;
    s16 temp_r3_32;
    s16 temp_r3_33;
    s16 temp_r3_34;
    s16 temp_r3_5;
    s16 temp_r3_6;
    s16 temp_r3_7;
    s16 temp_r3_8;
    s16 temp_r3_9;
    s16 temp_r4_2;
    s32 temp_ctr;
    s32 temp_ctr_10;
    s32 temp_ctr_2;
    s32 temp_ctr_3;
    s32 temp_ctr_4;
    s32 temp_ctr_5;
    s32 temp_ctr_6;
    s32 temp_ctr_7;
    s32 temp_ctr_8;
    s32 temp_ctr_9;
    u32 temp_r3;
    u32 temp_ret;
    u8 temp_r3_3;
    u8 temp_r3_4;
    void *temp_r4;
    u8 *temp_r5;
    u8 *temp_r5_10;
    u8 *temp_r5_11;
    u8 *temp_r5_2;
    u8 *temp_r5_3;
    u8 *temp_r5_4;
    u8 *temp_r5_5;
    u8 *temp_r5_6;
    u8 *temp_r5_7;
    u8 *temp_r5_8;
    u8 *temp_r5_9;
    s32 phi_r3;
    u8 *phi_r5;
    u8 *phi_r4;
    s32 phi_ctr;
    s16 phi_r3_2;
    u8 *phi_r5_2;
    u8 *phi_r4_2;
    s32 phi_ctr_2;
    s16 phi_r3_3;
    u8 *phi_r5_3;
    u8 *phi_r4_3;
    s32 phi_ctr_3;
    s16 phi_r3_4;
    u8 *phi_r5_4;
    u8 *phi_r4_4;
    s32 phi_ctr_4;
    s16 phi_r3_5;
    u8 *phi_r5_5;
    u8 *phi_r4_5;
    s32 phi_ctr_5;
    s16 phi_r3_6;
    u8 *phi_r5_6;
    u8 *phi_r4_6;
    s32 phi_ctr_6;
    s16 phi_r3_7;
    u8 *phi_r5_7;
    u8 *phi_r4_7;
    s32 phi_ctr_7;
    s16 phi_r3_8;
    u8 *phi_r5_8;
    u8 *phi_r4_8;
    s32 phi_ctr_8;
    s16 phi_r3_9;
    u8 *phi_r5_9;
    u8 *phi_r4_9;
    s32 phi_ctr_9;
    s16 phi_r3_10;
    u8 *phi_r5_10;
    u8 *phi_r4_10;
    s32 phi_ctr_10;
    s16 phi_r3_11;
    s16 phi_r3_12;
    s16 phi_r3_13;
    s16 phi_r3_14;
    s16 phi_r3_15;
    s16 phi_r3_16;
    s16 phi_r3_17;
    s16 phi_r3_18;
    s16 phi_r3_19;
    s16 phi_r3_20;
    s16 phi_r3_21;

    phi_r3 = arg0;
    if ((void *) lbl_80386450 != NULL) {
        phi_r3 = M2C_FIELD(lbl_80386450, s32 *, 0x10C);
    }
    temp_ret = fn_8003D1D4((s32) &lbl_802B2900, phi_r3, -1, 0x3D0);
    temp_r3 = temp_ret;
    if (temp_r3 != 0) {
        fn_8001FBCC(temp_r3, -1U, (*( f32 *)(void *)&(temp_ret)), ((s32)0));
        fn_80020288((s32) temp_r3, 4);
        M2C_FIELD(temp_r3, M2C_UNK **, 0x20) = (int *) (&fn_11_37118);
        M2C_FIELD(temp_r3, M2C_UNK **, 0x2C) = (int *) (&fn_11_36FCC);
        M2C_FIELD(temp_r3, M2C_UNK **, 0x28) = (int *) (&fn_11_36FC8);
        M2C_FIELD(temp_r3, u16 *, 6) = (u16) (M2C_FIELD(temp_r3, u16 *, 6) | 1);
        M2C_FIELD(temp_r3, s16 *, 0x104) = arg1;
        M2C_FIELD(temp_r3, s16 *, 0xF4) = arg1;
        M2C_FIELD(temp_r3, s16 *, 0xDE) = 0;
        M2C_FIELD(temp_r3, s16 *, 0xE0) = 0;
        M2C_FIELD(temp_r3, f32 *, 0x80) = (f32) M2C_FIELD(arg2, f32 *, 0);
        M2C_FIELD(temp_r3, f32 *, 0x84) = (f32) M2C_FIELD(arg2, f32 *, 4);
        M2C_FIELD(temp_r3, f32 *, 0x88) = (f32) M2C_FIELD(arg2, f32 *, 8);
        M2C_FIELD(temp_r3, s32 *, 0x90) = (s32) M2C_FIELD(&lbl_802A2B50, s32 *, 0);
        M2C_FIELD(temp_r3, s32 *, 0x94) = (s32) M2C_FIELD(&lbl_802A2B50, s32 *, 4);
        M2C_FIELD(temp_r3, s32 *, 0x98) = (s32) M2C_FIELD(&lbl_802A2B50, s32 *, 8);
        M2C_FIELD(temp_r3, s32 *, 0x94) = (s32) M2C_FIELD(arg3, s32 *, 4);
        M2C_FIELD(temp_r3, s16 *, 0x138) = (s16) M2C_FIELD(arg3, s32 *, 0);
        M2C_FIELD(temp_r3, s16 *, 0x13A) = (s16) M2C_FIELD(arg3, s32 *, 4);
        M2C_FIELD(temp_r3, s16 *, 0x13C) = (s16) M2C_FIELD(arg3, s32 *, 8);
        M2C_FIELD(temp_r3, f32 *, 0x9C) = (f32) M2C_FIELD(&lbl_80223460, f32 *, 0);
        M2C_FIELD(temp_r3, f32 *, 0xA0) = (f32) M2C_FIELD(&lbl_80223460, f32 *, 4);
        M2C_FIELD(temp_r3, f32 *, 0xA4) = (f32) M2C_FIELD(&lbl_80223460, f32 *, 8);
        M2C_FIELD(temp_r3, f32 *, 0x108) = (f32) lbl_11_rodata_14B0;
        M2C_FIELD(temp_r3, f32 *, 0xE8) = (f32) lbl_11_rodata_14B0;
        M2C_FIELD(temp_r3, f32 *, 0x120) = (f32) lbl_11_rodata_14B0;
        if ((void *) lbl_80386450 != NULL) {
            temp_r3_2 = M2C_FIELD(temp_r3, s16 *, 0x104);
            if ((temp_r3_2 > 0) && (temp_r3_2 < 0x120)) {
                temp_r4 = temp_r3_2 + lbl_80386450;
                temp_r3_3 = M2C_FIELD(temp_r4, u8 *, 0x250);
                if (0xFFU > temp_r3_3) {
                    M2C_FIELD(temp_r4, u8 *, 0x250) = (u8) (temp_r3_3 + 1);
                    M2C_FIELD(lbl_80386450, s32 *, 0x490) = (s32) (M2C_FIELD(lbl_80386450, s32 *, 0x490) + 1);
                    if ((s32) M2C_FIELD(lbl_80386450, s32 *, 0x490) > 0x7530) {
                        M2C_FIELD(lbl_80386450, s32 *, 0x490) = 0;
                    }
                }
            } else {
                temp_r3_4 = M2C_FIELD(lbl_80386450, u8 *, 0x250);
                if (0xFFU > temp_r3_4) {
                    M2C_FIELD(lbl_80386450, u8 *, 0x250) = (u8) (temp_r3_4 + 1);
                }
            }
        }
        temp_r0 = M2C_FIELD(temp_r3, s16 *, 0x104);
        if (temp_r0 != 0x42) {
            if (temp_r0 < 0x42) {
                switch (temp_r0) {                  /* switch 1; irregular */
                case 0x34:                          /* switch 1 */
                    M2C_FIELD(temp_r3, s16 *, 0x100) = 0;
                    temp_r4_2 = M2C_FIELD(temp_r3, s16 *, 0x104);
                    phi_r3_8 = 0;
                    phi_r3_18 = 0;
                    if ((temp_r4_2 >= 0x40) && (temp_r4_2 <= 0x5F)) {
                        phi_r5_7 = (u8 *)&lbl_11_data_1300 + 0x308;
                        phi_r4_7 = (unsigned char *) (temp_r3 + 0x144);
                        phi_ctr_7 = 4;
loop_48:
                        M2C_FIELD(phi_r4_7, s32 *, 0) = (s32) M2C_FIELD(phi_r5_7, s32 *, 0);
                        M2C_FIELD(phi_r4_7, f32 *, 4) = (f32) M2C_FIELD(phi_r5_7, f32 *, 4);
                        M2C_FIELD(phi_r4_7, f32 *, 8) = (f32) M2C_FIELD(phi_r5_7, f32 *, 8);
                        M2C_FIELD(phi_r4_7, f32 *, 0xC) = (f32) M2C_FIELD(phi_r5_7, f32 *, 0xC);
                        M2C_FIELD(phi_r4_7, s16 *, 0x10) = (s16) M2C_FIELD(phi_r5_7, s16 *, 0x10);
                        M2C_FIELD(phi_r4_7, s16 *, 0x12) = (s16) M2C_FIELD(phi_r5_7, s16 *, 0x12);
                        M2C_FIELD(phi_r4_7, s16 *, 0x14) = (s16) M2C_FIELD(phi_r5_7, s16 *, 0x14);
                        if ((s32) M2C_FIELD(phi_r5_7, s32 *, 0) >= 0) {
                            temp_r3_5 = phi_r3_18 + 1;
                            M2C_FIELD(phi_r4_7, s32 *, 0x18) = (s32) M2C_FIELD(phi_r5_7, s32 *, 0x18);
                            M2C_FIELD(phi_r4_7, f32 *, 0x1C) = (f32) M2C_FIELD(phi_r5_7, f32 *, 0x1C);
                            M2C_FIELD(phi_r4_7, f32 *, 0x20) = (f32) M2C_FIELD(phi_r5_7, f32 *, 0x20);
                            M2C_FIELD(phi_r4_7, f32 *, 0x24) = (f32) M2C_FIELD(phi_r5_7, f32 *, 0x24);
                            M2C_FIELD(phi_r4_7, s16 *, 0x28) = (s16) M2C_FIELD(phi_r5_7, s16 *, 0x28);
                            M2C_FIELD(phi_r4_7, s16 *, 0x2A) = (s16) M2C_FIELD(phi_r5_7, s16 *, 0x2A);
                            M2C_FIELD(phi_r4_7, s16 *, 0x2C) = (s16) M2C_FIELD(phi_r5_7, s16 *, 0x2C);
                            temp_r5 = phi_r5_7 + 0x18;
                            phi_r3_8 = temp_r3_5;
                            if ((s32) M2C_FIELD(phi_r5_7, s32 *, 0x18) >= 0) {
                                temp_r3_6 = temp_r3_5 + 1;
                                M2C_FIELD(phi_r4_7, s32 *, 0x30) = (s32) M2C_FIELD(temp_r5, s32 *, 0x18);
                                M2C_FIELD(phi_r4_7, f32 *, 0x34) = (f32) M2C_FIELD(temp_r5, f32 *, 0x1C);
                                M2C_FIELD(phi_r4_7, f32 *, 0x38) = (f32) M2C_FIELD(temp_r5, f32 *, 0x20);
                                M2C_FIELD(phi_r4_7, f32 *, 0x3C) = (f32) M2C_FIELD(temp_r5, f32 *, 0x24);
                                M2C_FIELD(phi_r4_7, s16 *, 0x40) = (s16) M2C_FIELD(temp_r5, s16 *, 0x28);
                                M2C_FIELD(phi_r4_7, s16 *, 0x42) = (s16) M2C_FIELD(temp_r5, s16 *, 0x2A);
                                M2C_FIELD(phi_r4_7, s16 *, 0x44) = (s16) M2C_FIELD(temp_r5, s16 *, 0x2C);
                                phi_r3_8 = temp_r3_6;
                                if ((s32) M2C_FIELD(temp_r5, s32 *, 0x18) >= 0) {
                                    temp_r3_7 = temp_r3_6 + 1;
                                    temp_ctr = phi_ctr_7 - 1;
                                    phi_r5_7 = temp_r5 + 0x18 + 0x18;
                                    phi_r4_7 += 0x48;
                                    phi_ctr_7 = temp_ctr;
                                    phi_r3_8 = temp_r3_7;
                                    phi_r3_8 = temp_r3_7;
                                    phi_r3_18 = temp_r3_7;
                                    if (temp_ctr != 0) {
                                        goto loop_48;
                                    }
                                }
                            }
                        }
                        M2C_FIELD(temp_r3, s16 *, 0x126) = phi_r3_8;
                        if (fn_11_346C0(M2C_FIELD(temp_r3, s16 *, 0x104)) != 0) {
                            M2C_FIELD(temp_r3, f32 *, 0x120) = (f32) lbl_11_rodata_14B4;
                            fn_11_3846C(temp_r3, 7, &lbl_11_rodata_14B4);
                            return;
                        }
                        fn_11_3846C(temp_r3, 5);
                        return;
                    }
                    if (temp_r4_2 > 0) {
                        phi_r5_8 = (u8 *)&lbl_11_data_1300 + 0xC8;
                        phi_r4_8 = (unsigned char *) (temp_r3 + 0x144);
                        phi_ctr_8 = 4;
                        phi_r3_9 = 0;
                        phi_r3_19 = 0;
loop_57:
                        M2C_FIELD(phi_r4_8, s32 *, 0) = (s32) M2C_FIELD(phi_r5_8, s32 *, 0);
                        M2C_FIELD(phi_r4_8, f32 *, 4) = (f32) M2C_FIELD(phi_r5_8, f32 *, 4);
                        M2C_FIELD(phi_r4_8, f32 *, 8) = (f32) M2C_FIELD(phi_r5_8, f32 *, 8);
                        M2C_FIELD(phi_r4_8, f32 *, 0xC) = (f32) M2C_FIELD(phi_r5_8, f32 *, 0xC);
                        M2C_FIELD(phi_r4_8, s16 *, 0x10) = (s16) M2C_FIELD(phi_r5_8, s16 *, 0x10);
                        M2C_FIELD(phi_r4_8, s16 *, 0x12) = (s16) M2C_FIELD(phi_r5_8, s16 *, 0x12);
                        M2C_FIELD(phi_r4_8, s16 *, 0x14) = (s16) M2C_FIELD(phi_r5_8, s16 *, 0x14);
                        if ((s32) M2C_FIELD(phi_r5_8, s32 *, 0) >= 0) {
                            temp_r3_8 = phi_r3_19 + 1;
                            M2C_FIELD(phi_r4_8, s32 *, 0x18) = (s32) M2C_FIELD(phi_r5_8, s32 *, 0x18);
                            M2C_FIELD(phi_r4_8, f32 *, 0x1C) = (f32) M2C_FIELD(phi_r5_8, f32 *, 0x1C);
                            M2C_FIELD(phi_r4_8, f32 *, 0x20) = (f32) M2C_FIELD(phi_r5_8, f32 *, 0x20);
                            M2C_FIELD(phi_r4_8, f32 *, 0x24) = (f32) M2C_FIELD(phi_r5_8, f32 *, 0x24);
                            M2C_FIELD(phi_r4_8, s16 *, 0x28) = (s16) M2C_FIELD(phi_r5_8, s16 *, 0x28);
                            M2C_FIELD(phi_r4_8, s16 *, 0x2A) = (s16) M2C_FIELD(phi_r5_8, s16 *, 0x2A);
                            M2C_FIELD(phi_r4_8, s16 *, 0x2C) = (s16) M2C_FIELD(phi_r5_8, s16 *, 0x2C);
                            temp_r5_2 = phi_r5_8 + 0x18;
                            phi_r3_9 = temp_r3_8;
                            if ((s32) M2C_FIELD(phi_r5_8, s32 *, 0x18) >= 0) {
                                temp_r3_9 = temp_r3_8 + 1;
                                M2C_FIELD(phi_r4_8, s32 *, 0x30) = (s32) M2C_FIELD(temp_r5_2, s32 *, 0x18);
                                M2C_FIELD(phi_r4_8, f32 *, 0x34) = (f32) M2C_FIELD(temp_r5_2, f32 *, 0x1C);
                                M2C_FIELD(phi_r4_8, f32 *, 0x38) = (f32) M2C_FIELD(temp_r5_2, f32 *, 0x20);
                                M2C_FIELD(phi_r4_8, f32 *, 0x3C) = (f32) M2C_FIELD(temp_r5_2, f32 *, 0x24);
                                M2C_FIELD(phi_r4_8, s16 *, 0x40) = (s16) M2C_FIELD(temp_r5_2, s16 *, 0x28);
                                M2C_FIELD(phi_r4_8, s16 *, 0x42) = (s16) M2C_FIELD(temp_r5_2, s16 *, 0x2A);
                                M2C_FIELD(phi_r4_8, s16 *, 0x44) = (s16) M2C_FIELD(temp_r5_2, s16 *, 0x2C);
                                phi_r3_9 = temp_r3_9;
                                if ((s32) M2C_FIELD(temp_r5_2, s32 *, 0x18) >= 0) {
                                    temp_r3_10 = temp_r3_9 + 1;
                                    temp_ctr_2 = phi_ctr_8 - 1;
                                    phi_r5_8 = temp_r5_2 + 0x18 + 0x18;
                                    phi_r4_8 += 0x48;
                                    phi_ctr_8 = temp_ctr_2;
                                    phi_r3_9 = temp_r3_10;
                                    phi_r3_9 = temp_r3_10;
                                    phi_r3_19 = temp_r3_10;
                                    if (temp_ctr_2 != 0) {
                                        goto loop_57;
                                    }
                                }
                            }
                        }
                        M2C_FIELD(temp_r3, s16 *, 0x126) = phi_r3_9;
                        if (fn_11_346C0(M2C_FIELD(temp_r3, s16 *, 0x104)) != 0) {
                            M2C_FIELD(temp_r3, f32 *, 0x120) = (f32) lbl_11_rodata_14B4;
                            fn_11_3846C(temp_r3, 3, &lbl_11_rodata_14B4);
                            return;
                        }
                        fn_11_3846C(temp_r3, 1);
                        return;
                    }
                    if (temp_r4_2 < 0) {
                        temp_r0_2 = -temp_r4_2;
                        if (temp_r0_2 != 4) {
                            if (temp_r0_2 < 4) {
                                if (temp_r0_2 < 1) {

                                } else {
                                    phi_r5_9 = (u8 *)&lbl_11_data_1300 + 0xC8;
                                    phi_r4_9 = (unsigned char *) (temp_r3 + 0x144);
                                    phi_ctr_9 = 4;
                                    phi_r3_10 = 0;
                                    phi_r3_20 = 0;
loop_72:
                                    M2C_FIELD(phi_r4_9, s32 *, 0) = (s32) M2C_FIELD(phi_r5_9, s32 *, 0);
                                    M2C_FIELD(phi_r4_9, f32 *, 4) = (f32) M2C_FIELD(phi_r5_9, f32 *, 4);
                                    M2C_FIELD(phi_r4_9, f32 *, 8) = (f32) M2C_FIELD(phi_r5_9, f32 *, 8);
                                    M2C_FIELD(phi_r4_9, f32 *, 0xC) = (f32) M2C_FIELD(phi_r5_9, f32 *, 0xC);
                                    M2C_FIELD(phi_r4_9, s16 *, 0x10) = (s16) M2C_FIELD(phi_r5_9, s16 *, 0x10);
                                    M2C_FIELD(phi_r4_9, s16 *, 0x12) = (s16) M2C_FIELD(phi_r5_9, s16 *, 0x12);
                                    M2C_FIELD(phi_r4_9, s16 *, 0x14) = (s16) M2C_FIELD(phi_r5_9, s16 *, 0x14);
                                    if ((s32) M2C_FIELD(phi_r5_9, s32 *, 0) >= 0) {
                                        temp_r3_11 = phi_r3_20 + 1;
                                        M2C_FIELD(phi_r4_9, s32 *, 0x18) = (s32) M2C_FIELD(phi_r5_9, s32 *, 0x18);
                                        M2C_FIELD(phi_r4_9, f32 *, 0x1C) = (f32) M2C_FIELD(phi_r5_9, f32 *, 0x1C);
                                        M2C_FIELD(phi_r4_9, f32 *, 0x20) = (f32) M2C_FIELD(phi_r5_9, f32 *, 0x20);
                                        M2C_FIELD(phi_r4_9, f32 *, 0x24) = (f32) M2C_FIELD(phi_r5_9, f32 *, 0x24);
                                        M2C_FIELD(phi_r4_9, s16 *, 0x28) = (s16) M2C_FIELD(phi_r5_9, s16 *, 0x28);
                                        M2C_FIELD(phi_r4_9, s16 *, 0x2A) = (s16) M2C_FIELD(phi_r5_9, s16 *, 0x2A);
                                        M2C_FIELD(phi_r4_9, s16 *, 0x2C) = (s16) M2C_FIELD(phi_r5_9, s16 *, 0x2C);
                                        temp_r5_3 = phi_r5_9 + 0x18;
                                        phi_r3_10 = temp_r3_11;
                                        if ((s32) M2C_FIELD(phi_r5_9, s32 *, 0x18) >= 0) {
                                            temp_r3_12 = temp_r3_11 + 1;
                                            M2C_FIELD(phi_r4_9, s32 *, 0x30) = (s32) M2C_FIELD(temp_r5_3, s32 *, 0x18);
                                            M2C_FIELD(phi_r4_9, f32 *, 0x34) = (f32) M2C_FIELD(temp_r5_3, f32 *, 0x1C);
                                            M2C_FIELD(phi_r4_9, f32 *, 0x38) = (f32) M2C_FIELD(temp_r5_3, f32 *, 0x20);
                                            M2C_FIELD(phi_r4_9, f32 *, 0x3C) = (f32) M2C_FIELD(temp_r5_3, f32 *, 0x24);
                                            M2C_FIELD(phi_r4_9, s16 *, 0x40) = (s16) M2C_FIELD(temp_r5_3, s16 *, 0x28);
                                            M2C_FIELD(phi_r4_9, s16 *, 0x42) = (s16) M2C_FIELD(temp_r5_3, s16 *, 0x2A);
                                            M2C_FIELD(phi_r4_9, s16 *, 0x44) = (s16) M2C_FIELD(temp_r5_3, s16 *, 0x2C);
                                            phi_r3_10 = temp_r3_12;
                                            if ((s32) M2C_FIELD(temp_r5_3, s32 *, 0x18) >= 0) {
                                                temp_r3_13 = temp_r3_12 + 1;
                                                temp_ctr_3 = phi_ctr_9 - 1;
                                                phi_r5_9 = temp_r5_3 + 0x18 + 0x18;
                                                phi_r4_9 += 0x48;
                                                phi_ctr_9 = temp_ctr_3;
                                                phi_r3_10 = temp_r3_13;
                                                phi_r3_10 = temp_r3_13;
                                                phi_r3_20 = temp_r3_13;
                                                if (temp_ctr_3 != 0) {
                                                    goto loop_72;
                                                }
                                            }
                                        }
                                    }
                                    M2C_FIELD(temp_r3, s16 *, 0x126) = phi_r3_10;
                                }
                            } else if (temp_r0_2 < 8) {
                                phi_r5_10 = (u8 *)&lbl_11_data_1300 + 0x308;
                                phi_r4_10 = (unsigned char *) (temp_r3 + 0x144);
                                phi_ctr_10 = 4;
                                phi_r3_11 = 0;
                                phi_r3_21 = 0;
loop_78:
                                M2C_FIELD(phi_r4_10, s32 *, 0) = (s32) M2C_FIELD(phi_r5_10, s32 *, 0);
                                M2C_FIELD(phi_r4_10, f32 *, 4) = (f32) M2C_FIELD(phi_r5_10, f32 *, 4);
                                M2C_FIELD(phi_r4_10, f32 *, 8) = (f32) M2C_FIELD(phi_r5_10, f32 *, 8);
                                M2C_FIELD(phi_r4_10, f32 *, 0xC) = (f32) M2C_FIELD(phi_r5_10, f32 *, 0xC);
                                M2C_FIELD(phi_r4_10, s16 *, 0x10) = (s16) M2C_FIELD(phi_r5_10, s16 *, 0x10);
                                M2C_FIELD(phi_r4_10, s16 *, 0x12) = (s16) M2C_FIELD(phi_r5_10, s16 *, 0x12);
                                M2C_FIELD(phi_r4_10, s16 *, 0x14) = (s16) M2C_FIELD(phi_r5_10, s16 *, 0x14);
                                if ((s32) M2C_FIELD(phi_r5_10, s32 *, 0) >= 0) {
                                    temp_r3_14 = phi_r3_21 + 1;
                                    M2C_FIELD(phi_r4_10, s32 *, 0x18) = (s32) M2C_FIELD(phi_r5_10, s32 *, 0x18);
                                    M2C_FIELD(phi_r4_10, f32 *, 0x1C) = (f32) M2C_FIELD(phi_r5_10, f32 *, 0x1C);
                                    M2C_FIELD(phi_r4_10, f32 *, 0x20) = (f32) M2C_FIELD(phi_r5_10, f32 *, 0x20);
                                    M2C_FIELD(phi_r4_10, f32 *, 0x24) = (f32) M2C_FIELD(phi_r5_10, f32 *, 0x24);
                                    M2C_FIELD(phi_r4_10, s16 *, 0x28) = (s16) M2C_FIELD(phi_r5_10, s16 *, 0x28);
                                    M2C_FIELD(phi_r4_10, s16 *, 0x2A) = (s16) M2C_FIELD(phi_r5_10, s16 *, 0x2A);
                                    M2C_FIELD(phi_r4_10, s16 *, 0x2C) = (s16) M2C_FIELD(phi_r5_10, s16 *, 0x2C);
                                    temp_r5_4 = phi_r5_10 + 0x18;
                                    phi_r3_11 = temp_r3_14;
                                    if ((s32) M2C_FIELD(phi_r5_10, s32 *, 0x18) >= 0) {
                                        temp_r3_15 = temp_r3_14 + 1;
                                        M2C_FIELD(phi_r4_10, s32 *, 0x30) = (s32) M2C_FIELD(temp_r5_4, s32 *, 0x18);
                                        M2C_FIELD(phi_r4_10, f32 *, 0x34) = (f32) M2C_FIELD(temp_r5_4, f32 *, 0x1C);
                                        M2C_FIELD(phi_r4_10, f32 *, 0x38) = (f32) M2C_FIELD(temp_r5_4, f32 *, 0x20);
                                        M2C_FIELD(phi_r4_10, f32 *, 0x3C) = (f32) M2C_FIELD(temp_r5_4, f32 *, 0x24);
                                        M2C_FIELD(phi_r4_10, s16 *, 0x40) = (s16) M2C_FIELD(temp_r5_4, s16 *, 0x28);
                                        M2C_FIELD(phi_r4_10, s16 *, 0x42) = (s16) M2C_FIELD(temp_r5_4, s16 *, 0x2A);
                                        M2C_FIELD(phi_r4_10, s16 *, 0x44) = (s16) M2C_FIELD(temp_r5_4, s16 *, 0x2C);
                                        phi_r3_11 = temp_r3_15;
                                        if ((s32) M2C_FIELD(temp_r5_4, s32 *, 0x18) >= 0) {
                                            temp_r3_16 = temp_r3_15 + 1;
                                            temp_ctr_4 = phi_ctr_10 - 1;
                                            phi_r5_10 = temp_r5_4 + 0x18 + 0x18;
                                            phi_r4_10 += 0x48;
                                            phi_ctr_10 = temp_ctr_4;
                                            phi_r3_11 = temp_r3_16;
                                            phi_r3_11 = temp_r3_16;
                                            phi_r3_21 = temp_r3_16;
                                            if (temp_ctr_4 != 0) {
                                                goto loop_78;
                                            }
                                        }
                                    }
                                }
                                M2C_FIELD(temp_r3, s16 *, 0x126) = phi_r3_11;
                            }
                        }
                        fn_11_3846C(temp_r3, -M2C_FIELD(temp_r3, s16 *, 0x104));
                        return;
                    }
                    break;
                case 0x33:                          /* switch 1 */
                    phi_r5_2 = (u8 *)&lbl_11_data_1300 + 0x1E8;
                    phi_r4_2 = (unsigned char *) (temp_r3 + 0x144);
                    phi_ctr_2 = 4;
                    phi_r3_3 = 0;
                    phi_r3_13 = 0;
loop_91:
                    M2C_FIELD(phi_r4_2, s32 *, 0) = (s32) M2C_FIELD(phi_r5_2, s32 *, 0);
                    M2C_FIELD(phi_r4_2, f32 *, 4) = (f32) M2C_FIELD(phi_r5_2, f32 *, 4);
                    M2C_FIELD(phi_r4_2, f32 *, 8) = (f32) M2C_FIELD(phi_r5_2, f32 *, 8);
                    M2C_FIELD(phi_r4_2, f32 *, 0xC) = (f32) M2C_FIELD(phi_r5_2, f32 *, 0xC);
                    M2C_FIELD(phi_r4_2, s16 *, 0x10) = (s16) M2C_FIELD(phi_r5_2, s16 *, 0x10);
                    M2C_FIELD(phi_r4_2, s16 *, 0x12) = (s16) M2C_FIELD(phi_r5_2, s16 *, 0x12);
                    M2C_FIELD(phi_r4_2, s16 *, 0x14) = (s16) M2C_FIELD(phi_r5_2, s16 *, 0x14);
                    if ((s32) M2C_FIELD(phi_r5_2, s32 *, 0) >= 0) {
                        temp_r3_17 = phi_r3_13 + 1;
                        M2C_FIELD(phi_r4_2, s32 *, 0x18) = (s32) M2C_FIELD(phi_r5_2, s32 *, 0x18);
                        M2C_FIELD(phi_r4_2, f32 *, 0x1C) = (f32) M2C_FIELD(phi_r5_2, f32 *, 0x1C);
                        temp_r5_5 = phi_r5_2 + 0x18;
                        M2C_FIELD(phi_r4_2, f32 *, 0x20) = (f32) M2C_FIELD(phi_r5_2, f32 *, 0x20);
                        M2C_FIELD(phi_r4_2, f32 *, 0x24) = (f32) M2C_FIELD(temp_r5_5, f32 *, 0xC);
                        M2C_FIELD(phi_r4_2, s16 *, 0x28) = (s16) M2C_FIELD(temp_r5_5, s16 *, 0x10);
                        M2C_FIELD(phi_r4_2, s16 *, 0x2A) = (s16) M2C_FIELD(temp_r5_5, s16 *, 0x12);
                        M2C_FIELD(phi_r4_2, s16 *, 0x2C) = (s16) M2C_FIELD(temp_r5_5, s16 *, 0x14);
                        phi_r3_3 = temp_r3_17;
                        if ((s32) M2C_FIELD(phi_r5_2, s32 *, 0x18) >= 0) {
                            temp_r3_18 = temp_r3_17 + 1;
                            M2C_FIELD(phi_r4_2, s32 *, 0x30) = (s32) M2C_FIELD(temp_r5_5, s32 *, 0x18);
                            M2C_FIELD(phi_r4_2, f32 *, 0x34) = (f32) M2C_FIELD(temp_r5_5, f32 *, 0x1C);
                            temp_r5_6 = temp_r5_5 + 0x18;
                            M2C_FIELD(phi_r4_2, f32 *, 0x38) = (f32) M2C_FIELD(temp_r5_5, f32 *, 0x20);
                            M2C_FIELD(phi_r4_2, f32 *, 0x3C) = (f32) M2C_FIELD(temp_r5_6, f32 *, 0xC);
                            M2C_FIELD(phi_r4_2, s16 *, 0x40) = (s16) M2C_FIELD(temp_r5_6, s16 *, 0x10);
                            M2C_FIELD(phi_r4_2, s16 *, 0x42) = (s16) M2C_FIELD(temp_r5_6, s16 *, 0x12);
                            M2C_FIELD(phi_r4_2, s16 *, 0x44) = (s16) M2C_FIELD(temp_r5_6, s16 *, 0x14);
                            phi_r3_3 = temp_r3_18;
                            if ((s32) M2C_FIELD(temp_r5_5, s32 *, 0x18) >= 0) {
                                temp_r3_19 = temp_r3_18 + 1;
                                temp_ctr_5 = phi_ctr_2 - 1;
                                phi_r5_2 = temp_r5_6 + 0x18;
                                phi_r4_2 += 0x48;
                                phi_ctr_2 = temp_ctr_5;
                                phi_r3_3 = temp_r3_19;
                                phi_r3_3 = temp_r3_19;
                                phi_r3_13 = temp_r3_19;
                                if (temp_ctr_5 != 0) {
                                    goto loop_91;
                                }
                            }
                        }
                    }
                    M2C_FIELD(temp_r3, s16 *, 0x126) = phi_r3_3;
                    fn_11_3846C(temp_r3, 9);
                    M2C_FIELD(temp_r3, s16 *, 0x100) = 0;
                    return;
                case 0x23:                          /* switch 1 */
                    phi_r5 = (u8 *)&lbl_11_data_1300 + 8;
                    phi_r4 = (unsigned char *) (temp_r3 + 0x144);
                    phi_ctr = 4;
                    phi_r3_2 = 0;
                    phi_r3_12 = 0;
loop_109:
                    M2C_FIELD(phi_r4, s32 *, 0) = (s32) M2C_FIELD(phi_r5, s32 *, 0);
                    M2C_FIELD(phi_r4, f32 *, 4) = (f32) M2C_FIELD(phi_r5, f32 *, 4);
                    M2C_FIELD(phi_r4, f32 *, 8) = (f32) M2C_FIELD(phi_r5, f32 *, 8);
                    M2C_FIELD(phi_r4, f32 *, 0xC) = (f32) M2C_FIELD(phi_r5, f32 *, 0xC);
                    M2C_FIELD(phi_r4, s16 *, 0x10) = (s16) M2C_FIELD(phi_r5, s16 *, 0x10);
                    M2C_FIELD(phi_r4, s16 *, 0x12) = (s16) M2C_FIELD(phi_r5, s16 *, 0x12);
                    M2C_FIELD(phi_r4, s16 *, 0x14) = (s16) M2C_FIELD(phi_r5, s16 *, 0x14);
                    if ((s32) M2C_FIELD(phi_r5, s32 *, 0) >= 0) {
                        temp_r3_20 = phi_r3_12 + 1;
                        M2C_FIELD(phi_r4, s32 *, 0x18) = (s32) M2C_FIELD(phi_r5, s32 *, 0x18);
                        M2C_FIELD(phi_r4, f32 *, 0x1C) = (f32) M2C_FIELD(phi_r5, f32 *, 0x1C);
                        M2C_FIELD(phi_r4, f32 *, 0x20) = (f32) M2C_FIELD(phi_r5, f32 *, 0x20);
                        M2C_FIELD(phi_r4, f32 *, 0x24) = (f32) M2C_FIELD(phi_r5, f32 *, 0x24);
                        M2C_FIELD(phi_r4, s16 *, 0x28) = (s16) M2C_FIELD(phi_r5, s16 *, 0x28);
                        M2C_FIELD(phi_r4, s16 *, 0x2A) = (s16) M2C_FIELD(phi_r5, s16 *, 0x2A);
                        M2C_FIELD(phi_r4, s16 *, 0x2C) = (s16) M2C_FIELD(phi_r5, s16 *, 0x2C);
                        temp_r5_7 = phi_r5 + 0x18;
                        phi_r3_2 = temp_r3_20;
                        if ((s32) M2C_FIELD(phi_r5, s32 *, 0x18) >= 0) {
                            temp_r3_21 = temp_r3_20 + 1;
                            M2C_FIELD(phi_r4, s32 *, 0x30) = (s32) M2C_FIELD(temp_r5_7, s32 *, 0x18);
                            M2C_FIELD(phi_r4, f32 *, 0x34) = (f32) M2C_FIELD(temp_r5_7, f32 *, 0x1C);
                            M2C_FIELD(phi_r4, f32 *, 0x38) = (f32) M2C_FIELD(temp_r5_7, f32 *, 0x20);
                            M2C_FIELD(phi_r4, f32 *, 0x3C) = (f32) M2C_FIELD(temp_r5_7, f32 *, 0x24);
                            M2C_FIELD(phi_r4, s16 *, 0x40) = (s16) M2C_FIELD(temp_r5_7, s16 *, 0x28);
                            M2C_FIELD(phi_r4, s16 *, 0x42) = (s16) M2C_FIELD(temp_r5_7, s16 *, 0x2A);
                            M2C_FIELD(phi_r4, s16 *, 0x44) = (s16) M2C_FIELD(temp_r5_7, s16 *, 0x2C);
                            phi_r3_2 = temp_r3_21;
                            if ((s32) M2C_FIELD(temp_r5_7, s32 *, 0x18) >= 0) {
                                temp_r3_22 = temp_r3_21 + 1;
                                temp_ctr_6 = phi_ctr - 1;
                                phi_r5 = temp_r5_7 + 0x18 + 0x18;
                                phi_r4 += 0x48;
                                phi_ctr = temp_ctr_6;
                                phi_r3_2 = temp_r3_22;
                                phi_r3_2 = temp_r3_22;
                                phi_r3_12 = temp_r3_22;
                                if (temp_ctr_6 != 0) {
                                    goto loop_109;
                                }
                            }
                        }
                    }
                    M2C_FIELD(temp_r3, s16 *, 0x126) = phi_r3_2;
                    M2C_FIELD(temp_r3, s16 *, 0x100) = 3;
                    return;
                case 0x3D:                          /* switch 1 */
                case 0x38:                          /* switch 1 */
                    phi_r5_3 = (u8 *)&lbl_11_data_1300 + 0xC8;
                    phi_r4_3 = (unsigned char *) (temp_r3 + 0x144);
                    phi_ctr_3 = 4;
                    phi_r3_4 = 0;
                    phi_r3_14 = 0;
loop_115:
                    M2C_FIELD(phi_r4_3, s32 *, 0) = (s32) M2C_FIELD(phi_r5_3, s32 *, 0);
                    M2C_FIELD(phi_r4_3, f32 *, 4) = (f32) M2C_FIELD(phi_r5_3, f32 *, 4);
                    M2C_FIELD(phi_r4_3, f32 *, 8) = (f32) M2C_FIELD(phi_r5_3, f32 *, 8);
                    M2C_FIELD(phi_r4_3, f32 *, 0xC) = (f32) M2C_FIELD(phi_r5_3, f32 *, 0xC);
                    M2C_FIELD(phi_r4_3, s16 *, 0x10) = (s16) M2C_FIELD(phi_r5_3, s16 *, 0x10);
                    M2C_FIELD(phi_r4_3, s16 *, 0x12) = (s16) M2C_FIELD(phi_r5_3, s16 *, 0x12);
                    M2C_FIELD(phi_r4_3, s16 *, 0x14) = (s16) M2C_FIELD(phi_r5_3, s16 *, 0x14);
                    if ((s32) M2C_FIELD(phi_r5_3, s32 *, 0) >= 0) {
                        temp_r3_23 = phi_r3_14 + 1;
                        M2C_FIELD(phi_r4_3, s32 *, 0x18) = (s32) M2C_FIELD(phi_r5_3, s32 *, 0x18);
                        M2C_FIELD(phi_r4_3, f32 *, 0x1C) = (f32) M2C_FIELD(phi_r5_3, f32 *, 0x1C);
                        M2C_FIELD(phi_r4_3, f32 *, 0x20) = (f32) M2C_FIELD(phi_r5_3, f32 *, 0x20);
                        M2C_FIELD(phi_r4_3, f32 *, 0x24) = (f32) M2C_FIELD(phi_r5_3, f32 *, 0x24);
                        M2C_FIELD(phi_r4_3, s16 *, 0x28) = (s16) M2C_FIELD(phi_r5_3, s16 *, 0x28);
                        M2C_FIELD(phi_r4_3, s16 *, 0x2A) = (s16) M2C_FIELD(phi_r5_3, s16 *, 0x2A);
                        M2C_FIELD(phi_r4_3, s16 *, 0x2C) = (s16) M2C_FIELD(phi_r5_3, s16 *, 0x2C);
                        temp_r5_8 = phi_r5_3 + 0x18;
                        phi_r3_4 = temp_r3_23;
                        if ((s32) M2C_FIELD(phi_r5_3, s32 *, 0x18) >= 0) {
                            temp_r3_24 = temp_r3_23 + 1;
                            M2C_FIELD(phi_r4_3, s32 *, 0x30) = (s32) M2C_FIELD(temp_r5_8, s32 *, 0x18);
                            M2C_FIELD(phi_r4_3, f32 *, 0x34) = (f32) M2C_FIELD(temp_r5_8, f32 *, 0x1C);
                            M2C_FIELD(phi_r4_3, f32 *, 0x38) = (f32) M2C_FIELD(temp_r5_8, f32 *, 0x20);
                            M2C_FIELD(phi_r4_3, f32 *, 0x3C) = (f32) M2C_FIELD(temp_r5_8, f32 *, 0x24);
                            M2C_FIELD(phi_r4_3, s16 *, 0x40) = (s16) M2C_FIELD(temp_r5_8, s16 *, 0x28);
                            M2C_FIELD(phi_r4_3, s16 *, 0x42) = (s16) M2C_FIELD(temp_r5_8, s16 *, 0x2A);
                            M2C_FIELD(phi_r4_3, s16 *, 0x44) = (s16) M2C_FIELD(temp_r5_8, s16 *, 0x2C);
                            phi_r3_4 = temp_r3_24;
                            if ((s32) M2C_FIELD(temp_r5_8, s32 *, 0x18) >= 0) {
                                temp_r3_25 = temp_r3_24 + 1;
                                temp_ctr_7 = phi_ctr_3 - 1;
                                phi_r5_3 = temp_r5_8 + 0x18 + 0x18;
                                phi_r4_3 += 0x48;
                                phi_ctr_3 = temp_ctr_7;
                                phi_r3_4 = temp_r3_25;
                                phi_r3_4 = temp_r3_25;
                                phi_r3_14 = temp_r3_25;
                                if (temp_ctr_7 != 0) {
                                    goto loop_115;
                                }
                            }
                        }
                    }
                    M2C_FIELD(temp_r3, s16 *, 0x126) = phi_r3_4;
                    fn_11_3846C(temp_r3, 3);
                    M2C_FIELD(temp_r3, s16 *, 0x100) = 0;
                    return;
                case 0x3C:                          /* switch 1 */
                case 0x32:                          /* switch 1 */
                    fn_11_3846C(temp_r3, 0xD);
                    M2C_FIELD(temp_r3, s16 *, 0x100) = 0;
                    return;
                default:                            /* switch 1 */
                    fn_11_3846C(temp_r3, 3);
                    if (arg4 == 0) {
                        M2C_FIELD(temp_r3, s16 *, 0x124) = fn_11_3D840(M2C_FIELD(temp_r3, s16 *, 0x104), 0);
                        M2C_FIELD(temp_r3, s32 *, 0x140) = fn_11_3FA40(temp_r3, M2C_FIELD(temp_r3, s16 *, 0x104));
                        fn_80094D18(M2C_FIELD(temp_r3, s32 *, 0x140) + 0x40, 0xD, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                        M2C_FIELD(temp_r3, s32 *, 0x128) = 3;
                        M2C_FIELD(temp_r3, s16 *, 0x100) = 7;
                        return;
                    }
                    M2C_FIELD(temp_r3, s16 *, 0x100) = 0;
                    return;
                case 0x35:                          /* switch 1 */
                    M2C_FIELD(temp_r3, s16 *, 0x100) = 0xD;
                    M2C_FIELD(temp_r3, s32 *, 0x128) = 3;
                    return;
                }
            } else {
                switch (temp_r0) {                  /* switch 2; irregular */
                case 0xE1:                          /* switch 2 */
                    phi_r5_6 = (u8 *)&lbl_11_data_1300 + 0x1E8;
                    phi_r4_6 = (unsigned char *) (temp_r3 + 0x144);
                    phi_ctr_6 = 4;
                    phi_r3_7 = 0;
                    phi_r3_17 = 0;
loop_85:
                    M2C_FIELD(phi_r4_6, s32 *, 0) = (s32) M2C_FIELD(phi_r5_6, s32 *, 0);
                    M2C_FIELD(phi_r4_6, f32 *, 4) = (f32) M2C_FIELD(phi_r5_6, f32 *, 4);
                    M2C_FIELD(phi_r4_6, f32 *, 8) = (f32) M2C_FIELD(phi_r5_6, f32 *, 8);
                    M2C_FIELD(phi_r4_6, f32 *, 0xC) = (f32) M2C_FIELD(phi_r5_6, f32 *, 0xC);
                    M2C_FIELD(phi_r4_6, s16 *, 0x10) = (s16) M2C_FIELD(phi_r5_6, s16 *, 0x10);
                    M2C_FIELD(phi_r4_6, s16 *, 0x12) = (s16) M2C_FIELD(phi_r5_6, s16 *, 0x12);
                    M2C_FIELD(phi_r4_6, s16 *, 0x14) = (s16) M2C_FIELD(phi_r5_6, s16 *, 0x14);
                    if ((s32) M2C_FIELD(phi_r5_6, s32 *, 0) >= 0) {
                        temp_r3_26 = phi_r3_17 + 1;
                        M2C_FIELD(phi_r4_6, s32 *, 0x18) = (s32) M2C_FIELD(phi_r5_6, s32 *, 0x18);
                        M2C_FIELD(phi_r4_6, f32 *, 0x1C) = (f32) M2C_FIELD(phi_r5_6, f32 *, 0x1C);
                        M2C_FIELD(phi_r4_6, f32 *, 0x20) = (f32) M2C_FIELD(phi_r5_6, f32 *, 0x20);
                        M2C_FIELD(phi_r4_6, f32 *, 0x24) = (f32) M2C_FIELD(phi_r5_6, f32 *, 0x24);
                        M2C_FIELD(phi_r4_6, s16 *, 0x28) = (s16) M2C_FIELD(phi_r5_6, s16 *, 0x28);
                        M2C_FIELD(phi_r4_6, s16 *, 0x2A) = (s16) M2C_FIELD(phi_r5_6, s16 *, 0x2A);
                        M2C_FIELD(phi_r4_6, s16 *, 0x2C) = (s16) M2C_FIELD(phi_r5_6, s16 *, 0x2C);
                        temp_r5_9 = phi_r5_6 + 0x18;
                        phi_r3_7 = temp_r3_26;
                        if ((s32) M2C_FIELD(phi_r5_6, s32 *, 0x18) >= 0) {
                            temp_r3_27 = temp_r3_26 + 1;
                            M2C_FIELD(phi_r4_6, s32 *, 0x30) = (s32) M2C_FIELD(temp_r5_9, s32 *, 0x18);
                            M2C_FIELD(phi_r4_6, f32 *, 0x34) = (f32) M2C_FIELD(temp_r5_9, f32 *, 0x1C);
                            M2C_FIELD(phi_r4_6, f32 *, 0x38) = (f32) M2C_FIELD(temp_r5_9, f32 *, 0x20);
                            M2C_FIELD(phi_r4_6, f32 *, 0x3C) = (f32) M2C_FIELD(temp_r5_9, f32 *, 0x24);
                            M2C_FIELD(phi_r4_6, s16 *, 0x40) = (s16) M2C_FIELD(temp_r5_9, s16 *, 0x28);
                            M2C_FIELD(phi_r4_6, s16 *, 0x42) = (s16) M2C_FIELD(temp_r5_9, s16 *, 0x2A);
                            M2C_FIELD(phi_r4_6, s16 *, 0x44) = (s16) M2C_FIELD(temp_r5_9, s16 *, 0x2C);
                            phi_r3_7 = temp_r3_27;
                            if ((s32) M2C_FIELD(temp_r5_9, s32 *, 0x18) >= 0) {
                                temp_r3_28 = temp_r3_27 + 1;
                                temp_ctr_8 = phi_ctr_6 - 1;
                                phi_r5_6 = temp_r5_9 + 0x18 + 0x18;
                                phi_r4_6 += 0x48;
                                phi_ctr_6 = temp_ctr_8;
                                phi_r3_7 = temp_r3_28;
                                phi_r3_7 = temp_r3_28;
                                phi_r3_17 = temp_r3_28;
                                if (temp_ctr_8 != 0) {
                                    goto loop_85;
                                }
                            }
                        }
                    }
                    M2C_FIELD(temp_r3, s16 *, 0x126) = phi_r3_7;
                    fn_11_3846C(temp_r3, 0xB);
                    M2C_FIELD(temp_r3, s16 *, 0x100) = 0;
                    return;
                case 0x45:                          /* switch 2 */
                    fn_11_3846C(temp_r3, 5);
                    phi_r5_4 = (u8 *)&lbl_11_data_1300 + 0x68;
                    phi_r4_4 = (unsigned char *) (temp_r3 + 0x144);
                    phi_ctr_4 = 4;
                    phi_r3_5 = 0;
                    phi_r3_15 = 0;
loop_97:
                    M2C_FIELD(phi_r4_4, s32 *, 0) = (s32) M2C_FIELD(phi_r5_4, s32 *, 0);
                    M2C_FIELD(phi_r4_4, f32 *, 4) = (f32) M2C_FIELD(phi_r5_4, f32 *, 4);
                    M2C_FIELD(phi_r4_4, f32 *, 8) = (f32) M2C_FIELD(phi_r5_4, f32 *, 8);
                    M2C_FIELD(phi_r4_4, f32 *, 0xC) = (f32) M2C_FIELD(phi_r5_4, f32 *, 0xC);
                    M2C_FIELD(phi_r4_4, s16 *, 0x10) = (s16) M2C_FIELD(phi_r5_4, s16 *, 0x10);
                    M2C_FIELD(phi_r4_4, s16 *, 0x12) = (s16) M2C_FIELD(phi_r5_4, s16 *, 0x12);
                    M2C_FIELD(phi_r4_4, s16 *, 0x14) = (s16) M2C_FIELD(phi_r5_4, s16 *, 0x14);
                    if ((s32) M2C_FIELD(phi_r5_4, s32 *, 0) >= 0) {
                        temp_r3_29 = phi_r3_15 + 1;
                        M2C_FIELD(phi_r4_4, s32 *, 0x18) = (s32) M2C_FIELD(phi_r5_4, s32 *, 0x18);
                        M2C_FIELD(phi_r4_4, f32 *, 0x1C) = (f32) M2C_FIELD(phi_r5_4, f32 *, 0x1C);
                        M2C_FIELD(phi_r4_4, f32 *, 0x20) = (f32) M2C_FIELD(phi_r5_4, f32 *, 0x20);
                        M2C_FIELD(phi_r4_4, f32 *, 0x24) = (f32) M2C_FIELD(phi_r5_4, f32 *, 0x24);
                        M2C_FIELD(phi_r4_4, s16 *, 0x28) = (s16) M2C_FIELD(phi_r5_4, s16 *, 0x28);
                        M2C_FIELD(phi_r4_4, s16 *, 0x2A) = (s16) M2C_FIELD(phi_r5_4, s16 *, 0x2A);
                        M2C_FIELD(phi_r4_4, s16 *, 0x2C) = (s16) M2C_FIELD(phi_r5_4, s16 *, 0x2C);
                        temp_r5_10 = phi_r5_4 + 0x18;
                        phi_r3_5 = temp_r3_29;
                        if ((s32) M2C_FIELD(phi_r5_4, s32 *, 0x18) >= 0) {
                            temp_r3_30 = temp_r3_29 + 1;
                            M2C_FIELD(phi_r4_4, s32 *, 0x30) = (s32) M2C_FIELD(temp_r5_10, s32 *, 0x18);
                            M2C_FIELD(phi_r4_4, f32 *, 0x34) = (f32) M2C_FIELD(temp_r5_10, f32 *, 0x1C);
                            M2C_FIELD(phi_r4_4, f32 *, 0x38) = (f32) M2C_FIELD(temp_r5_10, f32 *, 0x20);
                            M2C_FIELD(phi_r4_4, f32 *, 0x3C) = (f32) M2C_FIELD(temp_r5_10, f32 *, 0x24);
                            M2C_FIELD(phi_r4_4, s16 *, 0x40) = (s16) M2C_FIELD(temp_r5_10, s16 *, 0x28);
                            M2C_FIELD(phi_r4_4, s16 *, 0x42) = (s16) M2C_FIELD(temp_r5_10, s16 *, 0x2A);
                            M2C_FIELD(phi_r4_4, s16 *, 0x44) = (s16) M2C_FIELD(temp_r5_10, s16 *, 0x2C);
                            phi_r3_5 = temp_r3_30;
                            if ((s32) M2C_FIELD(temp_r5_10, s32 *, 0x18) >= 0) {
                                temp_r3_31 = temp_r3_30 + 1;
                                temp_ctr_9 = phi_ctr_4 - 1;
                                phi_r5_4 = temp_r5_10 + 0x18 + 0x18;
                                phi_r4_4 += 0x48;
                                phi_ctr_4 = temp_ctr_9;
                                phi_r3_5 = temp_r3_31;
                                phi_r3_5 = temp_r3_31;
                                phi_r3_15 = temp_r3_31;
                                if (temp_ctr_9 != 0) {
                                    goto loop_97;
                                }
                            }
                        }
                    }
                    M2C_FIELD(temp_r3, s16 *, 0x126) = phi_r3_5;
                    M2C_FIELD(temp_r3, s16 *, 0x100) = 0;
                    return;
                case 0x4B:                          /* switch 2 */
                    fn_11_3846C(temp_r3, 5);
                    phi_r5_5 = (u8 *)&lbl_11_data_1300 + 0x548;
                    phi_r4_5 = (unsigned char *) (temp_r3 + 0x144);
                    phi_ctr_5 = 4;
                    phi_r3_6 = 0;
                    phi_r3_16 = 0;
loop_103:
                    M2C_FIELD(phi_r4_5, s32 *, 0) = (s32) M2C_FIELD(phi_r5_5, s32 *, 0);
                    M2C_FIELD(phi_r4_5, f32 *, 4) = (f32) M2C_FIELD(phi_r5_5, f32 *, 4);
                    M2C_FIELD(phi_r4_5, f32 *, 8) = (f32) M2C_FIELD(phi_r5_5, f32 *, 8);
                    M2C_FIELD(phi_r4_5, f32 *, 0xC) = (f32) M2C_FIELD(phi_r5_5, f32 *, 0xC);
                    M2C_FIELD(phi_r4_5, s16 *, 0x10) = (s16) M2C_FIELD(phi_r5_5, s16 *, 0x10);
                    M2C_FIELD(phi_r4_5, s16 *, 0x12) = (s16) M2C_FIELD(phi_r5_5, s16 *, 0x12);
                    M2C_FIELD(phi_r4_5, s16 *, 0x14) = (s16) M2C_FIELD(phi_r5_5, s16 *, 0x14);
                    if ((s32) M2C_FIELD(phi_r5_5, s32 *, 0) >= 0) {
                        temp_r3_32 = phi_r3_16 + 1;
                        M2C_FIELD(phi_r4_5, s32 *, 0x18) = (s32) M2C_FIELD(phi_r5_5, s32 *, 0x18);
                        M2C_FIELD(phi_r4_5, f32 *, 0x1C) = (f32) M2C_FIELD(phi_r5_5, f32 *, 0x1C);
                        M2C_FIELD(phi_r4_5, f32 *, 0x20) = (f32) M2C_FIELD(phi_r5_5, f32 *, 0x20);
                        M2C_FIELD(phi_r4_5, f32 *, 0x24) = (f32) M2C_FIELD(phi_r5_5, f32 *, 0x24);
                        M2C_FIELD(phi_r4_5, s16 *, 0x28) = (s16) M2C_FIELD(phi_r5_5, s16 *, 0x28);
                        M2C_FIELD(phi_r4_5, s16 *, 0x2A) = (s16) M2C_FIELD(phi_r5_5, s16 *, 0x2A);
                        M2C_FIELD(phi_r4_5, s16 *, 0x2C) = (s16) M2C_FIELD(phi_r5_5, s16 *, 0x2C);
                        temp_r5_11 = phi_r5_5 + 0x18;
                        phi_r3_6 = temp_r3_32;
                        if ((s32) M2C_FIELD(phi_r5_5, s32 *, 0x18) >= 0) {
                            temp_r3_33 = temp_r3_32 + 1;
                            M2C_FIELD(phi_r4_5, s32 *, 0x30) = (s32) M2C_FIELD(temp_r5_11, s32 *, 0x18);
                            M2C_FIELD(phi_r4_5, f32 *, 0x34) = (f32) M2C_FIELD(temp_r5_11, f32 *, 0x1C);
                            M2C_FIELD(phi_r4_5, f32 *, 0x38) = (f32) M2C_FIELD(temp_r5_11, f32 *, 0x20);
                            M2C_FIELD(phi_r4_5, f32 *, 0x3C) = (f32) M2C_FIELD(temp_r5_11, f32 *, 0x24);
                            M2C_FIELD(phi_r4_5, s16 *, 0x40) = (s16) M2C_FIELD(temp_r5_11, s16 *, 0x28);
                            M2C_FIELD(phi_r4_5, s16 *, 0x42) = (s16) M2C_FIELD(temp_r5_11, s16 *, 0x2A);
                            M2C_FIELD(phi_r4_5, s16 *, 0x44) = (s16) M2C_FIELD(temp_r5_11, s16 *, 0x2C);
                            phi_r3_6 = temp_r3_33;
                            if ((s32) M2C_FIELD(temp_r5_11, s32 *, 0x18) >= 0) {
                                temp_r3_34 = temp_r3_33 + 1;
                                temp_ctr_10 = phi_ctr_5 - 1;
                                phi_r5_5 = temp_r5_11 + 0x18 + 0x18;
                                phi_r4_5 += 0x48;
                                phi_ctr_5 = temp_ctr_10;
                                phi_r3_6 = temp_r3_34;
                                phi_r3_6 = temp_r3_34;
                                phi_r3_16 = temp_r3_34;
                                if (temp_ctr_10 != 0) {
                                    goto loop_103;
                                }
                            }
                        }
                    }
                    M2C_FIELD(temp_r3, s16 *, 0x126) = phi_r3_6;
                    M2C_FIELD(temp_r3, s16 *, 0x100) = 0;
                    return;
                default:                            /* switch 2 */
                    M2C_FIELD(temp_r3, f32 *, 0x10C) = (f32) lbl_11_rodata_14B0;
                    M2C_FIELD(temp_r3, s16 *, 0x100) = 0xA;
                    M2C_FIELD(temp_r3, s32 *, 0x128) = 0;
                    return;
                case 0x71:                          /* switch 2 */
                    M2C_FIELD(temp_r3, f32 *, 0x10C) = (f32) lbl_11_rodata_14B8;
                    M2C_FIELD(temp_r3, s16 *, 0x100) = 0xA;
                    M2C_FIELD(temp_r3, s32 *, 0x128) = 0;
                    return;
                case 0x72:                          /* switch 2 */
                    fn_11_3846C(temp_r3, 4);
                    M2C_FIELD(temp_r3, f32 *, 0x10C) = (f32) lbl_11_rodata_14BC;
                    M2C_FIELD(temp_r3, s16 *, 0x100) = 0xA;
                    M2C_FIELD(temp_r3, s32 *, 0x128) = 4;
                    break;
                }
            }
        } else {
            fn_11_3846C(temp_r3, 7);
            if (arg4 == 0) {
                M2C_FIELD(temp_r3, s16 *, 0x124) = fn_11_3D840(M2C_FIELD(temp_r3, s16 *, 0x104), 0);
                M2C_FIELD(temp_r3, s32 *, 0x140) = fn_11_3FA40(temp_r3, M2C_FIELD(temp_r3, s16 *, 0x104));
                fn_80094D18(M2C_FIELD(temp_r3, s32 *, 0x140) + 0x40, 8, ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                M2C_FIELD(temp_r3, s32 *, 0x128) = 7;
                M2C_FIELD(temp_r3, s16 *, 0x100) = 7;
                return;
            }
            M2C_FIELD(temp_r3, s16 *, 0x100) = 0;
        }
    }
}
