#pragma ppc_unroll_factor_limit 1
#pragma ppc_unroll_factor_limit 1
#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern f32 lbl_12_rodata_AC8;
__declspec(section ".data") extern const f32 lbl_12_rodata_ACC;
__declspec(section ".data") extern const f32 lbl_12_rodata_AD0;
__declspec(section ".data") extern const f32 lbl_12_rodata_ADC;
extern M2C_UNK lbl_80223CE8;
extern M2C_UNK lbl_802B2900;
extern const f32 lbl_80385B08;

void fn_12_1AE9C(u8 *arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4) {
    f32 __m2c_bw1;
    f32 __m2c_bw2;
    f32 __m2c_bw3;
    f32 __m2c_bw4;
    u32 saved_reg_r31;
    u8 sp_frame[128] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(s32 *)(sp_frame - 0x10))
#define arg_sp14 (*(M2C_UNK *)(sp_frame - 0xC))
#define arg_sp1C (*(M2C_UNK *)(sp_frame - 0x4))
#define arg_sp24 (*(s16 *)(sp_frame + 0x4))
#define arg_sp28 (*(u16 *)(sp_frame + 0x8))
#define arg_sp30 (*(s32 *)(sp_frame + 0x10))
#define arg_sp34 (*(s32 *)(sp_frame + 0x14))
#define arg_sp38 (*(s32 *)(sp_frame + 0x18))
#define arg_sp40 (*(M2C_UNK *)(sp_frame + 0x20))
#define arg_sp50 (*(M2C_UNK *)(sp_frame + 0x30))
#define arg_sp60 (*(f32 *)(sp_frame + 0x40))
#define arg_sp64 (*(f32 *)(sp_frame + 0x44))
#define arg_sp68 (*(f32 *)(sp_frame + 0x48))
#define arg_sp70 (*(M2C_UNK *)(sp_frame + 0x50))
#define arg_sp80 (*(f32 *)(sp_frame + 0x60))
#define arg_sp84 (*(f32 *)(sp_frame + 0x64))
#define arg_sp88 (*(f32 *)(sp_frame + 0x68))
#define arg_sp90 (*(s16 *)(sp_frame + 0x70))

    f32 var_f1;
    u16 temp_r3_2;
    u32 temp_r3;
    u32 var_r31;
    u8 temp_r0;
    u8 *temp_r4;

    var_r31 = saved_reg_r31;
    var_f1 = farg0;
    arg_sp10 = (s32) M2C_FIELD(arg0, u8 *, 0x25B);
    if ((s32) M2C_FIELD(arg0, s32 *, 0x34) != 0) {
        M2C_FIELD(arg0, f32 *, 0x280) = (f32) (M2C_FIELD(arg0, f32 *, 0x280) + lbl_80385B08);
        if (M2C_FIELD(arg0, f32 *, 0x280) >= lbl_12_rodata_AD0) {
            fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
        }
    } else {
        if ((s32) M2C_FIELD(arg0, u8 *, 0xFE) == 1) {
            if (fn_800F9FC0((u32) M2C_FIELD(arg0, u8 *, 0x259), (u32) &arg_sp10, (u32) (arg0 + 0x25C), 2U, 1U, M2C_FIELD(arg0, f32 *, 0x254), farg1, farg2, farg3, farg4) != 0) {
                M2C_FIELD(arg0, s32 *, 0x34) = (s32) (M2C_FIELD(arg0, s32 *, 0x34) + 1);
                M2C_FIELD(arg0, f32 *, 0x280) = (f32) lbl_12_rodata_ACC;
            }
            M2C_FIELD(arg0, u8 *, 0x25B) = (u8) arg_sp10;
            temp_r4 = (unsigned char *) (M2C_FIELD(arg0, s32 *, 0x260) + (M2C_FIELD(arg0, u8 *, 0x25B) * 0x44));
            fn_800FA944(&arg_sp80, temp_r4, temp_r4 + 0xC, temp_r4 + 0x18, temp_r4 + 0x24);
            arg_sp60 = arg_sp80;
            arg_sp64 = arg_sp84;
            arg_sp68 = arg_sp88;
            fn_800131C4(&arg_sp60, &arg_sp60, arg0 + 0x120);
            arg_sp80 = arg_sp60;
            arg_sp84 = arg_sp64;
            arg_sp88 = arg_sp68;
            fn_8015E874(arg0 + 0x80, arg0 + 0x150, &arg_sp80);
            M2C_FIELD(arg0, f32 *, 0x11C) = (f32) (M2C_FIELD(arg0, f32 *, 0x11C) - lbl_80385B08);
            if (M2C_FIELD(arg0, f32 *, 0x11C) < lbl_12_rodata_ACC) {
                fn_8001DA20(0U, (u32) &arg_sp50);
                fn_8015E8A8(&arg_sp70, &arg_sp50, arg0 + 0x80);
                fn_8015ECE4();
                fn_8015E904(&arg_sp70, &arg_sp70);
                /* add `extern f32 fn_8001DB04(s32);` at file scope if retail shows a bare `bl` with no conversion */
                temp_r3 = fn_8001DB04(0U);
                if (temp_r3 != 0) {
                    __m2c_bw1 = (fn_80026DFC((s32) arg0, (s32) (arg0 + 0x80), (s32) &arg_sp70, 0x2C, (s32) temp_r3));
                    M2C_FIELD(arg0, f32 *, 0x11C) = (*( f32 *)(void *)&__m2c_bw1);
                } else {
                    __m2c_bw2 = (fn_800284DC((u32) arg0, (u32) (arg0 + 0x80), (u32) &arg_sp70, 0x2CU));
                    M2C_FIELD(arg0, f32 *, 0x11C) = (*( f32 *)(void *)&__m2c_bw2);
                }
                fn_800CF3D0((u32) arg0, 0x2CU, 0U, (u32) (arg0 + 0x80), 1U, lbl_12_rodata_AC8);
            }
            fn_80124060((s32) arg0, (s32) (arg0 + 0x80), 0x40);
            __m2c_bw3 = (fn_80065284((u32) (arg0 + 0x80), (u32) &arg_sp90, (u32) arg0, 2U, M2C_FIELD(&lbl_80223CE8, f32 *, 0x1138)));
            var_f1 = (*( f32 *)(void *)&__m2c_bw3);
            if (arg_sp90 >= 0) {
                if ((s8) M2C_FIELD(arg0, u8 *, 0x26D) == 0) {
                    fn_8015E8A8(&arg_sp40, arg0 + 0x80, arg0 + 0x170);
                    fn_8015E904(&arg_sp40, &arg_sp40);
                    fn_80123F20((s32) &arg_sp30, (s32) &arg_sp40);
                    arg_sp24 = (s16) arg_sp30;
                    arg_sp24 = (s16) arg_sp34;
                    arg_sp28 = (s16) arg_sp38;
                    temp_r0 = M2C_FIELD(arg0, u8 *, 0x26E);
                    if ((s8) temp_r0 != 1) {
                        if ((s8) temp_r0 < 1) {
                            if ((s8) temp_r0 < 0) {

                            } else {
                                var_r31 = 0x252;
                                fn_8015E8DC(&arg_sp40, &arg_sp40);
                            }
                        }
                    } else {
                        var_r31 = 0x253;
                        fn_8015E8DC(&arg_sp40, &arg_sp40);
                    }
                    fn_8015E874(&arg_sp40, arg0 + 0x80, &arg_sp40);
                    __m2c_bw4 = (fn_800D335C((u32) &arg_sp1C, 0U, 0U, var_r31, (u32) &arg_sp40, (u32) &arg_sp24, 4U, 1U, lbl_12_rodata_ADC));
                    var_f1 = (*( f32 *)(void *)&__m2c_bw4);
                    M2C_FIELD(arg0, u8 *, 0x26D) = 1U;
                    M2C_FIELD(arg0, u8 *, 0x26E) = (u8) (M2C_FIELD(arg0, u8 *, 0x26E) + 1);
                }
            } else {
                M2C_FIELD(arg0, u8 *, 0x26D) = 0U;
            }
        }
        M2C_FIELD(arg0, f32 *, 0x170) = (f32) M2C_FIELD(arg0, f32 *, 0x80);
        M2C_FIELD(arg0, f32 *, 0x174) = (f32) M2C_FIELD(arg0, f32 *, 0x84);
        M2C_FIELD(arg0, f32 *, 0x178) = (f32) M2C_FIELD(arg0, f32 *, 0x88);
        fn_8008C92C((u32) (arg0 + 0x80), (u32) (arg0 + 0x230), (u32) (arg0 + 0x248), (u32) (arg0 + 0x220), 0U, 6U, 0U, var_f1);
        temp_r3_2 = M2C_FIELD(arg0, u16 *, 0x100);
        if (temp_r3_2 & 0x4000) {
            if (temp_r3_2 & 0x2000) {
                fn_800D335C((u32) &arg_sp14, 0U, 0U, 0x109U, (u32) (arg0 + 0x80), 0U, 0U, 1U, lbl_12_rodata_AD0);
                fn_8009145C(0x39U, (u32) (arg0 + 0x80), 0U, 0U, lbl_12_rodata_AC8, lbl_12_rodata_ACC);
                M2C_FIELD(arg0, u16 *, 0x100) = (u16) (M2C_FIELD(arg0, u16 *, 0x100) & 0xFFFFDFFF);
                return;
            }
            M2C_FIELD(arg0, s32 *, 0x34) = (s32) (M2C_FIELD(arg0, s32 *, 0x34) + 1);
        }
    }
}
