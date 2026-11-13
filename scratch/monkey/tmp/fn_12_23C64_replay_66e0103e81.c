#include "types.h"

extern M2C_UNK fn_12_29ACC();      /* extern */
extern M2C_UNK fn_8001475C(); /* extern */
extern void fn_12_20BCC();
extern void fn_12_20BD0();
extern void fn_12_20C00();
__declspec(section ".data") extern M2C_UNK lbl_12_data_D68;
__declspec(section ".data") extern M2C_UNK lbl_12_rodata_D08;
__declspec(section ".data") extern f32 lbl_12_rodata_D4C;
__declspec(section ".data") extern f32 lbl_12_rodata_D54;
__declspec(section ".data") extern f32 lbl_12_rodata_D58;
__declspec(section ".data") extern f64 lbl_12_rodata_D68;
__declspec(section ".data") extern f32 lbl_12_rodata_D98;
__declspec(section ".data") extern f32 lbl_12_rodata_D9C;
__declspec(section ".data") extern f32 lbl_12_rodata_DC0;
__declspec(section ".data") extern f32 lbl_12_rodata_DD4;
__declspec(section ".data") extern f32 lbl_12_rodata_E6C;
__declspec(section ".data") extern M2C_UNK lbl_12_rodata_E74;
__declspec(section ".data") extern f32 lbl_12_rodata_EAC;
__declspec(section ".data") extern f32 lbl_12_rodata_EB0;
extern M2C_UNK lbl_802A2B60;
extern M2C_UNK lbl_802B2900;
extern s32 lbl_80385AFC;
extern f32 lbl_80385B00;
extern M2C_UNK lbl_80386170;

void fn_12_23C64(u8 *arg0) {
    s32 sp8C;
    s32 sp88;
    f32 sp44;
    f32 sp40;
    f32 sp3C;
    M2C_UNK sp30;
    s16 sp2C;
    s16 sp2A;
    s16 sp28;
    u16 sp24;
    f32 __m2c_bw1;
    u8 *unksp22;
    s32 sp20;                                       /* compiler-managed */
    M2C_UNK sp18;
    s32 sp14;
    s32 sp10;
    s32 spC;
    s32 sp8;
    f32 *temp_r30;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f29;
    f32 temp_f29_2;
    f32 temp_f2;
    f32 temp_f30;
    f32 temp_f30_2;
    f32 temp_f30_3;
    f32 temp_f31;
    f32 temp_f31_2;
    f32 temp_f3;
    f64 var_f0;
    s16 temp_r0;
    s16 temp_r29;
    s16 temp_r3;
    s16 temp_r3_2;
    s16 temp_r4;
    s16 temp_r5;
    s16 temp_r6;
    s32 temp_r25;
    s32 temp_r28;
    s32 temp_r4_2;
    s32 temp_r4_3;
    s32 temp_ret;
    s32 var_r27;
    s32 var_r31;
    u16 temp_r7;
    u32 temp_r3_3;
    void *temp_r31;
    u8 *var_r27_2;
    u8 *var_r28;
    u8 *var_r28_2;
    u8 *var_r30;

    temp_r25 = M2C_FIELD(arg0, s32 *, 0x10);
    if (!(M2C_FIELD(&lbl_802A2B60, u16 *, 0x14A) & 0x100)) {
        temp_f30 = lbl_12_rodata_DC0;
        var_r28 = arg0;
        var_r27 = 0;
        do {
            sp28 = M2C_FIELD(var_r28, s16 *, 0x150);
            sp2A = M2C_FIELD(var_r28, s16 *, 0x152);
            sp2C = M2C_FIELD(var_r28, s16 *, 0x154);
            if ((var_r27 == 0) && ((s16) M2C_FIELD(arg0, s16 *, 0x1C0) == 2)) {
                sp28 = (s16) ((lbl_12_rodata_DD4 * (lbl_12_rodata_EAC + fn_8015F068(M2C_FIELD(arg0, s32 *, 0x1D0) * 2))) + (f32) sp28);
            }
            temp_r4 = M2C_FIELD(var_r28, s16 *, 0x144);
            var_r27 += 1;
            temp_r5 = sp28 - temp_r4;
            temp_f2 = temp_f30 * lbl_80385B00;
            sp28 = temp_r5;
            temp_r3 = sp2A - M2C_FIELD(var_r28, s16 *, 0x146);
            sp2A = temp_r3;
            sp2C -= M2C_FIELD(var_r28, s16 *, 0x148);
            M2C_FIELD(var_r28, s16 *, 0x144) = (s16) (((f32) temp_r5 * temp_f2) + (f32) temp_r4);
            M2C_FIELD(var_r28, s16 *, 0x146) = (s16) (((f32) temp_r3 * temp_f2) + (f32) M2C_FIELD(var_r28, s16 *, 0x146));
            M2C_FIELD(var_r28, s16 *, 0x148) = (s16) (((f32) sp2C * temp_f2) + (f32) M2C_FIELD(var_r28, s16 *, 0x148));
            var_r28 += 6;
        } while (var_r27 < 2);
        fn_800139B8((s32) (arg0 + 0x114), (s32) (arg0 + 0x10C), 0, (s32) (arg0 + 0x100));
        var_r28_2 = arg0;
        var_r30 = arg0;
        var_r27_2 = (u8 *)&lbl_12_data_D68 + 0x78;
        var_r31 = 0;
        do {
            fn_800139B8((s32) (var_r30 + 0x15C), (s32) (var_r28_2 + 0x144), 0, (s32) var_r27_2);
            if ((s16) M2C_FIELD(var_r27_2, s16 *, 0xC) >= 0) {
                fn_800134B4(((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            } else {
                __m2c_bw1 = (fn_800134B4(((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0)));
                fn_800134B4((*( f32 *)(void *)&__m2c_bw1), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            }
            var_r31 += 1;
            var_r28_2 += 6;
            var_r30 += 0x30;
            var_r27_2 += 0x10;
        } while (var_r31 < 2);
        sp28 = 0;
        sp2A = 0;
        sp2C = 0;
        fn_800135E8((s32) (arg0 + 0x18C), (s32) &sp28, 0, 0);
        fn_800131C4(&sp3C, (u8 *)&lbl_12_data_D68 + 0x2C4, arg0 + 0x15C);
        temp_f3 = sp3C + M2C_FIELD(arg0, f32 *, 0x1B0);
        sp3C = temp_f3;
        temp_f0 = sp40 + M2C_FIELD(arg0, f32 *, 0x1B4);
        sp40 = temp_f0;
        temp_f0_2 = sp44 + M2C_FIELD(arg0, f32 *, 0x1B8);
        sp44 = temp_f0_2;
        M2C_FIELD(arg0, f32 *, 0x80) = temp_f3;
        M2C_FIELD(arg0, f32 *, 0x84) = temp_f0;
        M2C_FIELD(arg0, f32 *, 0x88) = temp_f0_2;
        M2C_FIELD(arg0, s32 *, 0x90) = (s32) sp28;
        M2C_FIELD(arg0, s32 *, 0x94) = (s32) sp2A;
        M2C_FIELD(arg0, s32 *, 0x98) = (s32) sp2C;
        fn_80014E84((u32) (arg0 + 0x40), (u32) &sp28, 0U, (u32) &sp3C);
        temp_r0 = M2C_FIELD(arg0, s16 *, 0x1C0);
        if (temp_r0 != 3) {
            if (temp_r0 < 3) {
                if (temp_r0 != 1) {
                    if (temp_r0 < 1) {
                        if (temp_r0 < 0) {

                        } else {
                            M2C_FIELD(arg0, s16 *, 0x150) = 0;
                            M2C_FIELD(arg0, s16 *, 0x156) = (s16) ((f32) (M2C_FIELD(arg0, s16 *, 0xDE) * 0xA000) / (f32) M2C_FIELD(arg0, s16 *, 0x1C2));
                            if ((s16) M2C_FIELD(arg0, s16 *, 0xDE) <= 0) {
                                M2C_FIELD(arg0, s16 *, 0x1C0) = 1;
                                fn_8009145C(0x52U, (u32) (arg0 + 0x100), 0U, 0U, ((s32)0), ((s32)0), ((s32)0), lbl_12_rodata_D54, lbl_12_rodata_D58);
                            } else {
                                M2C_FIELD(arg0, f32 *, 0x1CC) = (f32) ((lbl_12_rodata_E6C * lbl_80385B00) + M2C_FIELD(arg0, f32 *, 0x1CC));
                                temp_r4_2 = (s32) M2C_FIELD(arg0, f32 *, 0x1CC);
                                M2C_FIELD(arg0, s16 *, 0xDE) = (s16) (M2C_FIELD(arg0, s16 *, 0xDE) + temp_r4_2);
                                M2C_FIELD(arg0, f32 *, 0x1CC) = (f32) (M2C_FIELD(arg0, f32 *, 0x1CC) - (f32) temp_r4_2);
                                temp_r3_2 = M2C_FIELD(arg0, s16 *, 0x1C2);
                                if ((s16) M2C_FIELD(arg0, s16 *, 0xDE) > temp_r3_2) {
                                    M2C_FIELD(arg0, s16 *, 0xDE) = temp_r3_2;
                                }
                            }
                        }
                    } else {
                        M2C_FIELD(arg0, s16 *, 0x150) = -0x4000;
                        M2C_FIELD(arg0, s16 *, 0x156) = 0;
                        if ((s16) M2C_FIELD(arg0, s16 *, 0x1C4) > 0) {
                            M2C_FIELD(arg0, s16 *, 0x1C0) = 3;
                        }
                    }
                } else {
                    M2C_FIELD(arg0, s16 *, 0x150) = 0;
                    M2C_FIELD(arg0, s16 *, 0x156) = 0;
                }
            } else if (temp_r0 != 5) {
                if (temp_r0 < 5) {
                    if ((s32) M2C_FIELD(arg0, s32 *, 0x1D4) <= 0) {
                        if ((s16) M2C_FIELD(arg0, s16 *, 0x1C4) > 0) {
                            M2C_FIELD(arg0, s16 *, 0x1C0) = 3;
                        } else {
                            M2C_FIELD(arg0, s16 *, 0x1C0) = 2;
                        }
                    }
                }
            } else {
                M2C_FIELD(arg0, s16 *, 0xDE) = 0x7D0;
                M2C_FIELD(arg0, s16 *, 0x1C0) = 0;
            }
        } else {
            temp_ret = fn_80015AFC(4);
            temp_r28 = (temp_ret & 3) * 0xC;
            fn_80013454((*( f32 *)(void *)&(temp_ret)), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
            temp_r30 = (float *) ((u8 *)&lbl_12_data_D68 + 0x300 + temp_r28);
            fn_800131C4(&sp30, temp_r30, arg0 + 0x15C);
            fn_12_29ACC(arg0, &sp3C, &sp30);
            fn_8009145C(0x2BU, (u32) (arg0 + 0x100), 0U, 0U, ((s32)0), ((s32)0), ((s32)0), lbl_12_rodata_E6C, lbl_12_rodata_D58);
            temp_f1 = *temp_r30;
            temp_r31 = (u8 *)&lbl_12_data_D68 + 0x300 + temp_r28;
            temp_f0_3 = M2C_FIELD(temp_r31, f32 *, 8);
            temp_f1_2 = (temp_f1 * temp_f1) + (temp_f0_3 * temp_f0_3);
            sp20 = M2C_FIELD(&lbl_12_rodata_D08, s32 *, 0);
            sp24 = M2C_FIELD(&lbl_12_rodata_D08, u16 *, 4);
            if (lbl_12_rodata_D58 == temp_f1_2) {
                var_f0 = lbl_12_rodata_D68;
            } else {
                var_f0 = __frsqrte(temp_f1_2) * (f64) temp_f1_2;
            }
            sp20 = fn_8015F1BC(-M2C_FIELD(((u8 *)&lbl_12_data_D68 + 0x300 + temp_r28), f32 *, 4), (f32) var_f0, ((s32)0));
            unksp22 = (unsigned char *) (fn_8015F1BC(*temp_r30, M2C_FIELD(temp_r31, f32 *, 8), ((s32)0)));
            fn_800D335C((u32) &sp18, (u32) &lbl_80386170, (u32) arg0, 0xF9U, (u32) ((u8 *)&lbl_12_data_D68 + 0x2D0 + temp_r28), (u32) &sp20, 4U, 1U, lbl_12_rodata_D9C);
            sp10 = M2C_FIELD(&lbl_80386170, s32 *, 0);
            sp14 = M2C_FIELD(&lbl_80386170, s32 *, 4);
            fn_800D2E78(&sp10, (s32) (arg0 + 0x15C));
            sp8 = M2C_FIELD(&lbl_80386170, s32 *, 0);
            spC = M2C_FIELD(&lbl_80386170, s32 *, 4);
            fn_800D21CC(&sp8, 0);
            M2C_FIELD(arg0, s16 *, 0x1C4) = (s16) (M2C_FIELD(arg0, s16 *, 0x1C4) - 1);
            M2C_FIELD(arg0, s16 *, 0x1C0) = 4;
            M2C_FIELD(arg0, s32 *, 0x1D4) = 0x1E00;
        }
        temp_r6 = M2C_FIELD(arg0, s16 *, 0xDE);
        sp8C = temp_r6 ^ 0x80000000;
        sp88 = 0x43300000;
        if ((f32) temp_r6 < (lbl_12_rodata_EB0 * (f32) M2C_FIELD(arg0, s16 *, 0x1C2))) {
            M2C_FIELD(arg0, s16 *, 0xDE) = 0;
        }
        if (((s16) M2C_FIELD(arg0, s16 *, 0xDE) > 0) && ((s16) M2C_FIELD(arg0, s16 *, 0x1C0) == 0)) {
            M2C_FIELD(arg0, s16 *, 0xC8) = 0x4820;
            M2C_FIELD(arg0, u16 *, 6) = (u16) (M2C_FIELD(arg0, u16 *, 6) | 2);
        } else {
            M2C_FIELD(arg0, s16 *, 0xC8) = 0;
            M2C_FIELD(arg0, u16 *, 6) = (u16) (M2C_FIELD(arg0, u16 *, 6) & 0xFFFFFFFD);
        }
        if ((s16) M2C_FIELD(arg0, s16 *, 0x1C8) == 1) {
            temp_r29 = M2C_FIELD(((u8 *)&lbl_12_data_D68 + 0x78), s16 *, 0xE);
            temp_r3_3 = fn_8003D1D4((s32) &lbl_802B2900, M2C_FIELD(arg0, s32 *, 0x10), -1, 0x400);
            if (temp_r3_3 != 0) {
                M2C_FIELD(temp_r3_3, s16 *, 0xE) = 0x110;
                M2C_FIELD(temp_r3_3, M2C_UNK **, 0x1C) = &lbl_12_rodata_E74;
                M2C_FIELD(temp_r3_3, M2C_UNK **, 0x20) = (int *) (&fn_12_20C00);
                temp_r7 = M2C_FIELD(temp_r3_3, u16 *, 6) | 1;
                M2C_FIELD(temp_r3_3, u16 *, 6) = temp_r7;
                M2C_FIELD(temp_r3_3, M2C_UNK **, 0x2C) = (int *) (&fn_12_20BD0);
                M2C_FIELD(temp_r3_3, M2C_UNK **, 0x28) = (int *) (&fn_12_20BCC);
                M2C_FIELD(temp_r3_3, s32 *, 0x104) = 0x7800;
                M2C_FIELD(temp_r3_3, f32 *, 0x108) = (f32) lbl_12_rodata_D54;
                M2C_FIELD(temp_r3_3, s16 *, 0x102) = temp_r29;
                fn_8001475C(temp_r3_3 + 0xCC, arg0 + 0x15C, &fn_12_20BCC, &fn_12_20BD0, temp_r7);
                temp_f30_2 = M2C_FIELD(arg0, f32 *, 0x184) - M2C_FIELD(temp_r25, f32 *, 0x11C);
                temp_f29 = M2C_FIELD(arg0, f32 *, 0x180) - M2C_FIELD(temp_r25, f32 *, 0x118);
                temp_f31 = M2C_FIELD(arg0, f32 *, 0x188) - M2C_FIELD(temp_r25, f32 *, 0x120);
                temp_f1_3 = (temp_f31 * temp_f31) + ((temp_f29 * temp_f29) + (temp_f30_2 * temp_f30_2));
                if (temp_f1_3 > lbl_12_rodata_D58) {
                    temp_f1_4 = (f32) __frsqrte(temp_f1_3) * lbl_12_rodata_D4C;
                    temp_f29_2 = temp_f29 * temp_f1_4;
                    temp_f30_3 = temp_f30_2 * temp_f1_4;
                    temp_f31_2 = temp_f31 * temp_f1_4;
                    M2C_FIELD(temp_r3_3, f32 *, 0xC0) = (f32) (((f32) (fn_80015AFC(0) - 0x80) * lbl_12_rodata_D98) + temp_f29_2);
                    M2C_FIELD(temp_r3_3, f32 *, 0xC4) = (f32) (((f32) (fn_80015AFC(0) - 0x80) * lbl_12_rodata_D98) + temp_f30_3);
                    M2C_FIELD(temp_r3_3, f32 *, 0xC8) = (f32) (((f32) (fn_80015AFC(0) - 0x80) * lbl_12_rodata_D98) + temp_f31_2);
                } else {
                    M2C_FIELD(temp_r3_3, f32 *, 0xC0) = (f32) lbl_12_rodata_D58;
                    M2C_FIELD(temp_r3_3, f32 *, 0xC4) = (f32) lbl_12_rodata_D58;
                    M2C_FIELD(temp_r3_3, f32 *, 0xC8) = (f32) lbl_12_rodata_D58;
                }
                M2C_FIELD(temp_r3_3, s16 *, 0xFC) = (s16) ((fn_80015AFC(0) - 0x80) * 2);
                M2C_FIELD(temp_r3_3, s16 *, 0xFE) = (s16) ((fn_80015AFC(0) - 0x80) * 2);
                M2C_FIELD(temp_r3_3, s16 *, 0x100) = (s16) ((fn_80015AFC(0) - 0x80) * 2);
            }
            fn_80067B58((u32) M2C_FIELD(arg0, s16 *, 0x1BC));
            M2C_FIELD(arg0, s16 *, 0x1C8) = (s16) (M2C_FIELD(arg0, s16 *, 0x1C8) + 1);
        }
        temp_r4_3 = M2C_FIELD(arg0, s32 *, 0x1D4);
        if (temp_r4_3 > 0) {
            M2C_FIELD(arg0, s32 *, 0x1D4) = (s32) (temp_r4_3 - lbl_80385AFC);
            if ((s32) M2C_FIELD(arg0, s32 *, 0x1D4) <= 0) {
                M2C_FIELD(arg0, s32 *, 0x1D4) = 0;
            }
        }
        M2C_FIELD(arg0, s32 *, 0x1D0) = (s32) (M2C_FIELD(arg0, s32 *, 0x1D0) + lbl_80385AFC);
        fn_8001FDE0(arg0);
        if ((s16) M2C_FIELD(temp_r25, s16 *, 0x174) == 0xD) {
            fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
        }
    }
}
