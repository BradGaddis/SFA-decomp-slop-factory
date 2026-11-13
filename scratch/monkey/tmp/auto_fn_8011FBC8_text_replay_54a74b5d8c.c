#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
extern u32 lbl_80385AE8;
extern f32 lbl_80385B08;
extern const f32 lbl_8038A6D8;
extern const f32 lbl_8038A720;
extern f32 lbl_8038A740;
extern f32 lbl_8038A758;
extern const f32 lbl_8038A774;
extern const f32 lbl_8038A7A8;
extern const f32 lbl_8038A7AC;
extern const f32 lbl_8038A7B0;
extern f32 lbl_8038A7B4;

u32 fn_8011FBC8(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    u8 sp_frame[32] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(u32 *)(sp_frame - 0x10))
#define arg_sp14 (*(f32 *)(sp_frame - 0xC))
#define arg_sp18 (*(f32 *)(sp_frame - 0x8))
#define arg_sp1C (*(f32 *)(sp_frame - 0x4))
#define arg_sp20 (*(f32 *)(sp_frame + 0x0))
#define arg_sp24 (*(f32 *)(sp_frame + 0x4))
#define arg_sp28 (*(f32 *)(sp_frame + 0x8))
#define arg_sp2C (*(f32 *)(sp_frame + 0xC))
#define arg_sp30 (*(f32 *)(sp_frame + 0x10))
#define arg_sp34 (*(f32 *)(sp_frame + 0x14))
#define arg_sp38 (*(f32 *)(sp_frame + 0x18))
#define arg_sp3C (*(f32 *)(sp_frame + 0x1C))
#define arg_sp40 (*(f32 *)(sp_frame + 0x20))
#define arg_sp50 (*(f32 *)(sp_frame + 0x30))
#define arg_sp54 (*(f32 *)(sp_frame + 0x34))
#define arg_sp58 (*(f32 *)(sp_frame + 0x38))

    f32 temp_f1;
    f32 temp_f1_10;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f1_5;
    f32 temp_f1_6;
    f32 temp_f1_7;
    f32 temp_f1_8;
    f32 temp_f1_9;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f2_4;
    f32 temp_f2_5;
    s32 temp_r30;
    s32 temp_r3_5;
    s32 temp_r3_6;
    s32 temp_r3_7;
    s32 temp_r3_9;
    u32 temp_r3_10;
    u32 temp_r3_11;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 temp_ret_3;
    u32 temp_ret_4;
    u32 temp_ret_5;
    u32 temp_ret_6;
    u32 temp_ret_7;
    u32 temp_ret_8;
    u8 temp_r0;
    u8 *temp_r31;
    u8 *temp_r3;
    u8 *temp_r3_2;
    u8 *temp_r3_3;
    u8 *temp_r3_4;
    u8 *temp_r3_8;
    f32 phi_f1;
    f32 phi_f1_2;
    u32 phi_r0;
    u8 phi_r0_2;
    f32 phi_f1_3;
    u32 phi_r0_3;
    f32 phi_f1_4;
    u32 phi_r0_4;
    f32 phi_f1_5;
    u32 phi_r0_5;
    u8 phi_r0_6;
    u32 phi_r3;
    u32 phi_r3_2;
    u32 phi_r3_3;
    u32 phi_r3_4;
    u32 phi_r3_5;

    temp_r30 = arg2 * 0x14;
    temp_r31 = arg0 + temp_r30;
    temp_r0 = M2C_FIELD(temp_r31, u8 *, 0xE0);
    arg_sp10 = lbl_80385AE8 % M2C_FIELD(&lbl_802A2B60, u8 *, 0x153);
    __typeof__(fn_8015ECE4(temp_f1, temp_f2, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */))) __m2c_bw1;
    __typeof__(fn_8015ECE4(temp_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */))) __m2c_bw2;
    __typeof__(fn_8015ECE4(temp_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */))) __m2c_bw3;
    __typeof__(fn_8015ECE4(temp_f1_3, temp_f2_2, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */))) __m2c_bw4;
    __typeof__(fn_8015ECE4(temp_f1_5, temp_f2_3, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */))) __m2c_bw5;
    __typeof__(fn_8015ECE4(temp_f1_7, temp_f2_4, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */))) __m2c_bw6;
    __typeof__(fn_8015ECE4(temp_f1_9, temp_f2_5, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */))) __m2c_bw7;
    if ((u32) (s8) temp_r0 <= 7U) {
        phi_r3_5 = (u32) &jumptable_8025FF6C;
        switch ((s8) temp_r0) {
        case 1:
            M2C_FIELD(temp_r31, f32 *, 0xD0) = (f32) ((lbl_8038A758 * lbl_80385B08) + M2C_FIELD(temp_r31, f32 *, 0xD0));
            M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
            if (M2C_FIELD(temp_r31, f32 *, 0xD0) == lbl_8038A7A8) {
                M2C_FIELD(temp_r31, f32 *, 0xD0) = (f32) lbl_8038A7A8;
                M2C_FIELD(temp_r31, u8 *, 0xE0) = 2U;
                return (u32) &jumptable_8025FF6C;
            }
            /* Duplicate return node #62. Try simplifying control flow for better match */
            return phi_r3_5;
        case 2:
            M2C_FIELD(temp_r31, f32 *, 0xD4) = (f32) ((lbl_8038A758 * lbl_80385B08) + M2C_FIELD(temp_r31, f32 *, 0xD4));
            M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
            if (M2C_FIELD(temp_r31, f32 *, 0xD4) == lbl_8038A7AC) {
                M2C_FIELD(temp_r31, f32 *, 0xD4) = (f32) lbl_8038A7AC;
                M2C_FIELD(temp_r31, u8 *, 0xE0) = 3U;
                return (u32) &jumptable_8025FF6C;
            }
            /* Duplicate return node #62. Try simplifying control flow for better match */
            return phi_r3_5;
        case 3:
            M2C_FIELD(temp_r31, f32 *, 0xD8) = (f32) ((lbl_8038A7B0 * lbl_80385B08) + M2C_FIELD(temp_r31, f32 *, 0xD8));
            M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
            if (M2C_FIELD(temp_r31, f32 *, 0xD8) == lbl_8038A740) {
                M2C_FIELD(temp_r31, f32 *, 0xD8) = (f32) lbl_8038A740;
                M2C_FIELD(temp_r31, u8 *, 0xE0) = 4U;
                M2C_FIELD(temp_r31, f32 *, 0xDC) = (f32) lbl_8038A6D8;
                return (u32) &jumptable_8025FF6C;
            }
            /* Duplicate return node #62. Try simplifying control flow for better match */
            return phi_r3_5;
        case 4:
            fn_8001DA20(arg_sp10, (u32) &arg_sp50);
            if (fn_8006F1A8(&arg_sp50) == 0) {
                arg_sp50 = M2C_FIELD(arg1, f32 *, 0x80) - arg_sp50;
                temp_f2 = M2C_FIELD(arg1, f32 *, 0x84);
                arg_sp54 = temp_f2 - arg_sp54;
                temp_f1 = M2C_FIELD(arg1, f32 *, 0x88);
                arg_sp58 = temp_f1 - arg_sp58;
                __m2c_bw1 = (fn_8015ECE4(temp_f1, temp_f2, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */)));
                temp_f1_2 = (*( f32 *)(void *)&__m2c_bw1);
                if (temp_f1_2 < lbl_8038A6D8) {
                    __m2c_bw2 = (fn_8015ECE4(temp_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */)));
                    phi_f1 = -(*( f32 *)(void *)&__m2c_bw2);
                } else {
                    __m2c_bw3 = (fn_8015ECE4(temp_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */)));
                    phi_f1 = (*( f32 *)(void *)&__m2c_bw3);
                }
                if (phi_f1 > lbl_8038A774) {
                    temp_r3_4 = arg0 + temp_r30;
                    M2C_FIELD(temp_r3_4, f32 *, 0xDC) = (f32) (M2C_FIELD(temp_r3_4, f32 *, 0xDC) + lbl_80385B08);
                }
            }
            temp_r3 = arg0 + temp_r30;
            phi_r3_5 = (u32) temp_r3;
            if (M2C_FIELD(temp_r3, f32 *, 0xDC) > lbl_8038A720) {
                M2C_FIELD(temp_r31, u8 *, 0xE0) = 5U;
                return (u32) temp_r3;
            }
            /* Duplicate return node #62. Try simplifying control flow for better match */
            return phi_r3_5;
        case 5:
            fn_8001DA20(arg_sp10, (u32) &arg_sp2C);
            temp_r3_5 = fn_8006F1A8(&arg_sp2C);
            phi_r3 = (u32) temp_r3_5;
            if (temp_r3_5 != 0) {
                arg_sp2C = M2C_FIELD(arg1, f32 *, 0x80) - arg_sp2C;
                temp_f2_2 = M2C_FIELD(arg1, f32 *, 0x84);
                arg_sp30 = temp_f2_2 - arg_sp30;
                temp_f1_3 = M2C_FIELD(arg1, f32 *, 0x88);
                arg_sp34 = temp_f1_3 - arg_sp34;
                __m2c_bw4 = (fn_8015ECE4(temp_f1_3, temp_f2_2, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */)));
                temp_f1_4 = (*( f32 *)(void *)&__m2c_bw4);
                if (temp_f1_4 < lbl_8038A6D8) {
                    temp_ret = fn_8015ECE4(temp_f1_4, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */));
                    phi_f1_2 = -(*( f32 *)(void *)&(temp_ret));
                    phi_r3 = temp_ret;
                } else {
                    temp_ret_2 = fn_8015ECE4(temp_f1_4, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */));
                    phi_f1_2 = (*( f32 *)(void *)&(temp_ret_2));
                    phi_r3 = temp_ret_2;
                }
                M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
                if (phi_f1_2 == lbl_8038A774) {
                    phi_r0 = 1U;
                } else {
                    goto block_33;
                }
            } else {
block_33:
                phi_r0 = 0U;
            }
            if (phi_r0 != 0U) {
                M2C_FIELD(temp_r31, u8 *, 0xE0) = 3U;
                return phi_r3;
            }
            temp_r3_2 = arg0 + temp_r30;
            M2C_FIELD(temp_r3_2, f32 *, 0xD8) = (f32) -((lbl_8038A7B4 * lbl_80385B08) - M2C_FIELD(temp_r3_2, f32 *, 0xD8));
            M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
            phi_r3_5 = (u32) temp_r3_2;
            if (M2C_FIELD(temp_r3_2, f32 *, 0xD8) == lbl_8038A6D8) {
                M2C_FIELD(temp_r3_2, f32 *, 0xD8) = (f32) lbl_8038A6D8;
                phi_r0_2 = 6U;
                if ((s32) arg3 != 0) {
                    phi_r0_2 = 0U;
                }
                M2C_FIELD(temp_r31, u8 *, 0xE0) = phi_r0_2;
                return (u32) temp_r3_2;
            }
            /* Duplicate return node #62. Try simplifying control flow for better match */
            return phi_r3_5;
        case 6:
            fn_8001DA20(arg_sp10, (u32) &arg_sp20);
            temp_r3_6 = fn_8006F1A8(&arg_sp20);
            phi_r3_2 = (u32) temp_r3_6;
            if (temp_r3_6 != 0) {
                arg_sp20 = M2C_FIELD(arg1, f32 *, 0x80) - arg_sp20;
                temp_f2_3 = M2C_FIELD(arg1, f32 *, 0x84);
                arg_sp24 = temp_f2_3 - arg_sp24;
                temp_f1_5 = M2C_FIELD(arg1, f32 *, 0x88);
                arg_sp28 = temp_f1_5 - arg_sp28;
                __m2c_bw5 = (fn_8015ECE4(temp_f1_5, temp_f2_3, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */)));
                temp_f1_6 = (*( f32 *)(void *)&__m2c_bw5);
                if (temp_f1_6 < lbl_8038A6D8) {
                    temp_ret_3 = fn_8015ECE4(temp_f1_6, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */));
                    phi_f1_3 = -(*( f32 *)(void *)&(temp_ret_3));
                    phi_r3_2 = temp_ret_3;
                } else {
                    temp_ret_4 = fn_8015ECE4(temp_f1_6, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */));
                    phi_f1_3 = (*( f32 *)(void *)&(temp_ret_4));
                    phi_r3_2 = temp_ret_4;
                }
                M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
                if (phi_f1_3 == lbl_8038A774) {
                    phi_r0_3 = 1U;
                } else {
                    goto block_46;
                }
            } else {
block_46:
                phi_r0_3 = 0U;
            }
            if (phi_r0_3 != 0U) {
                M2C_FIELD(temp_r31, u8 *, 0xE0) = 2U;
                return phi_r3_2;
            }
            temp_r3_3 = arg0 + temp_r30;
            M2C_FIELD(temp_r3_3, f32 *, 0xD4) = (f32) -((lbl_8038A7B0 * lbl_80385B08) - M2C_FIELD(temp_r3_3, f32 *, 0xD4));
            M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
            phi_r3_5 = (u32) temp_r3_3;
            if (M2C_FIELD(temp_r3_3, f32 *, 0xD4) == lbl_8038A6D8) {
                M2C_FIELD(temp_r3_3, f32 *, 0xD4) = (f32) lbl_8038A6D8;
                M2C_FIELD(temp_r31, u8 *, 0xE0) = 7U;
                return (u32) temp_r3_3;
            }
            /* Duplicate return node #62. Try simplifying control flow for better match */
            return phi_r3_5;
        case 7:
            fn_8001DA20(arg_sp10, (u32) &arg_sp14);
            temp_r3_7 = fn_8006F1A8(&arg_sp14);
            phi_r3_3 = (u32) temp_r3_7;
            if (temp_r3_7 != 0) {
                arg_sp14 = M2C_FIELD(arg1, f32 *, 0x80) - arg_sp14;
                temp_f2_4 = M2C_FIELD(arg1, f32 *, 0x84);
                arg_sp18 = temp_f2_4 - arg_sp18;
                temp_f1_7 = M2C_FIELD(arg1, f32 *, 0x88);
                arg_sp1C = temp_f1_7 - arg_sp1C;
                __m2c_bw6 = (fn_8015ECE4(temp_f1_7, temp_f2_4, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */)));
                temp_f1_8 = (*( f32 *)(void *)&__m2c_bw6);
                if (temp_f1_8 < lbl_8038A6D8) {
                    temp_ret_5 = fn_8015ECE4(temp_f1_8, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */));
                    phi_f1_4 = -(*( f32 *)(void *)&(temp_ret_5));
                    phi_r3_3 = temp_ret_5;
                } else {
                    temp_ret_6 = fn_8015ECE4(temp_f1_8, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */));
                    phi_f1_4 = (*( f32 *)(void *)&(temp_ret_6));
                    phi_r3_3 = temp_ret_6;
                }
                M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
                if (phi_f1_4 == lbl_8038A774) {
                    phi_r0_4 = 1U;
                } else {
                    goto block_57;
                }
            } else {
block_57:
                phi_r0_4 = 0U;
            }
            if (phi_r0_4 != 0U) {
                M2C_FIELD(temp_r31, u8 *, 0xE0) = 1U;
                return phi_r3_3;
            }
            temp_r3_8 = arg0 + temp_r30;
            M2C_FIELD(temp_r3_8, f32 *, 0xD0) = (f32) -((lbl_8038A7B0 * lbl_80385B08) - M2C_FIELD(temp_r3_8, f32 *, 0xD0));
            M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
            phi_r3_5 = (u32) temp_r3_8;
            if (M2C_FIELD(temp_r3_8, f32 *, 0xD0) == lbl_8038A6D8) {
                M2C_FIELD(temp_r3_8, f32 *, 0xD0) = (f32) lbl_8038A6D8;
                M2C_FIELD(temp_r31, u8 *, 0xE0) = 0U;
            }
            /* Duplicate return node #62. Try simplifying control flow for better match */
            return phi_r3_5;
        }
    } else {
    case 0:
        fn_8001DA20(arg_sp10, (u32) &arg_sp38);
        temp_r3_9 = fn_8006F1A8(&arg_sp38);
        phi_r3_4 = (u32) temp_r3_9;
        phi_r3_5 = (u32) temp_r3_9;
        if (temp_r3_9 != 0) {
            arg_sp38 = M2C_FIELD(arg1, f32 *, 0x80) - arg_sp38;
            temp_f2_5 = M2C_FIELD(arg1, f32 *, 0x84);
            arg_sp3C = temp_f2_5 - arg_sp3C;
            temp_f1_9 = M2C_FIELD(arg1, f32 *, 0x88);
            arg_sp40 = temp_f1_9 - arg_sp40;
            __m2c_bw7 = (fn_8015ECE4(temp_f1_9, temp_f2_5, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */)));
            temp_f1_10 = (*( f32 *)(void *)&__m2c_bw7);
            if (temp_f1_10 < lbl_8038A6D8) {
                temp_ret_7 = fn_8015ECE4(temp_f1_10, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */));
                temp_r3_10 = temp_ret_7;
                phi_f1_5 = -(*( f32 *)(void *)&(temp_ret_7));
                phi_r3_4 = temp_r3_10;
                phi_r3_5 = temp_r3_10;
            } else {
                temp_ret_8 = fn_8015ECE4(temp_f1_10, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */));
                temp_r3_11 = temp_ret_8;
                phi_f1_5 = (*( f32 *)(void *)&(temp_ret_8));
                phi_r3_4 = temp_r3_11;
                phi_r3_5 = temp_r3_11;
            }
            M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
            if (phi_f1_5 == lbl_8038A774) {
                phi_r0_5 = 1U;
            } else {
                goto block_8;
            }
        } else {
block_8:
            phi_r0_5 = 0U;
        }
        if (phi_r0_5 != 0U) {
            phi_r0_6 = 1U;
            if ((s32) arg3 != 0) {
                phi_r0_6 = 3U;
            }
            M2C_FIELD(temp_r31, u8 *, 0xE0) = phi_r0_6;
            return phi_r3_4;
        }
        return phi_r3_5;
    }
}