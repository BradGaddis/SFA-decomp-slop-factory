#include "types.h"


#undef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((u8 *)(void *)(expr) + (offset)))
extern "C" M2C_UNK fn_8001DA20(M2C_UNK, M2C_UNK);
extern "C" M2C_UNK fn_8006F1A8(void *);
extern "C" M2C_UNK fn_8015ECE4(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);

__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
extern "C" u32 lbl_80385AE8;
extern "C" f32 lbl_80385B08;
extern "C" const f32 lbl_8038A6D8;
extern "C" const f32 lbl_8038A720;
extern "C" f32 lbl_8038A740;
extern "C" f32 lbl_8038A758;
extern "C" const f32 lbl_8038A774;
extern "C" const f32 lbl_8038A7A8;
extern "C" const f32 lbl_8038A7AC;
extern "C" const f32 lbl_8038A7B0;
extern "C" f32 lbl_8038A7B4;

extern "C" void fn_8011FBC8(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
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
    f32 var_f1;
    f32 var_f1_2;
    f32 var_f1_3;
    f32 var_f1_4;
    f32 var_f1_5;
    s32 temp_r30;
    u32 var_r0;
    u32 var_r0_3;
    u32 var_r0_5;
    u32 var_r0_6;
    u8 temp_r0;
    u8 var_r0_2;
    u8 var_r0_4;
    u8 *temp_r31;
    u8 *temp_r3;
    u8 *temp_r3_2;
    u8 *temp_r3_3;
    u8 *temp_r3_4;

    f32 __m2c_bw1;
    f32 __m2c_bw2;
    f32 __m2c_bw3;
    f32 __m2c_bw4;
    f32 __m2c_bw5;
    f32 __m2c_bw6;
    f32 __m2c_bw7;
    f32 __m2c_bw8;
    f32 __m2c_bw9;
    f32 __m2c_bw10;
    f32 __m2c_bw11;
    f32 __m2c_bw12;
    f32 __m2c_bw13;
    f32 __m2c_bw14;
    f32 __m2c_bw15;
    temp_r30 = arg2 * 0x14;
    temp_r31 = (unsigned char *) (arg0 + temp_r30);
    temp_r0 = M2C_FIELD(temp_r31, u8 *, 0xE0);
    arg_sp10 = lbl_80385AE8 % M2C_FIELD(&lbl_802A2B60, u8 *, 0x153);
    switch ((s8) temp_r0) {
    default:
        fn_8001DA20(arg_sp10, (u32) &arg_sp38);
        if (fn_8006F1A8(&arg_sp38) != 0) {
            arg_sp38 = M2C_FIELD(arg1, f32 *, 0x80) - arg_sp38;
            temp_f2 = M2C_FIELD(arg1, f32 *, 0x84);
            arg_sp3C = temp_f2 - arg_sp3C;
            temp_f1 = M2C_FIELD(arg1, f32 *, 0x88);
            arg_sp40 = temp_f1 - arg_sp40;
            __m2c_bw1 = (fn_8015ECE4(temp_f1, temp_f2, ((s32)0), ((s32)0)));
            temp_f1_2 = (*( f32 *)(void *)&__m2c_bw1);
            if (temp_f1_2 < lbl_8038A6D8) {
                __m2c_bw2 = (fn_8015ECE4(temp_f1_2, ((s32)0), ((s32)0), ((s32)0)));
                var_f1 = -(*( f32 *)(void *)&__m2c_bw2);
            } else {
                __m2c_bw3 = (fn_8015ECE4(temp_f1_2, ((s32)0), ((s32)0), ((s32)0)));
                var_f1 = (*( f32 *)(void *)&__m2c_bw3);
            }
            ((s32)0);
            if (var_f1 == lbl_8038A774) {
                var_r0 = 1U;
            } else {
                goto block_8;
            }
        } else {
block_8:
            var_r0 = 0U;
        }
        if (var_r0 != 0U) {
            var_r0_2 = 1;
            if ((s32) arg3 != 0) {
                var_r0_2 = 3;
            }
            M2C_FIELD(temp_r31, u8 *, 0xE0) = var_r0_2;
            return;
        }
        return;
    case 1:
        M2C_FIELD(temp_r31, f32 *, 0xD0) = (f32) ((lbl_8038A758 * lbl_80385B08) + M2C_FIELD(temp_r31, f32 *, 0xD0));
        ((s32)0);
        if (M2C_FIELD(temp_r31, f32 *, 0xD0) == lbl_8038A7A8) {
            M2C_FIELD(temp_r31, f32 *, 0xD0) = (f32) lbl_8038A7A8;
            M2C_FIELD(temp_r31, u8 *, 0xE0) = 2U;
            return;
        }
        break;
    case 2:
        M2C_FIELD(temp_r31, f32 *, 0xD4) = (f32) ((lbl_8038A758 * lbl_80385B08) + M2C_FIELD(temp_r31, f32 *, 0xD4));
        ((s32)0);
        if (M2C_FIELD(temp_r31, f32 *, 0xD4) == lbl_8038A7AC) {
            M2C_FIELD(temp_r31, f32 *, 0xD4) = (f32) lbl_8038A7AC;
            M2C_FIELD(temp_r31, u8 *, 0xE0) = 3U;
            return;
        }
        break;
    case 3:
        M2C_FIELD(temp_r31, f32 *, 0xD8) = (f32) ((lbl_8038A7B0 * lbl_80385B08) + M2C_FIELD(temp_r31, f32 *, 0xD8));
        ((s32)0);
        if (M2C_FIELD(temp_r31, f32 *, 0xD8) == lbl_8038A740) {
            M2C_FIELD(temp_r31, f32 *, 0xD8) = (f32) lbl_8038A740;
            M2C_FIELD(temp_r31, u8 *, 0xE0) = 4U;
            M2C_FIELD(temp_r31, f32 *, 0xDC) = (f32) lbl_8038A6D8;
            return;
        }
        break;
    case 4:
        fn_8001DA20(arg_sp10, (u32) &arg_sp50);
        if (fn_8006F1A8(&arg_sp50) == 0) {
            arg_sp50 = M2C_FIELD(arg1, f32 *, 0x80) - arg_sp50;
            temp_f2_2 = M2C_FIELD(arg1, f32 *, 0x84);
            arg_sp54 = temp_f2_2 - arg_sp54;
            temp_f1_3 = M2C_FIELD(arg1, f32 *, 0x88);
            arg_sp58 = temp_f1_3 - arg_sp58;
            __m2c_bw4 = (fn_8015ECE4(temp_f1_3, temp_f2_2, ((s32)0), ((s32)0)));
            temp_f1_4 = (*( f32 *)(void *)&__m2c_bw4);
            if (temp_f1_4 < lbl_8038A6D8) {
                __m2c_bw5 = (fn_8015ECE4(temp_f1_4, ((s32)0), ((s32)0), ((s32)0)));
                var_f1_2 = -(*( f32 *)(void *)&__m2c_bw5);
            } else {
                __m2c_bw6 = (fn_8015ECE4(temp_f1_4, ((s32)0), ((s32)0), ((s32)0)));
                var_f1_2 = (*( f32 *)(void *)&__m2c_bw6);
            }
            if (lbl_8038A774 < var_f1_2) {
                temp_r3 = (unsigned char *) (arg0 + temp_r30);
                M2C_FIELD(temp_r3, f32 *, 0xDC) = (f32) (M2C_FIELD(temp_r3, f32 *, 0xDC) + lbl_80385B08);
            }
        }
        if (M2C_FIELD((temp_r30 + arg0), f32 *, 0xDC) > lbl_8038A720) {
            M2C_FIELD(temp_r31, u8 *, 0xE0) = 5U;
            return;
        }
        break;
    case 5:
        fn_8001DA20(arg_sp10, (u32) &arg_sp2C);
        if (fn_8006F1A8(&arg_sp2C) != 0) {
            arg_sp2C = M2C_FIELD(arg1, f32 *, 0x80) - arg_sp2C;
            temp_f2_3 = M2C_FIELD(arg1, f32 *, 0x84);
            arg_sp30 = temp_f2_3 - arg_sp30;
            temp_f1_5 = M2C_FIELD(arg1, f32 *, 0x88);
            arg_sp34 = temp_f1_5 - arg_sp34;
            __m2c_bw7 = (fn_8015ECE4(temp_f1_5, temp_f2_3, ((s32)0), ((s32)0)));
            temp_f1_6 = (*( f32 *)(void *)&__m2c_bw7);
            if (temp_f1_6 < lbl_8038A6D8) {
                __m2c_bw8 = (fn_8015ECE4(temp_f1_6, ((s32)0), ((s32)0), ((s32)0)));
                var_f1_3 = -(*( f32 *)(void *)&__m2c_bw8);
            } else {
                __m2c_bw9 = (fn_8015ECE4(temp_f1_6, ((s32)0), ((s32)0), ((s32)0)));
                var_f1_3 = (*( f32 *)(void *)&__m2c_bw9);
            }
            ((s32)0);
            if (var_f1_3 == lbl_8038A774) {
                var_r0_3 = 1U;
            } else {
                goto block_33;
            }
        } else {
block_33:
            var_r0_3 = 0U;
        }
        if (var_r0_3 != 0U) {
            M2C_FIELD(temp_r31, u8 *, 0xE0) = 3U;
            return;
        }
        temp_r3_2 = (unsigned char *) (arg0 + temp_r30);
        M2C_FIELD(temp_r3_2, f32 *, 0xD8) = (f32) -((lbl_8038A7B4 * lbl_80385B08) - M2C_FIELD(temp_r3_2, f32 *, 0xD8));
        ((s32)0);
        if (M2C_FIELD(temp_r3_2, f32 *, 0xD8) == lbl_8038A6D8) {
            M2C_FIELD(temp_r3_2, f32 *, 0xD8) = (f32) lbl_8038A6D8;
            var_r0_4 = 6;
            if ((s32) arg3 != 0) {
                var_r0_4 = 0;
            }
            M2C_FIELD(temp_r31, u8 *, 0xE0) = var_r0_4;
            return;
        }
        break;
    case 6:
        fn_8001DA20(arg_sp10, (u32) &arg_sp20);
        if (fn_8006F1A8(&arg_sp20) != 0) {
            arg_sp20 = M2C_FIELD(arg1, f32 *, 0x80) - arg_sp20;
            temp_f2_4 = M2C_FIELD(arg1, f32 *, 0x84);
            arg_sp24 = temp_f2_4 - arg_sp24;
            temp_f1_7 = M2C_FIELD(arg1, f32 *, 0x88);
            arg_sp28 = temp_f1_7 - arg_sp28;
            __m2c_bw10 = (fn_8015ECE4(temp_f1_7, temp_f2_4, ((s32)0), ((s32)0)));
            temp_f1_8 = (*( f32 *)(void *)&__m2c_bw10);
            if (temp_f1_8 < lbl_8038A6D8) {
                __m2c_bw11 = (fn_8015ECE4(temp_f1_8, ((s32)0), ((s32)0), ((s32)0)));
                var_f1_4 = -(*( f32 *)(void *)&__m2c_bw11);
            } else {
                __m2c_bw12 = (fn_8015ECE4(temp_f1_8, ((s32)0), ((s32)0), ((s32)0)));
                var_f1_4 = (*( f32 *)(void *)&__m2c_bw12);
            }
            ((s32)0);
            if (var_f1_4 == lbl_8038A774) {
                var_r0_5 = 1U;
            } else {
                goto block_46;
            }
        } else {
block_46:
            var_r0_5 = 0U;
        }
        if (var_r0_5 != 0U) {
            M2C_FIELD(temp_r31, u8 *, 0xE0) = 2U;
            return;
        }
        temp_r3_3 = (unsigned char *) (arg0 + temp_r30);
        M2C_FIELD(temp_r3_3, f32 *, 0xD4) = (f32) -((lbl_8038A7B0 * lbl_80385B08) - M2C_FIELD(temp_r3_3, f32 *, 0xD4));
        ((s32)0);
        if (M2C_FIELD(temp_r3_3, f32 *, 0xD4) == lbl_8038A6D8) {
            M2C_FIELD(temp_r3_3, f32 *, 0xD4) = (f32) lbl_8038A6D8;
            M2C_FIELD(temp_r31, u8 *, 0xE0) = 7U;
            return;
        }
        break;
    case 7:
        fn_8001DA20(arg_sp10, (u32) &arg_sp14);
        if (fn_8006F1A8(&arg_sp14) != 0) {
            arg_sp14 = M2C_FIELD(arg1, f32 *, 0x80) - arg_sp14;
            temp_f2_5 = M2C_FIELD(arg1, f32 *, 0x84);
            arg_sp18 = temp_f2_5 - arg_sp18;
            temp_f1_9 = M2C_FIELD(arg1, f32 *, 0x88);
            arg_sp1C = temp_f1_9 - arg_sp1C;
            __m2c_bw13 = (fn_8015ECE4(temp_f1_9, temp_f2_5, ((s32)0), ((s32)0)));
            temp_f1_10 = (*( f32 *)(void *)&__m2c_bw13);
            if (temp_f1_10 < lbl_8038A6D8) {
                __m2c_bw14 = (fn_8015ECE4(temp_f1_10, ((s32)0), ((s32)0), ((s32)0)));
                var_f1_5 = -(*( f32 *)(void *)&__m2c_bw14);
            } else {
                __m2c_bw15 = (fn_8015ECE4(temp_f1_10, ((s32)0), ((s32)0), ((s32)0)));
                var_f1_5 = (*( f32 *)(void *)&__m2c_bw15);
            }
            ((s32)0);
            if (var_f1_5 == lbl_8038A774) {
                var_r0_6 = 1U;
            } else {
                goto block_57;
            }
        } else {
block_57:
            var_r0_6 = 0U;
        }
        if (var_r0_6 != 0U) {
            M2C_FIELD(temp_r31, u8 *, 0xE0) = 1U;
            return;
        }
        temp_r3_4 = (unsigned char *) (arg0 + temp_r30);
        M2C_FIELD(temp_r3_4, f32 *, 0xD0) = (f32) -((lbl_8038A7B0 * lbl_80385B08) - M2C_FIELD(temp_r3_4, f32 *, 0xD0));
        ((s32)0);
        if (M2C_FIELD(temp_r3_4, f32 *, 0xD0) == lbl_8038A6D8) {
            M2C_FIELD(temp_r3_4, f32 *, 0xD0) = (f32) lbl_8038A6D8;
            M2C_FIELD(temp_r31, u8 *, 0xE0) = 0U;
        }
        break;
    }
}
