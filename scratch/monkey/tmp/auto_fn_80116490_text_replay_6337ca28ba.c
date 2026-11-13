#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80215B00;
__declspec(section ".data") extern M2C_UNK lbl_8029A8B0;
__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
__declspec(section ".data") extern M2C_UNK lbl_802A3050;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
__declspec(section ".data") extern M2C_UNK lbl_802DD390;
extern f32 lbl_80385B00;
extern f32 lbl_80385B08;
extern const f32 lbl_8038A5D4;
extern const f32 lbl_8038A5D8;
extern const f64 lbl_8038A5E0;
extern const f32 lbl_8038A5E8;
extern const f32 lbl_8038A5EC;
extern const f32 lbl_8038A5F0;
extern const f32 lbl_8038A5F4;
extern const f32 lbl_8038A5F8;
extern const f32 lbl_8038A5FC;
extern f32 lbl_8038A600;
extern f32 lbl_8038A604;
extern f32 lbl_8038A608;
extern const f32 lbl_8038A60C;
extern const f32 lbl_8038A614;

void fn_80116490(u32 arg0) {
    u8 sp_frame[336] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(s16 *)(sp_frame - 0x10))
#define arg_sp14 (*(u16 *)(sp_frame - 0xC))
#define arg_sp18 (*(M2C_UNK *)(sp_frame - 0x8))
#define arg_sp20 (*(s16 *)(sp_frame + 0x0))
#define arg_sp24 (*(u16 *)(sp_frame + 0x4))
#define arg_sp28 (*(f32 *)(sp_frame + 0x8))
#define arg_sp2C (*(f32 *)(sp_frame + 0xC))
#define arg_sp30 (*(f32 *)(sp_frame + 0x10))
#define arg_sp34 (*(f32 *)(sp_frame + 0x14))
#define arg_sp38 (*(f32 *)(sp_frame + 0x18))
#define arg_sp3C (*(f32 *)(sp_frame + 0x1C))
#define arg_sp40 (*(f32 *)(sp_frame + 0x20))
#define arg_sp44 (*(f32 *)(sp_frame + 0x24))
#define arg_sp48 (*(f32 *)(sp_frame + 0x28))
#define arg_sp4C (*(f32 *)(sp_frame + 0x2C))
#define arg_sp50 (*(f32 *)(sp_frame + 0x30))
#define arg_sp54 (*(f32 *)(sp_frame + 0x34))
#define arg_sp60 (*(f32 *)(sp_frame + 0x40))
#define arg_sp64 (*(f32 *)(sp_frame + 0x44))
#define arg_sp68 (*(f32 *)(sp_frame + 0x48))
#define arg_sp70 (*(M2C_UNK *)(sp_frame + 0x50))
#define arg_sp94 (*(M2C_UNK *)(sp_frame + 0x74))
#define arg_sp98 (*(s16 *)(sp_frame + 0x78))
#define arg_spC8 (*(M2C_UNK *)(sp_frame + 0xA8))
#define arg_spEC (*(u32 *)(sp_frame + 0xCC))
#define arg_spF0 (*(f32 *)(sp_frame + 0xD0))
#define arg_spF4 (*(f32 *)(sp_frame + 0xD4))
#define arg_spF8 (*(f32 *)(sp_frame + 0xD8))
#define arg_spFC (*(f32 *)(sp_frame + 0xDC))
#define arg_sp10C (*(u8 *)(sp_frame + 0xEC))
#define arg_sp110 (*(s32 *)(sp_frame + 0xF0))
#define arg_sp114 (*(u16 *)(sp_frame + 0xF4))
#define arg_sp118 (*(s16 *)(sp_frame + 0xF8))
#define arg_sp11C (*(s16 *)(sp_frame + 0xFC))
#define arg_sp120 (*(f32 *)(sp_frame + 0x100))
#define arg_sp124 (*(f32 *)(sp_frame + 0x104))
#define arg_sp128 (*(f32 *)(sp_frame + 0x108))
#define arg_sp12C (*(f32 *)(sp_frame + 0x10C))
#define arg_sp130 (*(f32 *)(sp_frame + 0x110))
#define arg_sp134 (*(f32 *)(sp_frame + 0x114))
#define arg_sp144 (*(f32 *)(sp_frame + 0x124))
#define arg_sp148 (*(u32 *)(sp_frame + 0x128))
#define arg_sp14C (*(u32 *)(sp_frame + 0x12C))
#define arg_sp150 (*(f32 *)(sp_frame + 0x130))
#define arg_sp154 (*(f32 *)(sp_frame + 0x134))
#define arg_sp158 (*(f32 *)(sp_frame + 0x138))
#define arg_sp15C (*(f32 *)(sp_frame + 0x13C))
#define arg_sp160 (*(f32 *)(sp_frame + 0x140))
#define arg_sp164 (*(f32 *)(sp_frame + 0x144))
#define arg_sp168 (*(f32 *)(sp_frame + 0x148))
#define arg_sp16C (*(u8 *)(sp_frame + 0x14C))

    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f1_5;
    f32 temp_f1_6;
    f32 temp_f1_7;
    f32 temp_f1_8;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f2_4;
    f32 temp_f2_5;
    f32 temp_f31;
    f32 temp_f31_2;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f3_3;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f5;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r3_2;
    s32 temp_r3_4;
    s8 temp_r30;
    u32 *temp_r4;
    u32 *temp_r4_2;
    u32 *temp_r5;
    u8 temp_r3;
    u8 temp_r7;
    u8 *temp_r3_3;
    u8 *temp_r3_5;
    u8 *temp_ret;
    u8 phi_r29;
    u32 *phi_r4;
    f32 phi_f5;
    u32 phi_r0;
    u32 *phi_r4_2;
    u32 *phi_r5;
    u32 phi_r0_2;
    f32 phi_f31;
    u32 phi_r0_3;

    temp_r3 = M2C_FIELD(arg0, u8 *, 0xF4);
    f32 __m2c_bw1;
    __typeof__(fn_80076554(0U, temp_f1_3, temp_f2)) __m2c_bw2;
    f32 __m2c_bw3;
    f32 __m2c_bw4;
    __typeof__(fn_8015ECE4(temp_f1_4, temp_f2_2, temp_f3, temp_f4)) __m2c_bw5;
    __typeof__(fn_80063274(arg0 + 0x1B0, (u32) &arg_sp34, arg0 + 0x130, arg0, 0x10U, lbl_8038A5E8, phi_f31)) __m2c_bw6;
    f32 __m2c_bw7;
    if (temp_r3 & 0x40) {
        if (temp_r3 & 0x20) {
            if ((s16) M2C_FIELD(arg0, s16 *, 0xDE) <= 0) {
                phi_r29 = M2C_FIELD(arg0, u8 *, 0xF5);
            } else {
                phi_r29 = M2C_FIELD(arg0, u8 *, 0x12C);
            }
            temp_r30 = (s8) M2C_FIELD(arg0, u8 *, 0x12D);
            fn_8009145C(0x82U, arg0 + 0x80, 0U, 0U, M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), lbl_8038A5D4, lbl_8038A5D8);
            fn_800CDEF4(0U, (u32) temp_r30, 0U, arg0 + 0x80, 0U, 1U, lbl_8038A5D4, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
            arg_sp114 = (s16) temp_r30;
            arg_spEC = arg0;
            arg_sp110 = 0xF70;
            arg_sp10C = 1;
            arg_sp114 = phi_r29;
            arg_spF0 = M2C_FIELD(arg0, f32 *, 0x80);
            arg_spF4 = M2C_FIELD(arg0, f32 *, 0x84);
            temp_f1 = M2C_FIELD(arg0, f32 *, 0x88);
            arg_spF8 = temp_f1;
            arg_spFC = (f32) M2C_FIELD(((u8 *)&lbl_802A3050 + ((u16) temp_r30 * 0x28)), s16 *, 6);
            if (fn_80025264((u32) &arg_spEC, temp_f1) == 0) {
                arg_sp118 = -1;
                arg_sp148 = 0U;
                fn_80065284((u32) &arg_spF0, (u32) &arg_sp118, arg0, 0x1FFU, arg_spFC);
                if (arg_sp148 != 0U) {
                    arg_sp14C = arg_sp148;
                    arg_sp154 = arg_sp12C;
                    arg_sp158 = arg_sp130;
                    arg_sp15C = arg_sp134;
                    arg_sp160 = arg_sp120;
                    arg_sp164 = arg_sp124;
                    arg_sp168 = arg_sp128;
                    arg_sp150 = arg_sp144;
                    arg_sp16C = (s8) arg_sp11C;
                    fn_80025960((s32) &arg_spEC, (s32) &arg_sp14C);
                }
            }
            M2C_FIELD(arg0, f32 *, 0xF0) = (f32) lbl_8038A5D8;
            M2C_FIELD(arg0, u8 *, 0xF4) = (u8) (M2C_FIELD(arg0, u8 *, 0xF4) & 0xFFFFFFCF);
            temp_r3_2 = M2C_FIELD(arg0, s32 *, 0x104);
            if (temp_r3_2 >= 0) {
                fn_80091020((u32) temp_r3_2, lbl_8038A5D8);
                M2C_FIELD(arg0, s32 *, 0x104) = -1;
            }
            goto block_85;
        }
        M2C_FIELD(arg0, f32 *, 0xF0) = (f32) (M2C_FIELD(arg0, f32 *, 0xF0) + lbl_80385B08);
        if (M2C_FIELD(arg0, f32 *, 0xF0) > lbl_8038A5E8) {
            fn_8003CFD0((u32) &lbl_802B2900, arg0);
            return;
        }
        goto block_85;
    }
    arg_sp60 = lbl_8038A5EC * M2C_FIELD(arg0, f32 *, 0x120);
    arg_sp64 = lbl_8038A5EC * M2C_FIELD(arg0, f32 *, 0x124);
    arg_sp68 = lbl_8038A5EC * M2C_FIELD(arg0, f32 *, 0x128);
    fn_80123F20(arg0 + 0x90, (s32) &arg_sp60);
    if (!(M2C_FIELD(arg0, u8 *, 0xF4) & 1)) {
        temp_r4 = M2C_FIELD(arg0, u32 **, 0x108);
        phi_r4 = temp_r4;
        if ((temp_r4 != NULL) && ((u32) *temp_r4 == (u32) M2C_FIELD(arg0, u32 *, 0x10C))) {

        } else {
            phi_r4 = NULL;
        }
        if ((phi_r4 != NULL) && (M2C_ERROR(/* unknown instruction: cror eq, lt, eq */), ((M2C_FIELD(arg0, f32 *, 0x100) == lbl_8038A5D8) == 0))) {
            temp_r7 = M2C_FIELD(arg0, u8 *, 0x12C);
            if ((s8) temp_r7 > 4) {
                phi_r0 = 0U;
            } else {
                temp_r3_3 = (u8 *)&lbl_8029A8B0 + ((s8) temp_r7 * 0x98);
                if (M2C_FIELD(temp_r3_3, s32 *, 0x10) & 0x100) {
                    phi_r0 = 1U;
                } else {
                    temp_f5 = (f32) M2C_FIELD(temp_r3_3, s16 *, 0x5C) * lbl_8038A5F0;
                    phi_f5 = temp_f5;
                    if ((u8) M2C_FIELD(((u8 *)&lbl_802A2B60 + ((s8) temp_r7 * 7)), u8 *, 0x122) != 0) {
                        phi_f5 = temp_f5 * lbl_8038A5EC;
                    }
                    M2C_FIELD(arg0, void **, 0x94) = (void *) (M2C_FIELD(arg0, void **, 0x94) - (s32) (lbl_8038A5F4 * ((lbl_8038A5F8 * ((f32) M2C_FIELD(temp_r3_3, s16 *, 0x5A) * lbl_8038A5F0) * lbl_80385B00) / lbl_8038A5FC)));
                    temp_r3_4 = (s32) (lbl_8038A5F4 * ((lbl_8038A5F8 * phi_f5 * lbl_80385B00) / lbl_8038A5FC));
                    if ((temp_r3_4 > 0) && ((s8) M2C_FIELD(arg0, u8 *, 0x1BD) == 0)) {
                        temp_r0 = M2C_FIELD(arg0, s32 *, 0x90);
                        if (temp_r0 > -0x3800) {
                            M2C_FIELD(arg0, s32 *, 0x90) = (s32) (temp_r0 - temp_r3_4);
                        }
                    } else if (temp_r3_4 < 0) {
                        temp_r0_2 = M2C_FIELD(arg0, s32 *, 0x90);
                        if (temp_r0_2 < 0x3800) {
                            M2C_FIELD(arg0, s32 *, 0x90) = (s32) (temp_r0_2 - temp_r3_4);
                        }
                    }
                    arg_sp10 = (s16) M2C_FIELD(arg0, s32 *, 0x90);
                    arg_sp10 = (s16) M2C_FIELD(arg0, void **, 0x94);
                    arg_sp14 = (s16) M2C_FIELD(arg0, s32 *, 0x98);
                    fn_8001295C((s32) &arg_sp70, (s32) &arg_sp10, 0);
                    arg_sp28 = M2C_FIELD(&lbl_80215B00, f32 *, 0);
                    arg_sp2C = M2C_FIELD(&lbl_80215B00, f32 *, 4);
                    arg_sp30 = M2C_FIELD(&lbl_80215B00, f32 *, 8);
                    fn_800131C4(&arg_sp28, &arg_sp28, &arg_sp70);
                    M2C_FIELD(arg0, f32 *, 0x120) = arg_sp28;
                    M2C_FIELD(arg0, f32 *, 0x124) = arg_sp2C;
                    M2C_FIELD(arg0, f32 *, 0x128) = arg_sp30;
                    phi_r0 = 0U;
                }
            }
            if (phi_r0 != 0U) {
                goto block_34;
            }
            temp_r4_2 = M2C_FIELD(arg0, u32 **, 0x108);
            phi_r4_2 = temp_r4_2;
            if ((temp_r4_2 != NULL) && ((u32) *temp_r4_2 == (u32) M2C_FIELD(arg0, u32 *, 0x10C))) {

            } else {
                phi_r4_2 = NULL;
            }
            temp_r5 = M2C_FIELD(phi_r4_2, u32 **, 0x38C);
            phi_r5 = temp_r5;
            if ((temp_r5 != NULL) && ((u32) *temp_r5 == (u32) M2C_FIELD(phi_r4_2, u32 *, 0x390))) {

            } else {
                phi_r5 = NULL;
            }
            if ((phi_r5 == NULL) || ((s16) M2C_FIELD(((u8 *)&lbl_802A2B60 + ((s8) M2C_FIELD(arg0, u8 *, 0x12C) * 0x48)), s16 *, 0x18) == 0)) {
                M2C_FIELD(arg0, u8 *, 0xF4) = (u8) (M2C_FIELD(arg0, u8 *, 0xF4) | 1);
                M2C_FIELD(arg0, f32 *, 0xF0) = (f32) lbl_8038A600;
            } else {
                temp_ret = fn_8005751C();
                temp_r3_5 = temp_ret;
                __m2c_bw1 = (fn_8015ECE4((*( f32 *)(void *)&(temp_ret)), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */)));
                temp_f1_2 = (*( f32 *)(void *)&__m2c_bw1);
                if ((temp_f1_2 > M2C_FIELD(temp_r3_5, f32 *, 8)) || (fn_8006F280(arg0 + 0x80, 0U, temp_f1_2, M2C_ERROR(/* Read from unset register $f2 */)) < 0)) {
                    phi_r0_2 = 0U;
                } else if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13E) == 4) {
                    temp_f1_3 = M2C_FIELD(arg0, f32 *, 0x80);
                    temp_f2 = M2C_FIELD(arg0, f32 *, 0x88);
                    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
                    if (lbl_8038A604 == ((temp_f1_3 * temp_f1_3) + (temp_f2 * temp_f2))) {
                        phi_r0_2 = 1U;
                    } else if (M2C_FIELD(arg0, f32 *, 0x84) < M2C_FIELD(temp_r3_5, f32 *, 0x10)) {
                        phi_r0_2 = 0U;
                    __m2c_bw2 = (fn_80076554(0U, temp_f1_3, temp_f2));
                    } else if (M2C_FIELD(arg0, f32 *, 0x84) < (*( f32 *)(void *)&__m2c_bw2)) {
                        phi_r0_2 = 0U;
                    } else {
                        goto block_63;
                    }
                } else if ((u8) M2C_FIELD(&lbl_802A2B60, u8 *, 0x13E) == 0xA) {
                    __m2c_bw3 = (fn_80076554(0U, M2C_FIELD(arg0, f32 *, 0x80), M2C_FIELD(arg0, f32 *, 0x88)));
                    if ((M2C_FIELD(arg0, f32 *, 0x84) < M2C_FIELD(temp_r3_5, f32 *, 0x18)) || (M2C_FIELD(arg0, f32 *, 0x84) < (*( f32 *)(void *)&__m2c_bw3))) {
                        phi_r0_2 = 0U;
                    } else {
                        goto block_63;
                    }
                __m2c_bw4 = (fn_80076554(0U, M2C_FIELD(arg0, f32 *, 0x80), M2C_FIELD(arg0, f32 *, 0x88)));
                } else if ((M2C_FIELD(arg0, f32 *, 0x84) < M2C_FIELD(temp_r3_5, f32 *, 0x10)) || (M2C_FIELD(arg0, f32 *, 0x84) < (*( f32 *)(void *)&__m2c_bw4))) {
                    phi_r0_2 = 0U;
                } else {
block_63:
                    phi_r0_2 = 1U;
                }
                if (phi_r0_2 == 0U) {
                    M2C_FIELD(arg0, u8 *, 0xF4) = (u8) (M2C_FIELD(arg0, u8 *, 0xF4) | 1);
                    M2C_FIELD(arg0, f32 *, 0xF0) = (f32) lbl_8038A5D8;
                    fn_80043144((s32) (s8) M2C_FIELD(arg0, u8 *, 0x12C), (void *) arg0);
                }
            }
        } else {
block_34:
            M2C_FIELD(arg0, u8 *, 0xF4) = (u8) (M2C_FIELD(arg0, u8 *, 0xF4) | 0x60);
        }
        M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
        if (M2C_FIELD(arg0, f32 *, 0x84) == M2C_FIELD(fn_8005751C(), f32 *, 0xC)) {
            M2C_FIELD(arg0, s32 *, 0x90) = (s32) -((lbl_8038A5F4 * lbl_80385B08) - (f32) M2C_FIELD(arg0, s32 *, 0x90));
            if ((s32) M2C_FIELD(arg0, s32 *, 0x90) > 0) {
                M2C_FIELD(arg0, u8 *, 0x1BD) = 1U;
            } else {
                M2C_FIELD(arg0, u8 *, 0x1BD) = 0U;
            }
            if ((s32) M2C_FIELD(arg0, s32 *, 0x90) < -0x3800) {
                M2C_FIELD(arg0, s32 *, 0x90) = -0x3800;
            }
        }
        arg_sp20 = (s16) M2C_FIELD(arg0, s32 *, 0x90);
        arg_sp20 = (s16) M2C_FIELD(arg0, void **, 0x94);
        arg_sp24 = (s16) M2C_FIELD(arg0, s32 *, 0x98);
        fn_8001295C((s32) &arg_spC8, (s32) &arg_sp20, 0);
        arg_sp4C = M2C_FIELD(&lbl_80215B00, f32 *, 0);
        arg_sp50 = M2C_FIELD(&lbl_80215B00, f32 *, 4);
        arg_sp54 = M2C_FIELD(&lbl_80215B00, f32 *, 8);
        fn_800131C4(&arg_sp4C, &arg_sp4C, &arg_spC8);
        M2C_FIELD(arg0, f32 *, 0x120) = arg_sp4C;
        M2C_FIELD(arg0, f32 *, 0x124) = arg_sp50;
        M2C_FIELD(arg0, f32 *, 0x128) = arg_sp54;
        arg_sp60 = lbl_8038A5EC * M2C_FIELD(arg0, f32 *, 0x120);
        arg_sp64 = lbl_8038A5EC * M2C_FIELD(arg0, f32 *, 0x124);
        arg_sp68 = lbl_8038A5EC * M2C_FIELD(arg0, f32 *, 0x128);
        fn_80123F20(arg0 + 0x90, (s32) &arg_sp60);
    }
    temp_f4 = M2C_FIELD(arg0, f32 *, 0x110) * lbl_80385B08;
    temp_f3 = M2C_FIELD(arg0, f32 *, 0x124) * temp_f4;
    temp_f2_2 = M2C_FIELD(arg0, f32 *, 0x128) * temp_f4;
    M2C_FIELD(arg0, f32 *, 0x80) = (f32) (M2C_FIELD(arg0, f32 *, 0x80) + (M2C_FIELD(arg0, f32 *, 0x120) * temp_f4));
    M2C_FIELD(arg0, f32 *, 0x84) = (f32) (M2C_FIELD(arg0, f32 *, 0x84) + temp_f3);
    M2C_FIELD(arg0, f32 *, 0x88) = (f32) (M2C_FIELD(arg0, f32 *, 0x88) + temp_f2_2);
    if (M2C_FIELD(arg0, u8 *, 0x1BC) & 1) {
        arg_sp34 = M2C_FIELD(arg0, f32 *, 0x80) - M2C_FIELD(arg0, f32 *, 0x1B0);
        arg_sp38 = M2C_FIELD(arg0, f32 *, 0x84) - M2C_FIELD(arg0, f32 *, 0x1B4);
        temp_f1_4 = M2C_FIELD(arg0, f32 *, 0x88);
        arg_sp3C = temp_f1_4 - M2C_FIELD(arg0, f32 *, 0x1B8);
        __m2c_bw5 = (fn_8015ECE4(temp_f1_4, temp_f2_2, temp_f3, temp_f4));
        temp_f31 = (*( f32 *)(void *)&__m2c_bw5);
        fn_8015E904(&arg_sp34, &arg_sp34);
        phi_f31 = temp_f31;
        if (temp_f31 < lbl_8038A608) {
            phi_f31 = lbl_8038A608;
        }
        __m2c_bw6 = (fn_80063274(arg0 + 0x1B0, (u32) &arg_sp34, arg0 + 0x130, arg0, 0x10U, lbl_8038A5E8, phi_f31));
        temp_f1_5 = (*( f32 *)(void *)&__m2c_bw6);
        if (temp_f1_5 > lbl_8038A5D8) {
            temp_f2_3 = M2C_FIELD(arg0, f32 *, 0x138) * temp_f1_5;
            arg_sp34 = temp_f2_3;
            arg_sp38 = M2C_FIELD(arg0, f32 *, 0x13C) * temp_f1_5;
            arg_sp3C = M2C_FIELD(arg0, f32 *, 0x140) * temp_f1_5;
            M2C_FIELD(arg0, f32 *, 0x80) = (f32) (M2C_FIELD(arg0, f32 *, 0x80) + temp_f2_3);
            M2C_FIELD(arg0, f32 *, 0x84) = (f32) (M2C_FIELD(arg0, f32 *, 0x84) + arg_sp38);
            M2C_FIELD(arg0, f32 *, 0x88) = (f32) (M2C_FIELD(arg0, f32 *, 0x88) + arg_sp3C);
            phi_r0_3 = 1U;
        } else {
            M2C_FIELD(&lbl_802DD390, s16 *, 0x28) = 0xB;
            M2C_FIELD(&lbl_802DD390, s8 *, 0x2A) = 6;
            M2C_FIELD(&lbl_802DD390, s32 *, 0x24) = 0x170;
            M2C_FIELD(&lbl_802DD390, u32 *, 0) = arg0;
            temp_f0 = M2C_FIELD(arg0, f32 *, 0x1B0);
            M2C_FIELD(&lbl_802DD390, f32 *, 4) = temp_f0;
            temp_f3_2 = M2C_FIELD(arg0, f32 *, 0x1B4);
            M2C_FIELD(&lbl_802DD390, f32 *, 8) = temp_f3_2;
            temp_f4_2 = M2C_FIELD(arg0, f32 *, 0x1B8);
            M2C_FIELD(&lbl_802DD390, f32 *, 0xC) = temp_f4_2;
            temp_f1_6 = M2C_FIELD(arg0, f32 *, 0x80);
            temp_f0_2 = temp_f1_6 - temp_f0;
            arg_sp34 = temp_f0_2;
            temp_f1_7 = temp_f1_6 + temp_f0_2;
            temp_f2_4 = M2C_FIELD(arg0, f32 *, 0x84);
            temp_f0_3 = temp_f2_4 - temp_f3_2;
            arg_sp38 = temp_f0_3;
            temp_f3_3 = M2C_FIELD(arg0, f32 *, 0x88);
            temp_f2_5 = temp_f3_3 - temp_f4_2;
            M2C_FIELD(&lbl_802DD390, f32 *, 0x14) = (f32) (temp_f2_4 + temp_f0_3);
            M2C_FIELD(&lbl_802DD390, f32 *, 0x10) = temp_f1_7;
            arg_sp3C = temp_f2_5;
            M2C_FIELD(&lbl_802DD390, f32 *, 0x18) = (f32) (temp_f3_3 + temp_f2_5);
            if (fn_80024FD4((u32) &lbl_802DD390, 0x1000U, temp_f1_7) != 0) {
                phi_r0_3 = 1U;
            } else {
                arg_sp40 = M2C_FIELD(arg0, f32 *, 0x70);
                arg_sp44 = M2C_FIELD(arg0, f32 *, 0x74);
                arg_sp48 = M2C_FIELD(arg0, f32 *, 0x78);
                temp_f31_2 = lbl_8038A60C * (f32) *((u8 *)&lbl_802A3050 + ((s8) M2C_FIELD(arg0, u8 *, 0x12D) * 0x28));
                __m2c_bw7 = (fn_80066520((u32) &arg_sp40, (u32) &arg_sp94, 0U, 0x7FFU, (f32) lbl_8038A5E0));
                arg_sp44 = (*( f32 *)(void *)&__m2c_bw7);
                fn_800CB6B0((u32) &arg_sp18, arg0 + 0x164, arg0, (u32) &arg_sp40, (u32) arg_sp98, ((u32) M2C_ERROR(/* unknown instruction: mfcr $r0 */) >> 0x1EU) & 1, 1U, 0U, temp_f31_2, lbl_8038A614, M2C_FIELD(arg0, f32 *, 0x74), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
                phi_r0_3 = 0U;
            }
        }
        if (phi_r0_3 != 0U) {
            M2C_FIELD(arg0, u8 *, 0xF4) = (u8) (M2C_FIELD(arg0, u8 *, 0xF4) | 0x60);
        }
        M2C_FIELD(arg0, f32 *, 0x1B0) = (f32) M2C_FIELD(arg0, f32 *, 0x80);
        M2C_FIELD(arg0, f32 *, 0x1B4) = (f32) M2C_FIELD(arg0, f32 *, 0x84);
        M2C_FIELD(arg0, f32 *, 0x1B8) = (f32) M2C_FIELD(arg0, f32 *, 0x88);
    }
    M2C_FIELD(arg0, u8 *, 0x1BC) = (u8) (M2C_FIELD(arg0, u8 *, 0x1BC) + 1);
    temp_f1_8 = M2C_FIELD(arg0, f32 *, 0x100);
    M2C_FIELD(arg0, f32 *, 0x100) = (f32) (temp_f1_8 - lbl_80385B08);
    M2C_FIELD(arg0, void **, 0x94) = (void *) (M2C_FIELD(arg0, void **, 0x94) + 0x8000);
    M2C_FIELD(arg0, s32 *, 0x90) = (s32) (M2C_FIELD(arg0, s32 *, 0x90) * -1);
    fn_8008C92C(arg0 + 0x80, arg0 + 0x180, arg0 + 0x198, arg0 + 0x170, arg0, 6U, 0U, temp_f1_8, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */));
    fn_800FE798((s32) (s8) M2C_FIELD(arg0, u8 *, 0x12C), M2C_FIELD(arg0, void **, 0x94), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */));
block_85:
    if (M2C_FIELD(arg0, u8 *, 0xF4) & 1) {
        M2C_FIELD(arg0, f32 *, 0xF0) = (f32) (M2C_FIELD(arg0, f32 *, 0xF0) + lbl_80385B08);
        if (M2C_FIELD(arg0, f32 *, 0xF0) > lbl_8038A5D4) {
            M2C_FIELD(arg0, u8 *, 0xF4) = (u8) (M2C_FIELD(arg0, u8 *, 0xF4) & ~0x11);
            M2C_FIELD(arg0, u8 *, 0xF4) = (u8) (M2C_FIELD(arg0, u8 *, 0xF4) | 0x40);
        }
    }
}