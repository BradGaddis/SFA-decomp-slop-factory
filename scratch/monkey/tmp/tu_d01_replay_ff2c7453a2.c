#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80225D10;
__declspec(section ".data") extern M2C_UNK lbl_80225D50;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802B2530;
extern M2C_UNK lbl_803851D8;
extern f32 lbl_80385B00;
extern f32 lbl_80385B08;
extern f32 lbl_80385CE8;
extern f32 lbl_80385CEC;
extern s32 lbl_80385D00;
extern const f32 lbl_80387370;
extern const f32 lbl_80387380;
extern const f32 lbl_80387394;
extern const f32 lbl_803873AC;
extern const f32 lbl_80387414;
extern f32 lbl_80387418;
extern const f32 lbl_8038741C;
extern const f32 lbl_80387420;
extern f32 lbl_80387424;
extern f32 lbl_80387428;

u32 fn_800372E0(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4, u32 arg5, f32 farg0, f32 farg1, f32 farg2, f32 farg3) {
    u8 sp_frame[192] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(s16 *)(sp_frame - 0x10))
#define arg_sp14 (*(s32 *)(sp_frame - 0xC))
#define arg_sp20 (*(f32 *)(sp_frame + 0x0))
#define arg_sp24 (*(f32 *)(sp_frame + 0x4))
#define arg_sp28 (*(f32 *)(sp_frame + 0x8))
#define arg_sp34 (*(f32 *)(sp_frame + 0x14))
#define arg_sp3C (*(f32 *)(sp_frame + 0x1C))
#define arg_sp48 (*(s32 *)(sp_frame + 0x28))
#define arg_sp4C (*(s32 *)(sp_frame + 0x2C))
#define arg_sp50 (*(f32 *)(sp_frame + 0x30))
#define arg_sp54 (*(f32 *)(sp_frame + 0x34))
#define arg_sp58 (*(f32 *)(sp_frame + 0x38))
#define arg_sp5C (*(f32 *)(sp_frame + 0x3C))
#define arg_sp98 (*(s32 *)(sp_frame + 0x78))
#define arg_sp9C (*(s32 *)(sp_frame + 0x7C))
#define arg_spC8 (*(s32 *)(sp_frame + 0xA8))
#define arg_spCC (*(s32 *)(sp_frame + 0xAC))

    f32 temp_f31;
    f32 temp_f31_2;
    f32 temp_f31_3;
    f32 temp_f31_4;
    s16 temp_r0;
    s16 temp_r0_7;
    s16 temp_r3_3;
    s16 temp_r3_4;
    s16 temp_r7;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r0_5;
    s32 temp_r24;
    s32 temp_r27_2;
    s32 temp_r27_4;
    s32 temp_r27_5;
    s32 temp_r28;
    s32 temp_r29;
    s32 temp_r29_2;
    s32 temp_r3;
    u32 temp_r25;
    u32 temp_r27;
    u8 temp_r0_4;
    u8 temp_r0_6;
    u8 temp_r3_2;
    u8 *temp_r24_2;
    u8 *temp_r27_3;
    u8 *temp_r28_2;
    u8 *temp_r3_10;
    u8 *temp_r3_11;
    u8 *temp_r3_5;
    u8 *temp_r3_6;
    u8 *temp_r3_7;
    u8 *temp_r3_8;
    u8 *temp_r3_9;
    u8 *temp_r4;
    u8 *temp_r4_2;
    u8 *temp_r4_3;
    u8 *temp_r4_4;
    u8 *temp_r4_5;
    u8 *temp_r4_6;
    u8 *temp_r4_7;
    u8 *temp_r5;
    u8 *temp_r5_2;
    u8 phi_r0;
    u32 phi_r8;
    s32 phi_r23;
    s16 phi_r27;
    u32 phi_r8_2;
    f32 phi_f30;
    s32 phi_r27_2;
    f32 phi_f0;
    u32 phi_r8_3;
    u32 phi_r7;
    s32 phi_r26;
    s32 phi_r25;
    u32 phi_r7_2;
    s32 phi_r27_3;
    s32 phi_r26_2;
    s32 phi_r27_4;
    f32 phi_f0_2;
    u32 phi_r8_4;
    s32 phi_r0_2;
    s32 phi_r0_3;
    u32 phi_r3;
    s16 phi_r0_4;
    s32 phi_r3_2;
    s32 phi_r4;

    phi_r3 = arg0;
    if ((s32) arg3 >= 0) {
        arg_sp14 = 0;
        arg_sp10 = 0;
        temp_r27 = arg3 % 21;
        if ((s32) arg0 < 4) {
            arg_sp14 = (s32) M2C_FIELD(((u8 *)&lbl_802A2B60 + (arg0 * 7)), u8 *, 0x126);
        }
        if (arg4 != 0) {
            if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 1) {
                if (arg_sp14 != 0) {
                    phi_r0 = M2C_FIELD(arg4, u8 *, 2);
                } else {
                    phi_r0 = M2C_FIELD(arg4, u8 *, 1);
                }
                arg_sp10 = (s16) phi_r0;
            } else {
                arg_sp10 = (s16) M2C_FIELD(arg4, u8 *, 1);
            }
            temp_r5 = (u8 *)&lbl_802B2530 + (arg0 << 5);
            temp_r3_3 = M2C_FIELD(temp_r5, s16 *, 0x18);
            if (arg_sp10 != temp_r3_3) {
                if (temp_r3_3 < arg_sp10) {
                    M2C_FIELD(temp_r5, s16 *, 0x18) = (s16) (M2C_FIELD(temp_r5, s16 *, 0x18) + 1);
                } else if (temp_r3_3 > arg_sp10) {
                    M2C_FIELD(temp_r5, s16 *, 0x18) = (s16) (M2C_FIELD(temp_r5, s16 *, 0x18) - 1);
                }
                temp_r3_4 = M2C_FIELD(temp_r5, s16 *, 0x18);
                if (arg_sp10 != temp_r3_4) {
                    arg_sp10 = temp_r3_4;
                }
            } else {
                M2C_FIELD(temp_r5, s16 *, 0x18) = arg_sp10;
            }
        }
        temp_r29 = arg0 * 0x48;
        temp_r3_5 = (u8 *)&lbl_802A2B60 + temp_r29;
        phi_r3 = (u32) temp_r3_5;
        if ((s8) M2C_FIELD(temp_r3_5, u8 *, 0x13) == 0) {
            temp_r3_6 = (u8 *)&lbl_802B2530 + (arg0 << 5);
            M2C_FIELD(temp_r3_6, s8 *, 0x1F) = 0;
            phi_r3 = (u32) temp_r3_6;
        }
        if (temp_r27 <= 0x14U) {
            phi_r3 = (u32) &jumptable_802267D8;
            switch (temp_r27) {                     /* switch 1 */
            case 15:                                /* switch 1 */
                fn_80039138(&arg_sp20, *((u8 *)&lbl_803851D8 + (lbl_80385D00 * 4)), (s32) arg1, (s32) arg2, 1);
                arg_sp4C = 4;
                arg_sp5C = *((u8 *)&lbl_80225D10 + (lbl_80385D00 * 0x1C));
                if ((s16) arg5 != 0) {
                    arg_sp50 = M2C_FIELD(&lbl_80225D50, f32 *, 0x10);
                    arg_sp54 = M2C_FIELD(&lbl_80225D50, f32 *, 0x14);
                    arg_sp58 = M2C_FIELD(&lbl_80225D50, f32 *, 0x18);
                    arg_sp5C = lbl_80387380;
                }
                phi_r3 = fn_8016F89C((u32) &arg_sp20);
                if ((s16) arg5 != 0) {
                    fn_80039138(&arg_sp20, *((u8 *)&lbl_803851D8 + (lbl_80385D00 * 4)) + 0x20, (s32) arg1, (s32) arg2, 1);
                    arg_sp4C = 4;
                    temp_r24_2 = (u8 *)&lbl_802B2530 + (arg0 << 5);
                    arg_sp48 = M2C_FIELD(temp_r24_2, s32 *, 0x14);
                    arg_sp5C = *((u8 *)&lbl_80225D10 + (lbl_80385D00 * 0x1C));
                    fn_8016F89C((u32) &arg_sp20);
                    temp_r3 = M2C_FIELD(temp_r24_2, s32 *, 0x14);
                    M2C_FIELD(temp_r24_2, s32 *, 0x14) = (s32) -((lbl_80387414 * lbl_80385B00) - (f32) temp_r3);
                    return (u32) temp_r3;
                }
                /* Duplicate return node #143. Try simplifying control flow for better match */
                return phi_r3;
            case 0:                                 /* switch 1 */
                fn_80039138(&arg_sp20, *((u8 *)&lbl_803851D8 + (lbl_80385D00 * 4)) + 0x220, (s32) arg1, (s32) arg2, 1);
                if ((s16) arg5 != 0) {
                    arg_sp50 = M2C_FIELD(&lbl_80225D50, f32 *, 0x10);
                    arg_sp54 = M2C_FIELD(&lbl_80225D50, f32 *, 0x14);
                    arg_sp58 = M2C_FIELD(&lbl_80225D50, f32 *, 0x18);
                    arg_sp5C = lbl_80387380;
                }
                arg_sp5C = *((u8 *)&lbl_80225D10 + (lbl_80385D00 * 0x1C));
                arg_sp4C = 3;
                arg_sp24 = -(((f32) arg_sp10 * lbl_80385CEC) - (f32) (s16) arg2);
                fn_8016F89C((u32) &arg_sp20);
                arg_sp48 += 0x4000;
                arg_sp20 = ((f32) arg_sp10 * lbl_80385CE8) + (f32) (s16) arg1;
                arg_sp24 = (f32) (s16) arg2;
                fn_8016F89C((u32) &arg_sp20);
                arg_sp9C = (s16) arg1 ^ 0x80000000;
                arg_sp98 = 0x43300000;
                arg_sp48 += 0x4000;
                arg_sp24 = ((f32) arg_sp10 * lbl_80385CEC) + (f32) (s16) arg2;
                arg_sp20 = (f32) (s16) arg1;
                fn_8016F89C((u32) &arg_sp20);
                arg_sp48 += 0x4000;
                arg_sp20 = -(((f32) arg_sp10 * lbl_80385CE8) - (f32) (s16) arg1);
                arg_sp24 = (f32) (s16) arg2;
                fn_8016F89C((u32) &arg_sp20);
                temp_r29_2 = arg0 << 5;
                temp_r4 = (u8 *)&lbl_802B2530 + temp_r29_2;
                temp_r25 = M2C_FIELD(temp_r4, u32 *, 0xC);
                temp_r0 = arg_sp10 + ((s16) M2C_FIELD(temp_r4, s16 *, 8) / 256);
                phi_r8 = -1U;
                if ((s16) arg5 != 0) {
                    phi_r8 = 1U;
                }
                fn_80039918(arg1, arg2, (u32) temp_r0, temp_r25, 2U, phi_r8, 1U, lbl_80387370, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
                temp_r5_2 = (u8 *)&lbl_802B2530 + temp_r29_2;
                phi_r3 = (u32) &lbl_802B2530;
                if ((u8) M2C_FIELD(temp_r5_2, u8 *, 0x1E) != 0) {
                    temp_r0_2 = (s16) M2C_FIELD(temp_r5_2, s16 *, 0x10) >> 8;
                    phi_f30 = lbl_80387418 * M2C_FIELD(((u8 *)&lbl_80225D10 + (lbl_80385D00 * 0x1C)), f32 *, 4);
                    phi_r0_4 = (s16) temp_r0_2;
                    if ((s16) temp_r0_2 > 0xA) {
                        phi_r0_4 = 0xA - ((s16) temp_r0_2 - 0xA);
                    }
                    temp_f31 = lbl_80387418;
                    phi_r23 = 1;
                    phi_r27 = phi_r0_4;
loop_37:
                    temp_r3_2 = M2C_FIELD(((u8 *)&lbl_802B2530 + temp_r29_2), u8 *, 0x1E);
                    if (phi_r23 < (s32) (temp_r3_2 + 1)) {
                        phi_r8_2 = -1U;
                        if ((s16) arg5 != 0) {
                            phi_r8_2 = 1U;
                        }
                        fn_80038E68(arg1, arg2, (u32) (s16) (temp_r0 + phi_r27), temp_r25, 2U, phi_r8_2, 1U, lbl_80387370, phi_f30, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
                        phi_r23 += 1;
                        phi_r27 += phi_r0_4;
                        phi_f30 *= temp_f31;
                        goto loop_37;
                    }
                    return (u32) temp_r3_2;
                }
                /* Duplicate return node #143. Try simplifying control flow for better match */
                return phi_r3;
            case 9:                                 /* switch 1 */
                fn_80039138(&arg_sp20, *((u8 *)&lbl_803851D8 + (lbl_80385D00 * 4)) + 0x280, (s32) arg1, (s32) arg2, 1);
                if ((s16) arg5 != 0) {
                    arg_sp50 = M2C_FIELD(&lbl_80225D50, f32 *, 0x10);
                    arg_sp54 = M2C_FIELD(&lbl_80225D50, f32 *, 0x14);
                    arg_sp58 = M2C_FIELD(&lbl_80225D50, f32 *, 0x18);
                    arg_sp5C = lbl_80387380;
                }
                arg_sp5C = *((u8 *)&lbl_80225D10 + (lbl_80385D00 * 0x1C));
                phi_r27_2 = 0;
                do {
                    if (phi_r27_2 > 1) {
                        phi_f0 = ((f32) arg_sp10 * lbl_80385CE8) + (f32) (s16) arg1;
                    } else {
                        phi_f0 = -(((f32) arg_sp10 * lbl_80385CE8) - (f32) (s16) arg1);
                    }
                    arg_sp20 = phi_f0;
                    if ((phi_r27_2 == 1) || (phi_r27_2 == 2)) {
                        arg_sp24 = ((f32) arg_sp10 * lbl_80385CEC) + (f32) (s16) arg2;
                    } else {
                        arg_sp24 = -(((f32) arg_sp10 * lbl_80385CEC) - (f32) (s16) arg2);
                    }
                    fn_8016F89C((u32) &arg_sp20);
                    temp_r27_2 = phi_r27_2 + 1;
                    arg_sp48 -= 0x4000;
                    phi_r27_2 = temp_r27_2;
                } while (temp_r27_2 < 4);
                fn_80039138(&arg_sp20, *((u8 *)&lbl_803851D8 + (lbl_80385D00 * 4)) + 0x2A0, (s32) arg1, (s32) arg2, 1);
                arg_sp4C = 4;
                temp_r24 = arg0 << 5;
                arg_sp5C = M2C_FIELD(((u8 *)&lbl_80225D10 + (lbl_80385D00 * 0x1C)), f32 *, 0x18);
                arg_sp48 = M2C_FIELD(((u8 *)&lbl_802B2530 + temp_r24), s32 *, 0xC);
                fn_8016F89C((u32) &arg_sp20);
                phi_r8_3 = -1U;
                if ((s16) arg5 != 0) {
                    phi_r8_3 = 1U;
                }
                return fn_80039918(arg1, arg2, (u32) (s16) (arg_sp10 + (((s16) M2C_FIELD(((u8 *)&lbl_802B2530 + temp_r24), s16 *, 8) / 256) - 3)), 0U, 3U, phi_r8_3, 1U, lbl_80387370, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
            case 1:                                 /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 0) {
                    arg_sp10 = 0x23;
                }
                phi_r25 = 0x1B;
                phi_r3_2 = -1;
                if ((s16) arg5 != 0) {
                    phi_r3_2 = 1;
                }
                phi_r7 = 4U;
                phi_r26 = phi_r3_2;
                if ((s16) arg5 != 0) {
                    phi_r7 = 5U;
                }
                fn_80039918(arg1, arg2, (u32) (s16) (arg_sp10 + ((s16) M2C_FIELD(((u8 *)&lbl_802B2530 + (arg0 << 5)), s16 *, 8) / 256)), 0U, phi_r7, -1U, 1U, lbl_80387370, farg1, farg2, farg3, M2C_ERROR(/* Read from unset register $f5 */));
block_65:
                fn_80039138(&arg_sp20, *((u8 *)&lbl_803851D8 + (lbl_80385D00 * 4)) + 0x300, (s32) arg1, (s32) arg2, 1);
                if (phi_r26 >= 0) {
                    temp_r0_3 = phi_r26 * 0x10;
                    arg_sp5C = lbl_80387380;
                    temp_r3_7 = (u8 *)&lbl_80225D50 + temp_r0_3;
                    arg_sp50 = *((u8 *)&lbl_80225D50 + temp_r0_3);
                    arg_sp54 = M2C_FIELD(temp_r3_7, f32 *, 4);
                    arg_sp58 = M2C_FIELD(temp_r3_7, f32 *, 8);
                }
                arg_sp5C = *((u8 *)&lbl_80225D10 + (lbl_80385D00 * 0x1C));
                arg_sp4C = 3;
                arg_sp24 = -(((f32) arg_sp10 * lbl_80385CEC) - (f32) (s16) arg2);
                fn_8016F89C((u32) &arg_sp20);
                arg_sp48 += 0x4000;
                arg_sp20 = ((f32) arg_sp10 * lbl_80385CE8) + (f32) (s16) arg1;
                arg_sp24 = (f32) (s16) arg2;
                fn_8016F89C((u32) &arg_sp20);
                arg_sp9C = (s16) arg1 ^ 0x80000000;
                arg_sp98 = 0x43300000;
                arg_sp48 += 0x4000;
                arg_sp24 = ((f32) arg_sp10 * lbl_80385CEC) + (f32) (s16) arg2;
                arg_sp20 = (f32) (s16) arg1;
                fn_8016F89C((u32) &arg_sp20);
                arg_sp48 += 0x4000;
                arg_sp20 = -(((f32) arg_sp10 * lbl_80385CE8) - (f32) (s16) arg1);
                arg_sp24 = (f32) (s16) arg2;
                phi_r3 = fn_8016F89C((u32) &arg_sp20);
                if (((s32) temp_r27 == 1) || ((s32) temp_r27 == 2)) {
                    fn_80039138(&arg_sp20, *((u8 *)&lbl_803851D8 + (lbl_80385D00 * 4)) + 0x320, (s32) arg1, (s32) arg2, 1);
                    arg_sp5C = M2C_FIELD(((u8 *)&lbl_80225D10 + (lbl_80385D00 * 0x1C)), f32 *, 8);
                    arg_sp24 = -((lbl_80387394 * lbl_80385CEC) - (f32) (s16) arg2);
                    arg_sp28 += lbl_8038741C;
                    arg_sp4C = 4;
                    temp_r3_8 = fn_8001DB04(arg0) + 0x40;
                    if (temp_r3_8 != NULL) {
                        arg_sp48 = M2C_FIELD(temp_r3_8, s32 *, 0x58);
                    }
                    phi_r3 = fn_8016F89C((u32) &arg_sp20);
                    if ((s32) lbl_80385D00 == 0) {
                        temp_r28 = arg0 << 5;
                        temp_r27_3 = (u8 *)&lbl_802B2530 + temp_r28;
                        temp_r0_4 = M2C_FIELD(temp_r27_3, u8 *, 0x1F);
                        switch ((s32) temp_r0_4) {  /* switch 2; irregular */
                        case 0:                     /* switch 2 */
                            temp_r3_9 = (u8 *)&lbl_802B2530 + temp_r28;
                            M2C_FIELD(temp_r3_9, s16 *, 0x1C) = 0;
                            M2C_FIELD(temp_r3_9, f32 *, 4) = (f32) lbl_80387370;
                            M2C_FIELD(temp_r27_3, u8 *, 0x1F) = (u8) (M2C_FIELD(temp_r27_3, u8 *, 0x1F) + 1);
                            /* fallthrough */
                        case 1:                     /* switch 2 */
                            fn_80039138(&arg_sp20, *((u8 *)&lbl_803851D8 + (lbl_80385D00 * 4)) + 0x3E0, (s32) arg1, (s32) arg2, 1);
                            temp_r4_2 = (u8 *)&lbl_802B2530 + temp_r28;
                            M2C_FIELD(temp_r4_2, f32 *, 4) = (f32) (M2C_FIELD(temp_r4_2, f32 *, 4) + lbl_80385B08);
                            arg_sp3C = lbl_80387420;
                            arg_sp34 = lbl_80387420 * (f32) M2C_FIELD(temp_r4_2, s16 *, 0x1C);
                            if (M2C_FIELD(temp_r4_2, f32 *, 4) > lbl_80387424) {
                                M2C_FIELD(temp_r4_2, f32 *, 4) = (f32) lbl_80387370;
                                M2C_FIELD(temp_r4_2, s16 *, 0x1C) = (s16) (M2C_FIELD(temp_r4_2, s16 *, 0x1C) + 1);
                            }
                            if ((s16) M2C_FIELD(temp_r4_2, s16 *, 0x1C) > 4) {
                                M2C_FIELD(temp_r27_3, u8 *, 0x1F) = (u8) (M2C_FIELD(temp_r27_3, u8 *, 0x1F) + 1);
                            }
                            break;
                        case 2:                     /* switch 2 */
                            if ((s16) M2C_FIELD(((u8 *)&lbl_802A2B60 + temp_r29), s16 *, 0x1C) > 0) {
                                fn_80039138(&arg_sp20, *((u8 *)&lbl_803851D8 + (lbl_80385D00 * 4)) + (phi_r25 << 5), (s32) arg1, (s32) arg2, 1);
                            } else {
                                fn_80039138(&arg_sp20, *((u8 *)&lbl_803851D8 + (lbl_80385D00 * 4)) + 0x3C0, (s32) arg1, (s32) arg2, 1);
                            }
                            break;
                        }
                        arg_sp5C = *((u8 *)&lbl_80225D10 + (lbl_80385D00 * 0x1C));
                        arg_sp24 = ((f32) (arg_sp10 + 4) * lbl_80385CEC) + (f32) (s16) arg2;
                        return fn_8016F89C((u32) &arg_sp20);
                    }
                    /* Duplicate return node #143. Try simplifying control flow for better match */
                    return phi_r3;
                }
                /* Duplicate return node #143. Try simplifying control flow for better match */
                return phi_r3;
            case 2:                                 /* switch 1 */
                if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13D) == 0) {
                    arg_sp10 = 0x23;
                }
                phi_r26 = 5;
                phi_r4 = 0x1C;
                if ((u32) (M2C_FIELD(((u8 *)&lbl_802A2B60 + temp_r29), s32 *, 0x28) + 0x10000) != 0xFFFF) {
                    phi_r4 = 0x1D;
                }
                phi_r25 = phi_r4;
                goto block_65;
            case 3:                                 /* switch 1 */
                phi_r27_3 = -1;
                phi_r26_2 = 0x1B;
                if ((s16) arg5 != 0) {
                    phi_r27_3 = 1;
                }
                phi_r7_2 = 4U;
                if ((s16) arg5 != 0) {
                    phi_r7_2 = 5U;
                }
                fn_80039918(arg1, arg2, (u32) (s16) (arg_sp10 + ((s16) M2C_FIELD(((u8 *)&lbl_802B2530 + (arg0 << 5)), s16 *, 8) / 256)), 0U, phi_r7_2, -1U, 1U, lbl_80387370, farg1, farg2, farg3, M2C_ERROR(/* Read from unset register $f5 */));
block_95:
                fn_80039138(&arg_sp20, *((u8 *)&lbl_803851D8 + (lbl_80385D00 * 4)) + 0x340, (s32) arg1, (s32) arg2, 1);
                if (phi_r27_3 >= 0) {
                    temp_r0_5 = phi_r27_3 * 0x10;
                    arg_sp5C = lbl_80387380;
                    temp_r3_10 = (u8 *)&lbl_80225D50 + temp_r0_5;
                    arg_sp50 = *((u8 *)&lbl_80225D50 + temp_r0_5);
                    arg_sp54 = M2C_FIELD(temp_r3_10, f32 *, 4);
                    arg_sp58 = M2C_FIELD(temp_r3_10, f32 *, 8);
                }
                arg_sp5C = *((u8 *)&lbl_80225D10 + (lbl_80385D00 * 0x1C));
                arg_sp4C = 3;
                arg_sp24 = -(((f32) arg_sp10 * lbl_80385CEC) - (f32) (s16) arg2);
                fn_8016F89C((u32) &arg_sp20);
                arg_sp48 += 0x4000;
                arg_sp20 = ((f32) arg_sp10 * lbl_80385CE8) + (f32) (s16) arg1;
                arg_sp24 = (f32) (s16) arg2;
                fn_8016F89C((u32) &arg_sp20);
                arg_sp9C = (s16) arg1 ^ 0x80000000;
                arg_sp98 = 0x43300000;
                arg_sp48 += 0x4000;
                arg_sp24 = ((f32) arg_sp10 * lbl_80385CEC) + (f32) (s16) arg2;
                arg_sp20 = (f32) (s16) arg1;
                fn_8016F89C((u32) &arg_sp20);
                arg_sp48 += 0x4000;
                arg_sp20 = -(((f32) arg_sp10 * lbl_80385CE8) - (f32) (s16) arg1);
                arg_sp24 = (f32) (s16) arg2;
                fn_8016F89C((u32) &arg_sp20);
                fn_80039138(&arg_sp20, *((u8 *)&lbl_803851D8 + (lbl_80385D00 * 4)) + 0x320, (s32) arg1, (s32) arg2, 1);
                arg_sp5C = M2C_FIELD(((u8 *)&lbl_80225D10 + (lbl_80385D00 * 0x1C)), f32 *, 8);
                arg_sp24 = -((lbl_80387394 * lbl_80385CEC) - (f32) (s16) arg2);
                arg_sp28 += lbl_8038741C;
                arg_sp4C = 4;
                phi_r3 = fn_8016F89C((u32) &arg_sp20);
                if ((s32) lbl_80385D00 == 0) {
                    temp_r27_4 = arg0 << 5;
                    temp_r28_2 = (u8 *)&lbl_802B2530 + temp_r27_4;
                    temp_r0_6 = M2C_FIELD(temp_r28_2, u8 *, 0x1F);
                    switch ((s32) temp_r0_6) {      /* switch 3; irregular */
                    case 0:                         /* switch 3 */
                        temp_r3_11 = (u8 *)&lbl_802B2530 + temp_r27_4;
                        M2C_FIELD(temp_r3_11, s16 *, 0x1C) = 0;
                        M2C_FIELD(temp_r3_11, f32 *, 4) = (f32) lbl_80387370;
                        M2C_FIELD(temp_r28_2, u8 *, 0x1F) = (u8) (M2C_FIELD(temp_r28_2, u8 *, 0x1F) + 1);
                        /* fallthrough */
                    case 1:                         /* switch 3 */
                        fn_80039138(&arg_sp20, *((u8 *)&lbl_803851D8 + (lbl_80385D00 * 4)) + 0x400, (s32) arg1, (s32) arg2, 1);
                        temp_r4_3 = (u8 *)&lbl_802B2530 + temp_r27_4;
                        M2C_FIELD(temp_r4_3, f32 *, 4) = (f32) (M2C_FIELD(temp_r4_3, f32 *, 4) + lbl_80385B08);
                        arg_sp3C = lbl_80387428;
                        arg_sp34 = lbl_80387428 * (f32) M2C_FIELD(temp_r4_3, s16 *, 0x1C);
                        if (M2C_FIELD(temp_r4_3, f32 *, 4) > lbl_80387424) {
                            M2C_FIELD(temp_r4_3, f32 *, 4) = (f32) lbl_80387370;
                            M2C_FIELD(temp_r4_3, s16 *, 0x1C) = (s16) (M2C_FIELD(temp_r4_3, s16 *, 0x1C) + 1);
                        }
                        if ((s16) M2C_FIELD(temp_r4_3, s16 *, 0x1C) > 3) {
                            M2C_FIELD(temp_r28_2, u8 *, 0x1F) = (u8) (M2C_FIELD(temp_r28_2, u8 *, 0x1F) + 1);
                        }
                        break;
                    case 2:                         /* switch 3 */
                        fn_80039138(&arg_sp20, *((u8 *)&lbl_803851D8 + (lbl_80385D00 * 4)) + (phi_r26_2 << 5), (s32) arg1, (s32) arg2, 1);
                        break;
                    }
                    arg_sp5C = *((u8 *)&lbl_80225D10 + (lbl_80385D00 * 0x1C));
                    arg_sp24 = ((f32) (arg_sp10 + 4) * lbl_80385CEC) + (f32) (s16) arg2;
                    return fn_8016F89C((u32) &arg_sp20);
                }
                /* Duplicate return node #143. Try simplifying control flow for better match */
                return phi_r3;
            case 4:                                 /* switch 1 */
                phi_r26_2 = 0x1C;
                if ((u32) (M2C_FIELD(((u8 *)&lbl_802A2B60 + temp_r29), s32 *, 0x28) + 0x10000) != 0xFFFF) {
                    phi_r26_2 = 0x1D;
                }
                phi_r27_3 = 5;
                goto block_95;
            case 5:                                 /* switch 1 */
                fn_80039138(&arg_sp20, *((u8 *)&lbl_803851D8 + (lbl_80385D00 * 4)) + 0x160, (s32) arg1, (s32) arg2, 1);
                arg_sp4C = 4;
                arg_sp5C = *((u8 *)&lbl_80225D10 + (lbl_80385D00 * 0x1C));
                fn_8016F89C((u32) &arg_sp20);
                arg_spC8 = 0x43300000;
                temp_r4_4 = *((u8 *)&lbl_803851D8 + (lbl_80385D00 * 4));
                temp_r7 = M2C_FIELD(temp_r4_4, s16 *, 0x164);
                arg_spCC = temp_r7 ^ 0x80000000;
                temp_f31_2 = ((f32) temp_r7 + (f32) M2C_FIELD(temp_r4_4, s16 *, 0x184)) * lbl_803873AC;
                fn_80039138(&arg_sp20, temp_r4_4 + 0x180, (s32) arg1, (s32) arg2, 1);
                arg_sp4C = 4;
                arg_sp5C = *((u8 *)&lbl_80225D10 + (lbl_80385D00 * 0x1C));
                arg_sp20 = (f32) (s16) arg1 - temp_f31_2;
                return fn_8016F89C((u32) &arg_sp20);
            case 6:                                 /* switch 1 */
                fn_80039138(&arg_sp20, *((u8 *)&lbl_803851D8 + (lbl_80385D00 * 4)) + 0x1A0, (s32) arg1, (s32) arg2, 1);
                arg_sp4C = 4;
                arg_sp5C = *((u8 *)&lbl_80225D10 + (lbl_80385D00 * 0x1C));
                return fn_8016F89C((u32) &arg_sp20);
            case 7:                                 /* switch 1 */
                fn_80039138(&arg_sp20, *((u8 *)&lbl_803851D8 + (lbl_80385D00 * 4)) + 0x1C0, (s32) arg1, (s32) arg2, 1);
                arg_sp4C = 4;
                arg_sp5C = *((u8 *)&lbl_80225D10 + (lbl_80385D00 * 0x1C));
                return fn_8016F89C((u32) &arg_sp20);
            case 8:                                 /* switch 1 */
                fn_80039138(&arg_sp20, *((u8 *)&lbl_803851D8 + (lbl_80385D00 * 4)) + 0x1E0, (s32) arg1, (s32) arg2, 1);
                arg_sp4C = 4;
                arg_sp5C = *((u8 *)&lbl_80225D10 + (lbl_80385D00 * 0x1C));
                fn_8016F89C((u32) &arg_sp20);
                fn_80039138(&arg_sp20, *((u8 *)&lbl_803851D8 + (lbl_80385D00 * 4)) + 0x200, (s32) arg1, (s32) arg2, 1);
                temp_r4_5 = (u8 *)&lbl_802B2530 + (arg0 << 5);
                M2C_FIELD(temp_r4_5, s16 *, 0x1A) = (s16) (M2C_FIELD(temp_r4_5, s16 *, 0x1A) + 1);
                temp_r0_7 = M2C_FIELD(temp_r4_5, s16 *, 0x1A);
                arg_sp28 -= lbl_8038741C;
                if (temp_r0_7 < 0xA) {
                    arg_sp50 = M2C_FIELD(&lbl_80225D50, f32 *, 0x90);
                    arg_sp54 = M2C_FIELD(&lbl_80225D50, f32 *, 0x94);
                    arg_sp58 = M2C_FIELD(&lbl_80225D50, f32 *, 0x98);
                    arg_sp5C = lbl_80387380;
                } else if (temp_r0_7 > 0x14) {
                    M2C_FIELD(temp_r4_5, s16 *, 0x1A) = 0;
                }
                arg_sp4C = 4;
                return fn_8016F89C((u32) &arg_sp20);
            case 10:                                /* switch 1 */
                temp_r4_6 = *((u8 *)&lbl_803851D8 + (lbl_80385D00 * 4));
                temp_f31_3 = lbl_80385CEC * (f32) M2C_FIELD(temp_r4_6, s16 *, 0x106);
                fn_80039138(&arg_sp20, temp_r4_6 + 0x120, (s32) arg1, (s32) arg2, 1);
                arg_sp4C = 3;
                arg_sp5C = M2C_FIELD(((u8 *)&lbl_80225D10 + (lbl_80385D00 * 0x1C)), f32 *, 0x10);
                arg_sp24 = (f32) (s16) arg2 + temp_f31_3;
                fn_8016F89C((u32) &arg_sp20);
                arg_sp48 += 0x8000;
                arg_sp24 = (f32) (s16) arg2 - temp_f31_3;
                fn_8016F89C((u32) &arg_sp20);
                temp_r4_7 = *((u8 *)&lbl_803851D8 + (lbl_80385D00 * 4));
                temp_f31_4 = -((lbl_80385CEC * (f32) ((s16) M2C_FIELD(temp_r4_7, s16 *, 0x106) / 4)) - temp_f31_3);
                fn_80039138(&arg_sp20, temp_r4_7 + 0x100, (s32) arg1, (s32) arg2, 1);
                arg_sp4C = 3;
                arg_sp5C = M2C_FIELD(((u8 *)&lbl_80225D10 + (lbl_80385D00 * 0x1C)), f32 *, 0xC);
                arg_sp28 -= lbl_8038741C;
                arg_sp24 = (f32) (s16) arg2 + temp_f31_4;
                fn_8016F89C((u32) &arg_sp20);
                arg_sp48 += 0x8000;
                arg_sp24 = (f32) (s16) arg2 - temp_f31_4;
                return fn_8016F89C((u32) &arg_sp20);
            case 11:                                /* switch 1 */
                fn_80039138(&arg_sp20, *((u8 *)&lbl_803851D8 + (lbl_80385D00 * 4)) + 0x140, (s32) arg1, (s32) arg2, 1);
                arg_sp4C = 4;
                arg_sp5C = M2C_FIELD(((u8 *)&lbl_80225D10 + (lbl_80385D00 * 0x1C)), f32 *, 0xC);
                return fn_8016F89C((u32) &arg_sp20);
            case 12:                                /* switch 1 */
                fn_80039138(&arg_sp20, *((u8 *)&lbl_803851D8 + (lbl_80385D00 * 4)) + 0x2C0, (s32) arg1, (s32) arg2, 1);
                if ((s16) arg5 != 0) {
                    arg_sp50 = M2C_FIELD(&lbl_80225D50, f32 *, 0x10);
                    arg_sp54 = M2C_FIELD(&lbl_80225D50, f32 *, 0x14);
                    arg_sp58 = M2C_FIELD(&lbl_80225D50, f32 *, 0x18);
                    arg_sp5C = lbl_80387380;
                }
                arg_sp5C = *((u8 *)&lbl_80225D10 + (lbl_80385D00 * 0x1C));
                phi_r27_4 = 0;
                do {
                    if (phi_r27_4 > 1) {
                        phi_f0_2 = ((f32) arg_sp10 * lbl_80385CE8) + (f32) (s16) arg1;
                    } else {
                        phi_f0_2 = -(((f32) arg_sp10 * lbl_80385CE8) - (f32) (s16) arg1);
                    }
                    arg_sp20 = phi_f0_2;
                    if ((phi_r27_4 == 1) || (phi_r27_4 == 2)) {
                        arg_sp24 = ((f32) arg_sp10 * lbl_80385CEC) + (f32) (s16) arg2;
                    } else {
                        arg_sp24 = -(((f32) arg_sp10 * lbl_80385CEC) - (f32) (s16) arg2);
                    }
                    fn_8016F89C((u32) &arg_sp20);
                    temp_r27_5 = phi_r27_4 + 1;
                    arg_sp48 -= 0x4000;
                    phi_r27_4 = temp_r27_5;
                } while (temp_r27_5 < 4);
                phi_r8_4 = -1U;
                if ((s16) arg5 != 0) {
                    phi_r8_4 = 1U;
                }
                return fn_80038E68(arg1, arg2, (u32) (s16) (arg_sp10 + (((s16) M2C_FIELD(((u8 *)&lbl_802B2530 + (arg0 << 5)), s16 *, 8) / 256) - 3)), 0U, 0x17U, phi_r8_4, 1U, lbl_80387370, lbl_803873AC, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
            case 13:                                /* switch 1 */
                phi_r0_2 = 6;
                if ((u32) ((fn_80123E80() >> 0x1FU) ^ 1) != 0) {
                    phi_r0_2 = 0x23;
                }
block_139:
                fn_80039138(&arg_sp20, *((u8 *)&lbl_803851D8 + (lbl_80385D00 * 4)) + (phi_r0_2 << 5), (s32) arg1, (s32) arg2, 1);
                arg_sp4C = 4;
                arg_sp5C = M2C_FIELD(((u8 *)&lbl_80225D10 + (lbl_80385D00 * 0x1C)), f32 *, 0x14);
                return fn_8016F89C((u32) &arg_sp20);
            case 14:                                /* switch 1 */
                phi_r0_2 = 7;
                if ((u32) ((fn_80123E80() >> 0x1FU) ^ 1) != 0) {
                    phi_r0_2 = 0x24;
                }
                goto block_139;
            case 19:                                /* switch 1 */
                phi_r0_3 = 0x21;
block_142:
                fn_80039138(&arg_sp20, *((u8 *)&lbl_803851D8 + (lbl_80385D00 * 4)) + (phi_r0_3 << 5), (s32) arg1, (s32) arg2, 1);
                arg_sp4C = 4;
                arg_sp5C = *((u8 *)&lbl_80225D10 + (lbl_80385D00 * 0x1C));
                phi_r3 = fn_8016F89C((u32) &arg_sp20);
                /* Duplicate return node #143. Try simplifying control flow for better match */
                return phi_r3;
            case 20:                                /* switch 1 */
                phi_r0_3 = 0x22;
                goto block_142;
            }
        } else {
            /* Duplicate return node #143. Try simplifying control flow for better match */
            return phi_r3;
        }
    } else {
    case 16:                                        /* switch 1 */
    case 17:                                        /* switch 1 */
    case 18:                                        /* switch 1 */
        return phi_r3;
    }
}