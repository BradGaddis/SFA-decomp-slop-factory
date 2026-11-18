#include "types.h"

extern f32 fn_16_55B8(); /* static */
__declspec(section ".data") extern f32 lbl_16_rodata_340;
__declspec(section ".data") extern f32 lbl_16_rodata_344;
__declspec(section ".data") extern f32 lbl_16_rodata_348;
__declspec(section ".data") extern f32 lbl_16_rodata_34C;
__declspec(section ".data") extern f32 lbl_16_rodata_350;
__declspec(section ".data") extern f32 lbl_16_rodata_354;
__declspec(section ".data") extern f32 lbl_16_rodata_360;
__declspec(section ".data") extern f32 lbl_16_rodata_364;
extern f32 lbl_80385B08;

void fn_16_4EF4(u8 *arg0, void *arg1, f32 farg0, f32 farg1) {
    f32 __m2c_bw1;
    f32 __m2c_bw2;
    f32 __m2c_bw3;
    f32 __m2c_bw4;
    f32 __m2c_bw5;
    f64 __m2c_bw6;
    f32 __m2c_bw7;
    u8 sp_frame[160] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(s32 *)(sp_frame - 0x10))
#define arg_sp14 (*(M2C_UNK *)(sp_frame - 0xC))
#define arg_sp18 (*(f32 *)(sp_frame - 0x8))
#define arg_sp20 (*(f32 *)(sp_frame + 0x0))
#define arg_sp24 (*(f32 *)(sp_frame + 0x4))
#define arg_sp28 (*(f32 *)(sp_frame + 0x8))
#define arg_sp2C (*(f32 *)(sp_frame + 0xC))
#define arg_sp30 (*(f32 *)(sp_frame + 0x10))
#define arg_sp34 (*(f32 *)(sp_frame + 0x14))
#define arg_sp38 (*(f32 *)(sp_frame + 0x18))
#define arg_sp40 (*(f32 *)(sp_frame + 0x20))
#define arg_sp44 (*(f32 *)(sp_frame + 0x24))
#define arg_sp48 (*(f32 *)(sp_frame + 0x28))
#define arg_sp4C (*(s32 *)(sp_frame + 0x2C))
#define arg_sp50 (*(f32 *)(sp_frame + 0x30))
#define arg_sp54 (*(f32 *)(sp_frame + 0x34))
#define arg_sp58 (*(f32 *)(sp_frame + 0x38))
#define arg_sp60 (*(M2C_UNK *)(sp_frame + 0x40))
#define arg_sp64 (*(s16 *)(sp_frame + 0x44))

    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f31;
    f32 temp_f5;
    f32 temp_f6;
    f32 temp_f7;
    s32 temp_r23;
    s32 var_r28;
    s32 var_r31;
    u16 var_r3;
    u16 var_r4;
    u8 temp_r0;
    u8 *temp_r3;
    u8 *temp_r3_2;
    u8 *var_r29;
    u8 *var_r30;

    temp_r0 = M2C_FIELD(arg0, u8 *, 0x1E4);
    temp_f5 = M2C_FIELD(arg0, f32 *, 0x1D0) + M2C_FIELD(arg0, f32 *, 0x1D4);
    temp_f7 = M2C_FIELD(arg0, f32 *, 0x1D8);
    temp_f6 = M2C_FIELD(arg0, f32 *, 0x1DC);
    temp_f31 = (lbl_16_rodata_340 + ((temp_f6 + (temp_f7 + temp_f5)) / lbl_16_rodata_344)) * farg1;
    if ((s8) temp_r0 != 1) {
        if ((s8) temp_r0 < 1) {
            if ((s8) temp_r0 < 0) {

            } else {
                temp_f0 = temp_f7 + temp_f6;
                if ((temp_f5 > farg0) || (temp_f0 > farg0)) {
                    if (temp_f5 > temp_f0) {
                        M2C_FIELD(arg0, u8 *, 0x1E5) = 0U;
                    } else {
                        M2C_FIELD(arg0, u8 *, 0x1E5) = 2U;
                    }
                    temp_r3 = arg0 + (((s8) M2C_FIELD(arg0, u8 *, 0x1E5) * 0x70) + 0x10);
                    M2C_FIELD(temp_r3, f32 *, 0x34) = (f32) lbl_16_rodata_348;
                    M2C_FIELD(temp_r3, f32 *, 0x40) = (f32) M2C_FIELD(temp_r3, f32 *, 0x20);
                    M2C_FIELD(temp_r3, f32 *, 0x44) = (f32) M2C_FIELD(temp_r3, f32 *, 0x24);
                    M2C_FIELD(temp_r3, f32 *, 0x48) = (f32) M2C_FIELD(temp_r3, f32 *, 0x28);
                    M2C_FIELD((arg0 + (s8) M2C_FIELD(arg0, u8 *, 0x1E5)), s8 *, 0x1E0) = 0;
                    M2C_FIELD(arg0, f32 *, 0x1E8) = (f32) (lbl_16_rodata_34C * farg1);
                    M2C_FIELD(arg0, u8 *, 0x1E4) = (u8) (M2C_FIELD(arg0, u8 *, 0x1E4) + 1);
                }
            }
        } else if ((s8) temp_r0 < 3) {
            if ((s8) M2C_FIELD((arg0 + (s8) M2C_FIELD(arg0, u8 *, 0x1E5)), u8 *, 0x1E0) != 0) {
                M2C_FIELD(arg0, u8 *, 0x1E4) = 0U;
            }
        }
    } else {
        M2C_FIELD(arg0, f32 *, 0x1E8) = (f32) -((lbl_80385B08 * temp_f31) - M2C_FIELD(arg0, f32 *, 0x1E8));
        if (M2C_FIELD(arg0, f32 *, 0x1E8) <= lbl_16_rodata_348) {
            M2C_FIELD(arg0, u8 *, 0x1E5) = (u8) ((M2C_FIELD(arg0, u8 *, 0x1E5) + 1) & 3);
            temp_r3_2 = arg0 + (((s8) M2C_FIELD(arg0, u8 *, 0x1E5) * 0x70) + 0x10);
            M2C_FIELD(temp_r3_2, f32 *, 0x34) = (f32) lbl_16_rodata_348;
            M2C_FIELD(temp_r3_2, f32 *, 0x40) = (f32) M2C_FIELD(temp_r3_2, f32 *, 0x20);
            M2C_FIELD(temp_r3_2, f32 *, 0x44) = (f32) M2C_FIELD(temp_r3_2, f32 *, 0x24);
            M2C_FIELD(temp_r3_2, f32 *, 0x48) = (f32) M2C_FIELD(temp_r3_2, f32 *, 0x28);
            M2C_FIELD((arg0 + (s8) M2C_FIELD(arg0, u8 *, 0x1E5)), s8 *, 0x1E0) = 0;
            M2C_FIELD(arg0, u8 *, 0x1E4) = (u8) (M2C_FIELD(arg0, u8 *, 0x1E4) + 1);
        }
    }
    fn_8015D214(M2C_FIELD(arg0, s32 *, 0));
    var_r30 = arg0;
    var_r29 = arg0;
    var_r28 = 0;
    var_r31 = 0;
    do {
        fn_8015EA1C(var_r30 + 0x20, M2C_FIELD(arg0, s32 *, 4) + var_r31);
        fn_8015EA1C(&arg_sp50, M2C_FIELD(arg0, s32 *, 4) + (var_r31 + 0x10));
        fn_8015E8DC(&arg_sp40, arg1);
        temp_r23 = var_r28 + 0x1E0;
        temp_f1 = arg_sp58;
        arg_sp50 += arg_sp40;
        arg_sp54 += arg_sp44;
        arg_sp58 = temp_f1 + arg_sp48;
        if ((s8) *(arg0 + temp_r23) == 0) {
            *(arg0 + temp_r23) = (s8) fn_16_55B8(var_r30 + 0x10, &arg_sp50, temp_f31);
            if ((s8) *(arg0 + temp_r23) != 0) {
                arg_sp2C = M2C_FIELD(var_r30, f32 *, 0x60);
                arg_sp30 = M2C_FIELD(var_r30, f32 *, 0x64) - lbl_16_rodata_350;
                arg_sp34 = M2C_FIELD(var_r30, f32 *, 0x68);
                fn_800CC16C((u32) &arg_sp2C, M2C_FIELD(var_r30, u32 *, 0x7C), 0U, 1U, lbl_16_rodata_354);
                fn_8009145C(0x5EU, (u32) (var_r30 + 0x60), 0U, 0U, lbl_16_rodata_340, lbl_16_rodata_348);
            }
        } else {
            arg_sp20 = M2C_FIELD(var_r30, f32 *, 0x30);
            arg_sp24 = M2C_FIELD(var_r30, f32 *, 0x34);
            arg_sp28 = M2C_FIELD(var_r30, f32 *, 0x38);
            __m2c_bw1 = (fn_80066520((u32) &arg_sp20, (u32) &arg_sp60, M2C_FIELD(var_r30, u32 *, 0x10), 1U, temp_f1));
            arg_sp24 = lbl_16_rodata_350 + (*( f32 *)(void *)&__m2c_bw1);
            M2C_FIELD(var_r30, f32 *, 0x34) = fn_800317AC(0x2F8, (s32) &lbl_16_rodata_348, (s32) &lbl_16_rodata_350);
            M2C_FIELD(var_r30, u32 *, 0x7C) = (u32) arg_sp64;
        }
        fn_8015E8A8(&arg_sp14, var_r30 + 0x30, var_r30 + 0x20);
        __m2c_bw2 = (fn_8015ECE4());
        temp_f1_2 = (*( f32 *)(void *)&__m2c_bw2);
        fn_800319F0((u32) &arg_sp10, (u32) (var_r30 + 0x74), (u32) &arg_sp14, temp_f1_2);
        fn_80031490((u32) (var_r30 + 0x6C), (u32) (var_r30 + 0x70), M2C_FIELD(var_r30, f32 *, 0x3C), M2C_FIELD(var_r30, f32 *, 0x40), temp_f1_2);
        M2C_FIELD(var_r30, s32 *, 0x6C) = (s32) (u16) (arg_sp10 - M2C_FIELD(var_r30, s32 *, 0x6C));
        M2C_FIELD(var_r30, s32 *, 0x70) = (s32) -M2C_FIELD(var_r30, s32 *, 0x70);
        fn_8015E8A8(&arg_sp50, &arg_sp50, var_r30 + 0x20);
        var_r4 = fn_80031F94(arg_sp50, arg_sp58) - M2C_FIELD(var_r30, s32 *, 0x74);
        if ((s32) var_r4 >= 0x8000) {
            var_r4 = 0x10000 - var_r4;
        }
        var_r3 = M2C_FIELD(var_r30, s32 *, 0x70) - 0x4000;
        if ((s32) var_r3 >= 0x8000) {
            var_r3 = 0x10000 - var_r3;
        }
        var_r28 += 1;
        var_r31 += 0x30;
        var_r30 += 0x70;
        M2C_FIELD(var_r29, f32 *, 0x1D0) = (f32) (var_r4 + var_r3);
        var_r29 += 4;
    } while (var_r28 < 4);
}

void fn_16_53A0(u8 *arg0, s32 arg1, s32 arg2, u32 arg3, void *arg_sp0, s32 arg_sp10, M2C_UNK arg_sp14, f32 arg_sp20, f32 arg_sp24, f32 arg_sp28, f32 arg_sp30, f32 arg_sp34, f32 arg_sp38, f32 arg_sp40, f32 arg_sp44, f32 arg_sp48, M2C_UNK arg_sp50, s16 arg_sp54) {
    f32 temp_f1;
    f32 temp_f30;
    f32 temp_f31;
    s32 temp_r0;
    s32 temp_r5;
    s32 var_r29;
    s32 var_r31;
    u8 *var_r30;

    M2C_FIELD(arg0, s32 *, 0) = arg2;
    M2C_FIELD(arg0, s32 *, 4) = arg1;
    fn_8015D214(M2C_FIELD(arg0, s32 *, 0));
    temp_f31 = lbl_16_rodata_340;
    var_r30 = arg0;
    temp_f30 = lbl_16_rodata_350;
    var_r29 = 0;
    var_r31 = 0;
    do {
        temp_r5 = M2C_FIELD(arg0, s32 *, 4);
        M2C_FIELD(var_r30, f32 *, 0x3C) = (f32) *(temp_r5 + (var_r31 + 0x1C));
        M2C_FIELD(var_r30, f32 *, 0x40) = (f32) *(M2C_FIELD(arg0, s32 *, 4) + (var_r31 + 0x20));
        fn_8015EA1C(&arg_sp40, M2C_FIELD(arg0, s32 *, 4) + var_r31, temp_r5);
        fn_8015EA1C(&arg_sp30, M2C_FIELD(arg0, s32 *, 4) + (var_r31 + 0x10));
        M2C_FIELD(var_r30, u32 *, 0x10) = arg3;
        M2C_FIELD(var_r30, f32 *, 0x44) = temp_f31;
        M2C_FIELD(var_r30, f32 *, 0x20) = arg_sp40;
        M2C_FIELD(var_r30, f32 *, 0x24) = arg_sp44;
        M2C_FIELD(var_r30, f32 *, 0x28) = arg_sp48;
        M2C_FIELD(var_r30, f32 *, 0x30) = arg_sp30;
        M2C_FIELD(var_r30, f32 *, 0x34) = arg_sp34;
        M2C_FIELD(var_r30, f32 *, 0x38) = arg_sp38;
        arg_sp20 = arg_sp30;
        arg_sp24 = arg_sp34;
        arg_sp28 = arg_sp38;
        __m2c_bw3 = (fn_80066520((u32) &arg_sp20, (u32) &arg_sp50, M2C_FIELD(var_r30, u32 *, 0x10), 0x20U, arg_sp34));
        arg_sp24 = temp_f30 + (*( f32 *)(void *)&__m2c_bw3);
        M2C_FIELD(var_r30, f32 *, 0x60) = arg_sp20;
        M2C_FIELD(var_r30, f32 *, 0x64) = arg_sp24;
        M2C_FIELD(var_r30, f32 *, 0x68) = arg_sp28;
        M2C_FIELD(var_r30, f32 *, 0x50) = arg_sp20;
        M2C_FIELD(var_r30, f32 *, 0x54) = arg_sp24;
        M2C_FIELD(var_r30, f32 *, 0x58) = arg_sp28;
        M2C_FIELD(var_r30, f32 *, 0x30) = arg_sp20;
        M2C_FIELD(var_r30, f32 *, 0x34) = arg_sp24;
        M2C_FIELD(var_r30, f32 *, 0x38) = arg_sp28;
        M2C_FIELD(var_r30, s32 *, 0x7C) = (s32) arg_sp54;
        fn_8015E8A8(&arg_sp14, var_r30 + 0x30, var_r30 + 0x20);
        __m2c_bw4 = (fn_8015ECE4());
        temp_f1 = (*( f32 *)(void *)&__m2c_bw4);
        fn_800319F0((u32) &arg_sp10, (u32) (var_r30 + 0x74), (u32) &arg_sp14, temp_f1);
        fn_80031490((u32) (var_r30 + 0x6C), (u32) (var_r30 + 0x70), M2C_FIELD(var_r30, f32 *, 0x3C), M2C_FIELD(var_r30, f32 *, 0x40), temp_f1);
        temp_r0 = var_r29 + 0x1E0;
        var_r29 += 1;
        var_r31 += 0x30;
        M2C_FIELD(var_r30, s32 *, 0x6C) = (s32) (u16) (arg_sp10 - M2C_FIELD(var_r30, s32 *, 0x6C));
        var_r30 += 0x70;
        M2C_FIELD(var_r30, s32 *, 0x70) = (s32) -M2C_FIELD(var_r30, s32 *, 0x70);
        *(arg0 + temp_r0) = 1;
    } while (var_r29 < 4);
}

f32 fn_16_55B8(u8 *arg0, f32 *arg1, f32 farg0, void *arg_sp0, f32 arg_sp10, f32 arg_sp14, f32 arg_sp18, s32 arg_sp20, M2C_UNK arg_sp4C, s16 arg_sp50) {
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f30;
    f32 temp_f31;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f4;
    f32 temp_f5;

    if (M2C_FIELD(arg0, f32 *, 0x34) >= lbl_16_rodata_340) {
        return lbl_16_rodata_340;
    }
    temp_f1 = M2C_FIELD(arg1, f32 *, 4);
    arg_sp10 = M2C_FIELD(arg1, f32 *, 0);
    arg_sp14 = temp_f1;
    arg_sp18 = M2C_FIELD(arg1, f32 *, 8);
    __m2c_bw5 = (fn_80066520((u32) &arg_sp10, (u32) &arg_sp4C, M2C_FIELD(arg0, u32 *, 0), 1U, temp_f1));
    arg_sp14 = lbl_16_rodata_350 + (*( f32 *)(void *)&__m2c_bw5);
    M2C_FIELD(arg0, f32 *, 0x50) = arg_sp10;
    M2C_FIELD(arg0, f32 *, 0x54) = fn_800317AC(0x2F8, (s32) &lbl_16_rodata_350);
    M2C_FIELD(arg0, f32 *, 0x58) = arg_sp18;
    M2C_FIELD(arg0, s32 *, 0x6C) = (s32) arg_sp50;
    M2C_FIELD(arg0, f32 *, 0x34) = (f32) ((farg0 * lbl_80385B08) + M2C_FIELD(arg0, f32 *, 0x34));
    temp_f2 = M2C_FIELD(arg0, f32 *, 0x34);
    if (temp_f2 >= lbl_16_rodata_340) {
        M2C_FIELD(arg0, f32 *, 0x34) = (f32) lbl_16_rodata_340;
        M2C_FIELD(arg0, f32 *, 0x20) = (f32) M2C_FIELD(arg0, f32 *, 0x50);
        M2C_FIELD(arg0, f32 *, 0x24) = (f32) M2C_FIELD(arg0, f32 *, 0x54);
        M2C_FIELD(arg0, f32 *, 0x28) = (f32) M2C_FIELD(arg0, f32 *, 0x58);
        return lbl_16_rodata_340;
    }
    __m2c_bw6 = (fn_801FFB30(lbl_16_rodata_360 * temp_f2 * lbl_16_rodata_34C));
    temp_f31 = (f32) (*( f64 *)(void *)&__m2c_bw6);
    __m2c_bw7 = (fn_801FFB30(lbl_16_rodata_360 * M2C_FIELD(arg0, f32 *, 0x34)));
    temp_f30 = (f32) (*( f64 *)(void *)&__m2c_bw7);
    fn_8015E8A8(&arg_sp10, arg0 + 0x50, arg0 + 0x40);
    temp_f3 = arg_sp10 * temp_f31;
    temp_f5 = arg_sp14 * temp_f31;
    temp_f4 = arg_sp18 * temp_f31;
    arg_sp10 = temp_f3;
    arg_sp14 = temp_f5;
    arg_sp18 = temp_f4;
    temp_f3_2 = temp_f3 + M2C_FIELD(arg0, f32 *, 0x40);
    arg_sp10 = temp_f3_2;
    temp_f2_2 = temp_f5 + M2C_FIELD(arg0, f32 *, 0x44);
    arg_sp14 = temp_f2_2;
    arg_sp14 = (lbl_16_rodata_350 * temp_f30) + temp_f2_2;
    arg_sp18 = temp_f4 + M2C_FIELD(arg0, f32 *, 0x48);
    M2C_FIELD(arg0, f32 *, 0x20) = temp_f3_2;
    M2C_FIELD(arg0, f32 *, 0x24) = arg_sp14;
    M2C_FIELD(arg0, f32 *, 0x28) = arg_sp18;
    arg_sp20 = 0;
    arg_sp44 = 0x50;
    arg_sp48 = 0x63;
    arg_sp48 = 5;
    arg_sp40 = 1;
    arg_sp24 = arg_sp10;
    arg_sp28 = arg_sp14;
    arg_sp2C = arg_sp18;
    arg_sp30 = lbl_16_rodata_364;
    fn_80025494((u32) &arg_sp20, arg_sp18);
    return lbl_16_rodata_348;
}