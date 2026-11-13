#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802FD048;
__declspec(section ".data") extern M2C_UNK lbl_80301848;
__declspec(section ".data") extern M2C_UNK lbl_80301C48;
__declspec(section ".data") extern M2C_UNK lbl_80305948;
extern u32 lbl_80385A48;
extern const f32 lbl_8038AFC8;
extern const f32 lbl_8038AFCC;
extern const f64 lbl_8038AFD0;
extern const f32 lbl_8038AFD8;
extern const f32 lbl_8038AFDC;
extern f32 lbl_8038AFE0;
extern const f32 lbl_8038AFE8;
extern const f32 lbl_8038AFEC;
extern f32 lbl_8038AFF0;
extern f32 lbl_8038AFF4;
extern f32 lbl_8038AFF8;
extern const f32 lbl_8038AFFC;
extern const f32 lbl_8038B000;
extern const f32 lbl_8038B004;
extern f32 lbl_8038B014;

    extern M2C_UNK __m2c_bw1;
    extern M2C_UNK fn_8018BCEC;
u32 fn_8018C08C(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, u32 arg6, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4) {
    f32 __m2c_bw1;
    f32 spD8;
    f32 sp90;
    s16 sp8C;
    s16 sp8A;
    s16 sp88;
    s16 sp86;
    s16 sp84;
    u16 sp82;
    s16 sp80;
    M2C_UNK sp74;
    M2C_UNK sp68;
    M2C_UNK sp5C;
    M2C_UNK sp50;
    M2C_UNK sp44;
    M2C_UNK sp38;
    M2C_UNK sp2C;
    M2C_UNK sp20;
    M2C_UNK sp14;
    s32 sp10;
    s32 spC;
    s32 sp8;
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f31;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f3_3;
    f32 temp_f5;
    s16 temp_r21;
    s32 temp_ctr;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r0_4;
    s32 temp_r0_5;
    s32 temp_r15;
    s32 temp_r18;
    s32 temp_r18_2;
    s32 temp_r18_3;
    s32 temp_r18_4;
    s32 temp_r18_5;
    s32 temp_r18_6;
    s32 temp_r18_7;
    s32 temp_r18_8;
    s32 temp_r19;
    s32 temp_r19_2;
    s32 temp_r20;
    s32 temp_r22;
    s32 temp_r3;
    s32 temp_r3_2;
    s32 temp_r3_3;
    s32 temp_r3_7;
    s32 temp_r8;
    s32 temp_ret_10;
    s32 temp_ret_2;
    s32 temp_ret_3;
    s32 temp_ret_4;
    s32 temp_ret_5;
    s32 temp_ret_6;
    s32 temp_ret_7;
    s32 temp_ret_8;
    s32 temp_ret_9;
    s8 temp_r14;
    s8 temp_r21_2;
    u16 temp_r14_2;
    u32 temp_r0_6;
    u32 temp_r3_10;
    u32 temp_r3_11;
    u32 temp_r3_8;
    u32 temp_r5;
    u32 temp_r5_2;
    u32 temp_ret;
    u8 temp_r3_4;
    u8 temp_r3_5;
    u8 temp_r3_6;
    u8 *temp_r11;
    u8 *temp_r11_2;
    u8 *temp_r11_3;
    u8 *temp_r11_4;
    u8 *temp_r11_5;
    u8 *temp_r11_6;
    u8 *temp_r11_7;
    u8 *temp_r17;
    u8 *temp_r30;
    void *temp_r3_9;
    void *temp_r4;
    void *temp_r4_2;
    u8 *temp_r4_3;
    void *temp_r5_3;
    M2C_UNK *phi_r11;
    s32 phi_ctr;
    s32 phi_r18;
    s16 phi_r26;
    s16 phi_r27;
    f32 phi_f1;
    s32 phi_r16;
    f32 phi_f1_2;
    f32 phi_f1_3;
    f32 phi_f1_4;
    f32 phi_f0;
    u32 phi_r3;
    s32 phi_r18_2;

    u8 *spB8;
    u8 *sp96;
    u8 *spDC;
    temp_r19 = (arg1 * 4) & 0x3FFFC;
    temp_r30 = (unsigned char *) (*((u8 *)&lbl_80305948 + ((arg0 << 0xA) & 0x03FFFC00) + temp_r19));
    phi_r11 = &lbl_80301848;
    phi_ctr = 0x20;
    phi_r18 = 0;
    phi_r26 = (s16) arg2;
    phi_r27 = (s16) arg3;
    phi_r18_2 = 0;
loop_1:
    if ((u32) M2C_FIELD(phi_r11, u32 *, 0) == 0U) {

    } else {
        temp_r11 = (unsigned char *) (phi_r11 + 4);
        temp_r18 = phi_r18_2 + 1;
        phi_r18 = temp_r18;
        if ((u32) M2C_FIELD(phi_r11, u32 *, 4) == 0U) {

        } else {
            temp_r11_2 = temp_r11 + 4;
            temp_r18_2 = temp_r18 + 1;
            phi_r18 = temp_r18_2;
            if ((u32) M2C_FIELD(temp_r11, u32 *, 4) == 0U) {

            } else {
                temp_r11_3 = temp_r11_2 + 4;
                temp_r18_3 = temp_r18_2 + 1;
                phi_r18 = temp_r18_3;
                if ((u32) M2C_FIELD(temp_r11_2, u32 *, 4) == 0U) {

                } else {
                    temp_r11_4 = temp_r11_3 + 4;
                    temp_r18_4 = temp_r18_3 + 1;
                    phi_r18 = temp_r18_4;
                    if ((u32) M2C_FIELD(temp_r11_3, u32 *, 4) == 0U) {

                    } else {
                        temp_r11_5 = temp_r11_4 + 4;
                        temp_r18_5 = temp_r18_4 + 1;
                        phi_r18 = temp_r18_5;
                        if ((u32) M2C_FIELD(temp_r11_4, u32 *, 4) == 0U) {

                        } else {
                            temp_r11_6 = temp_r11_5 + 4;
                            temp_r18_6 = temp_r18_5 + 1;
                            phi_r18 = temp_r18_6;
                            if ((u32) M2C_FIELD(temp_r11_5, u32 *, 4) == 0U) {

                            } else {
                                temp_r18_7 = temp_r18_6 + 1;
                                phi_r18 = temp_r18_7;
                                if ((u32) M2C_FIELD(temp_r11_6, u32 *, 4) == 0U) {

                                } else {
                                    temp_r18_8 = temp_r18_7 + 1;
                                    temp_ctr = phi_ctr - 1;
                                    phi_r11 = (int *) (temp_r11_6 + 4 + 4);
                                    phi_ctr = temp_ctr;
                                    phi_r18 = temp_r18_8;
                                    phi_r18_2 = temp_r18_8;
                                    if (temp_ctr == 0) {
                                        phi_r18 = 0x80000012;
                                    } else {
                                        goto loop_1;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    if (phi_r18 < 0) {
        fn_8018B630((void *) arg0, (void *) arg1, &sp74);
        fn_8019436C(arg4, (u32) &sp74, 0U);
        return (u32) phi_r18;
    }
    M2C_FIELD(arg4, s32 *, 0) = phi_r18;
    M2C_FIELD(arg4, u16 *, 4) = (u16) arg1;
    temp_r17 = (u8 *)&lbl_80305948 + ((arg0 << 0xA) & 0x03FFFC00);
    M2C_FIELD(arg4, u16 *, 6) = (u16) arg0;
    M2C_FIELD(arg4, s32 *, 0xC) = 0;
    M2C_FIELD(arg4, f32 *, 0x10) = farg0;
    M2C_FIELD(arg4, s16 *, 0x14) = (s16) arg2;
    M2C_FIELD(arg4, s16 *, 0x1C) = (s16) arg3;
    M2C_FIELD(arg4, s32 *, 0x18) = (s32) M2C_FIELD(*(temp_r17 + temp_r19), s16 *, 0xA);
    M2C_FIELD(arg4, s16 *, 0x1E) = (s16) (s8) M2C_FIELD(*(temp_r17 + temp_r19), u8 *, 0x2A);
    M2C_FIELD(arg4, s32 *, 0x20) = (s32) (s8) M2C_FIELD(*(temp_r17 + temp_r19), u8 *, 0x41);
    temp_r3_4 = M2C_FIELD(temp_r30, u8 *, 0x39);
    if ((temp_r3_4 != 0x7F) && ((s8) (lbl_8038AFC8 * farg0) > (s32) temp_r3_4)) {
        fn_8018B630((void *) arg0, (void *) arg1, &sp68);
        fn_8019436C(arg4, (u32) &sp68, 0U);
        return 0x80000016U;
    }
    temp_r3_5 = M2C_FIELD(temp_r30, u8 *, 0x38);
    if ((temp_r3_5 != 0) && ((s8) (lbl_8038AFC8 * farg0) < (s32) temp_r3_5)) {
        fn_8018B630((void *) arg0, (void *) arg1, &sp5C);
        fn_8019436C(arg4, (u32) &sp5C, 0U);
        return 0x80000016U;
    }
    if ((u32) (fn_8018CCD4() % 100) >= (u32) (s8) M2C_FIELD(temp_r30, u8 *, 0x2F)) {
        fn_8018B630((void *) arg0, (void *) arg1, &sp50);
        fn_8019436C(arg4, (u32) &sp50, 0U);
        return 0x80000017U;
    }
    temp_ret = fn_8018BE88((u32) temp_r30, (u32) &sp10, arg6);
    temp_r3_3 = temp_ret;
    phi_f1 = (*( f32 *)(void *)&(temp_ret));
    if (temp_r3_3 < 0) {
        fn_8018B630((void *) arg0, (void *) arg1, &sp44);
        fn_8019436C(arg4, (u32) &sp44, 0U);
        return (u32) temp_r3_3;
    }
    temp_r3_6 = M2C_FIELD(temp_r30, u8 *, 0x3C);
    phi_r16 = 0;
    if ((s8) temp_r3_6 != 0) {
        temp_r0 = temp_r3_6 & 3;
        switch (temp_r0) {                          /* switch 1; irregular */
        case 0:                                     /* switch 1 */
            break;
        case 3:                                     /* switch 1 */
            temp_ret_2 = fn_8018CCD4();
            phi_r27 = (s16) (arg3 + (temp_ret_2 % M2C_FIELD(temp_r30, s16 *, 0x3E)));
            phi_f1 = (*( f32 *)(void *)&(temp_ret_2));
            break;
        case 2:                                     /* switch 1 */
            temp_ret_3 = fn_8018CCD4();
            phi_r27 = (s16) (arg3 - (temp_ret_3 % M2C_FIELD(temp_r30, s16 *, 0x3E)));
            phi_f1 = (*( f32 *)(void *)&(temp_ret_3));
            break;
        case 1:                                     /* switch 1 */
            temp_r21 = M2C_FIELD(temp_r30, s16 *, 0x3E);
            temp_ret_4 = fn_8018CCD4();
            phi_r27 = (s16) (arg3 + ((temp_ret_4 % (temp_r21 * 2)) - temp_r21));
            phi_f1 = (*( f32 *)(void *)&(temp_ret_4));
            break;
        }
        temp_r0_2 = M2C_FIELD(temp_r30, u8 *, 0x3C) & 0xC;
        if (temp_r0_2 != 0) {
            temp_r0_3 = temp_r0_2 >> 2;
            switch (temp_r0_3) {                    /* switch 2; irregular */
            case 3:                                 /* switch 2 */
                temp_ret_5 = fn_8018CCD4();
                phi_f1 = (*( f32 *)(void *)&(temp_ret_5));
                phi_r16 = temp_ret_5 % (s8) M2C_FIELD(temp_r30, u8 *, 0x3D);
                break;
            case 2:                                 /* switch 2 */
                temp_ret_6 = fn_8018CCD4();
                phi_f1 = (*( f32 *)(void *)&(temp_ret_6));
                phi_r16 = -(temp_ret_6 % (s8) M2C_FIELD(temp_r30, u8 *, 0x3D));
                break;
            case 1:                                 /* switch 2 */
                temp_r14 = (s8) M2C_FIELD(temp_r30, u8 *, 0x3D);
                temp_ret_7 = fn_8018CCD4();
                phi_f1 = (*( f32 *)(void *)&(temp_ret_7));
                phi_r16 = (temp_ret_7 % (temp_r14 * 2)) - temp_r14;
                break;
            }
        }
        temp_r0_4 = M2C_FIELD(temp_r30, u8 *, 0x3C) & 0x30;
        if (temp_r0_4 != 0) {
            temp_r0_5 = temp_r0_4 >> 4;
            switch (temp_r0_5) {                    /* switch 3; irregular */
            case 3:                                 /* switch 3 */
                temp_ret_8 = fn_8018CCD4();
                phi_r26 = (s16) (arg2 + (temp_ret_8 % (s8) M2C_FIELD(temp_r30, u8 *, 0x40)));
                phi_f1 = (*( f32 *)(void *)&(temp_ret_8));
                break;
            case 2:                                 /* switch 3 */
                temp_ret_9 = fn_8018CCD4();
                phi_r26 = (s16) (arg2 - (temp_ret_9 % (s8) M2C_FIELD(temp_r30, u8 *, 0x40)));
                phi_f1 = (*( f32 *)(void *)&(temp_ret_9));
                break;
            case 1:                                 /* switch 3 */
                temp_r21_2 = (s8) M2C_FIELD(temp_r30, u8 *, 0x40);
                temp_ret_10 = fn_8018CCD4();
                phi_r26 = (s16) (arg2 + ((temp_ret_10 % (temp_r21_2 * 2)) - temp_r21_2));
                phi_f1 = (*( f32 *)(void *)&(temp_ret_10));
                break;
            }
        }
    }
    if ((s32) arg5 == 1) {
        temp_r0_6 = M2C_FIELD(arg4, u32 *, 8);
        temp_r3_7 = M2C_FIELD(arg4, s32 *, 0x18);
        M2C_FIELD(arg4, s32 *, 0) = phi_r18;
        M2C_FIELD(arg4, u16 *, 4) = (u16) arg1;
        M2C_FIELD(arg4, u16 *, 6) = (u16) arg0;
        M2C_FIELD(arg4, s32 *, 0xC) = 0;
        M2C_FIELD(arg4, f32 *, 0x10) = farg0;
        M2C_FIELD(arg4, s16 *, 0x14) = phi_r26;
        M2C_FIELD(arg4, s16 *, 0x1C) = phi_r27;
        M2C_FIELD(arg4, s32 *, 0x18) = (s32) M2C_FIELD(*(temp_r17 + temp_r19), s16 *, 0xA);
        M2C_FIELD(arg4, s16 *, 0x1E) = (s16) (s8) M2C_FIELD(*(temp_r17 + temp_r19), u8 *, 0x2A);
        M2C_FIELD(arg4, s32 *, 0x20) = (s32) (s8) M2C_FIELD(*(temp_r17 + temp_r19), u8 *, 0x41);
        M2C_FIELD(arg4, u32 *, 8) = (u32) lbl_80385A48;
        temp_r5 = lbl_80385A48 + 1;
        lbl_80385A48 = temp_r5;
        if ((u32) (temp_r5 + 0x80010000) == 0xFFFF) {
            lbl_80385A48 = 1;
        }
        M2C_FIELD(arg4, u32 *, 8) = temp_r0_6;
        M2C_FIELD(arg4, s32 *, 0x18) = temp_r3_7;
    } else {
        M2C_FIELD(arg4, s32 *, 0) = phi_r18;
        M2C_FIELD(arg4, u16 *, 4) = (u16) arg1;
        M2C_FIELD(arg4, u16 *, 6) = (u16) arg0;
        M2C_FIELD(arg4, s32 *, 0xC) = 0;
        M2C_FIELD(arg4, f32 *, 0x10) = farg0;
        M2C_FIELD(arg4, s16 *, 0x14) = phi_r26;
        M2C_FIELD(arg4, s16 *, 0x1C) = phi_r27;
        M2C_FIELD(arg4, s32 *, 0x18) = (s32) M2C_FIELD(*(temp_r17 + temp_r19), s16 *, 0xA);
        M2C_FIELD(arg4, s16 *, 0x1E) = (s16) (s8) M2C_FIELD(*(temp_r17 + temp_r19), u8 *, 0x2A);
        M2C_FIELD(arg4, s32 *, 0x20) = (s32) (s8) M2C_FIELD(*(temp_r17 + temp_r19), u8 *, 0x41);
        M2C_FIELD(arg4, u32 *, 8) = (u32) lbl_80385A48;
        temp_r3_8 = lbl_80385A48 + 1;
        lbl_80385A48 = temp_r3_8;
        if ((u32) (temp_r3_8 + 0x80010000) == 0xFFFF) {
            lbl_80385A48 = 1;
        }
    }
    fn_8018CE8C(phi_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    temp_r22 = phi_r18 * 0x48;
    temp_r5_2 = M2C_FIELD(arg4, u32 *, 8);
    temp_r4 = (u8 *)&lbl_802FD048 + temp_r22;
    M2C_FIELD(temp_r4, u32 *, 0x2C) = temp_r5_2;
    M2C_FIELD(temp_r4, f32 *, 0x28) = farg0;
    M2C_FIELD(temp_r4, s16 *, 0x30) = (s16) (s8) M2C_FIELD(temp_r30, u8 *, 7);
    M2C_FIELD(temp_r4, s16 *, 0x32) = (s16) M2C_FIELD(temp_r30, s16 *, 4);
    M2C_FIELD(temp_r4, u8 *, 0x34) = (u8) M2C_FIELD(temp_r30, u8 *, 0x2A);
    M2C_FIELD(temp_r4, s16 *, 0x36) = (s16) (M2C_FIELD(temp_r30, u8 *, 6) + phi_r16);
    M2C_FIELD(temp_r4, s16 *, 0x38) = (s16) (s8) M2C_FIELD(temp_r30, u8 *, 0x3A);
    M2C_FIELD(temp_r4, u8 *, 0x3A) = (u8) M2C_FIELD(temp_r30, u8 *, 0x2C);
    M2C_FIELD(temp_r4, u8 *, 0x3B) = (u8) M2C_FIELD(temp_r30, u8 *, 0x2D);
    M2C_FIELD(temp_r4, f32 *, 0x24) = (f32) lbl_8038AFE8;
    M2C_FIELD(temp_r4, u8 *, 0x44) = (u8) M2C_FIELD(temp_r30, u8 *, 0x41);
    if ((u32) (fn_80194294(arg4, (u32) temp_r4, temp_r5_2, ((s32)0), ((s32)0)) + 0x80000000) != 0U) {
        return 0U;
    }
    temp_r3_2 = fn_8018A130((s32) (s8) M2C_FIELD(temp_r30, u8 *, 0x2A), (s32) &spD8);
    if (temp_r3_2 < 0) {
        fn_8018B630((void *) arg0, (void *) arg1, &sp38);
        fn_8019436C(arg4, (u32) &sp38, 0U);
        return (u32) temp_r3_2;
    }
    temp_r3 = fn_8018A130((s32) (s8) M2C_FIELD(temp_r30, u8 *, 0x2C), (s32) &sp90);
    if (temp_r3 < 0) {
        fn_8018B630((void *) arg0, (void *) arg1, &sp2C);
        fn_8019436C(arg4, (u32) &sp2C, 0U);
        return (u32) temp_r3;
    }
    temp_f5 = spD8 * M2C_FIELD(temp_r4, f32 *, 0x24);
    temp_r14_2 = (M2C_FIELD(temp_r30, s32 *, 0x58) << 0x10) / 32000;
    temp_r15 = (int) (phi_r26 + ((M2C_FIELD(temp_r4, s16 *, 0x30) + spDC) - 0x40));
    M2C_FIELD(((u8 *)&lbl_802FD048 + temp_r22), f32 *, 0x3C) = (f32) ((temp_f5 * ((M2C_FIELD(temp_r4, f32 *, 0x28) * (f32) M2C_FIELD(temp_r4, s16 *, 0x36)) + (f32) M2C_FIELD(temp_r4, s16 *, 0x38))) / lbl_8038AFC8);
    if ((u32) sp96 == 1) {
        if ((s32) spB8 == 1) {

        }
        fn_8018CE8C(sp90, lbl_8038AFCC, lbl_8038AFC8, (f32) lbl_8038AFD0, temp_f5, ((s32)0), ((s32)0), ((s32)0));
    }
    temp_r4_2 = (u8 *)&lbl_802FD048 + temp_r22;
    *((u8 *)&lbl_802FD048 + temp_r22) = 0;
    M2C_FIELD(temp_r4_2, s32 *, 0x40) = 0;
    M2C_FIELD(temp_r4_2, f32 *, 4) = (f32) ((f32) temp_r14_2 / lbl_8038AFEC);
    M2C_FIELD(temp_r4_2, f32 *, 0x20) = (f32) lbl_8038AFE0;
    temp_f2 = M2C_FIELD(temp_r30, f32 *, 0xC);
    ((s32)0);
    if (temp_f2 == lbl_8038AFF4) {
        phi_f1_2 = lbl_8038AFF0;
    } else {
        phi_f1_2 = lbl_8038AFD8 / (temp_f2 * (f32) (temp_r14_2 >> 1U));
    }
    temp_r4_3 = (u8 *)&lbl_802FD048 + temp_r22;
    M2C_FIELD(temp_r4_3, f32 *, 8) = phi_f1_2;
    temp_f3 = M2C_FIELD(temp_r30, f32 *, 0x10);
    ((s32)0);
    if (temp_f3 == lbl_8038AFF4) {
        phi_f1_3 = lbl_8038AFF8;
    } else {
        phi_f1_3 = lbl_8038AFFC / (temp_f3 * (f32) (temp_r14_2 >> 1U));
    }
    M2C_FIELD(((u8 *)&lbl_802FD048 + temp_r22), f32 *, 0xC) = phi_f1_3;
    temp_f3_2 = M2C_FIELD(temp_r30, f32 *, 0x14);
    if (temp_f3_2 > lbl_8038B000) {
        phi_f1_4 = lbl_8038AFE0;
    } else {
        phi_f1_4 = lbl_8038AFFC / (temp_f3_2 * (f32) (temp_r14_2 >> 1U));
    }
    M2C_FIELD(((u8 *)&lbl_802FD048 + temp_r22), f32 *, 0x10) = phi_f1_4;
    temp_f3_3 = M2C_FIELD(temp_r30, f32 *, 0x18);
    ((s32)0);
    if (temp_f3_3 == lbl_8038AFF4) {
        phi_f0 = lbl_8038B004;
    } else {
        phi_f0 = lbl_8038AFFC / (temp_f3_3 * (f32) (temp_r14_2 >> 1U));
    }
    temp_r3_9 = (u8 *)&lbl_802FD048 + temp_r22;
    M2C_FIELD(temp_r3_9, f32 *, 0x14) = phi_f0;
    temp_r8 = M2C_FIELD(temp_r30, s32 *, 0x1C);
    sp80 = (s16) (temp_r14_2 >> 0x10U);
    sp82 = temp_r14_2;
    sp84 = 0;
    sp86 = 0;
    sp88 = 0;
    sp8A = 0;
    M2C_FIELD(temp_r3_9, u32 *, 0x18) = (u32) ((temp_r8 * 0x64) / 101);
    sp8C = 0;
    M2C_FIELD(temp_r3_9, f32 *, 0x1C) = (f32) M2C_FIELD(temp_r4_3, f32 *, 8);
    fn_801FFD40((s32) temp_r3_9, (s32) (temp_r4_3 + 8), (s32) phi_r27, 0, (s32) ((u32) ((temp_r8 * 0x64) / 101) >> 0x1FU), temp_r8, 0x288DF0CB, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    temp_f31 = (lbl_8038AFDC * M2C_FIELD(temp_r4_2, f32 *, 4) * (f32) ((s32)0)) / lbl_8038B014;
    temp_r20 = OSDisableInterrupts();
    temp_r3_10 = (u32) (s8) M2C_FIELD(temp_r30, u8 *, 0x2E) >> 2U;
    phi_r3 = temp_r3_10;
    if (temp_r3_10 == 0x1F) {
        phi_r3 = 0x1EU;
    }
    temp_r3_11 = fn_80146244(phi_r3, (u32) fn_8018BCEC, (u32) phi_r18);
    temp_r19_2 = phi_r18 * 4;
    *((u8 *)&lbl_80301848 + temp_r19_2) = temp_r3_11;
    if (temp_r3_11 == 0) {
        OSRestoreInterrupts(temp_r20);
        fn_8018B630((void *) arg0, (void *) arg1, &sp20);
        fn_8019436C(arg4, (u32) &sp20, 0U);
        return 0x80000012U;
    }
    sp8 = (s32) (s8) M2C_FIELD(temp_r30, u8 *, 0x3B);
    spC = (s32) (s8) M2C_FIELD(temp_r30, u8 *, 9);
    fn_80191B34(*((u8 *)&lbl_80301848 + temp_r19_2), 0U);
    fn_80148980(*((u8 *)&lbl_80301848 + temp_r19_2), (u32) (temp_r30 + 0x5C));
    fn_80148814(*((u8 *)&lbl_80301848 + temp_r19_2), 1);
    fn_80148B34(*((u8 *)&lbl_80301848 + temp_r19_2), (u32) &sp80);
    fn_80148A90(*((u8 *)&lbl_80301848 + temp_r19_2), (u32) (temp_r30 + 0x6C));
    fn_80148C64(*((u8 *)&lbl_80301848 + temp_r19_2), (u32) (temp_r30 + 0x94));
    fn_80148BCC(*((u8 *)&lbl_80301848 + temp_r19_2), temp_f31);
    __m2c_bw1 = (OSRestoreInterrupts(temp_r20));
    temp_f1 = (*( f32 *)(void *)&__m2c_bw1);
    temp_r11_7 = (u8 *)&lbl_80301C48 + (arg6 * 0x1E8);
    temp_r5_3 = temp_r11_7 + (sp10 * 4);
    M2C_FIELD(temp_r11_7, s32 *, 4) = (s32) (M2C_FIELD(temp_r11_7, s32 *, 4) + 1);
    M2C_FIELD(temp_r5_3, s32 *, 8) = phi_r18;
    M2C_FIELD(temp_r5_3, s32 *, 0xF8) = (s32) (s8) M2C_FIELD(temp_r30, u8 *, 0x2E);
    sp8 = temp_r15;
    spC = (s32) temp_r14_2;
    fn_8018CE8C(temp_f1, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
    fn_8018B630((void *) arg0, (void *) arg1, &sp14);
    fn_8019436C(arg4, (u32) &sp14, 1U);
    return 0U;
}
