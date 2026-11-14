#pragma ppc_unroll_factor_limit 1
#pragma ppc_unroll_factor_limit 1
#include "types.h"

extern M2C_UNK fn_12_8868(); /* extern */
__declspec(section ".data") extern const f32 lbl_12_rodata_3A8;
__declspec(section ".data") extern const f32 lbl_12_rodata_3AC;
__declspec(section ".data") extern const f32 lbl_12_rodata_3B0;
__declspec(section ".data") extern const f32 lbl_12_rodata_3B4;
__declspec(section ".data") extern const f32 lbl_12_rodata_3B8;
__declspec(section ".data") extern f32 lbl_12_rodata_3C4;
__declspec(section ".data") extern const f32 lbl_12_rodata_3D8;
__declspec(section ".data") extern const f32 lbl_12_rodata_3E0;
__declspec(section ".data") extern const f32 lbl_12_rodata_3E8;
__declspec(section ".data") extern f32 lbl_12_rodata_3EC;
__declspec(section ".data") extern f32 lbl_12_rodata_3F4;
__declspec(section ".data") extern f32 lbl_12_rodata_3F8;
__declspec(section ".data") extern f32 lbl_12_rodata_3FC;
__declspec(section ".data") extern const f32 lbl_12_rodata_408;
__declspec(section ".data") extern const f32 lbl_12_rodata_40C;
__declspec(section ".data") extern const f32 lbl_12_rodata_410;
__declspec(section ".data") extern f32 lbl_12_rodata_428;
__declspec(section ".data") extern f32 lbl_12_rodata_42C;
__declspec(section ".data") extern f32 lbl_12_rodata_430;
__declspec(section ".data") extern f32 lbl_12_rodata_434;
extern M2C_UNK lbl_8021D22C;
extern M2C_UNK lbl_802B2900;
extern f32 lbl_80385B08;

void fn_12_805C(u8 *arg0) {
    u8 sp_frame[68] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(M2C_UNK *)(sp_frame - 0x10))
#define arg_sp20 (*(M2C_UNK *)(sp_frame + 0x0))
#define arg_sp2C (*(f32 *)(sp_frame + 0xC))
#define arg_sp30 (*(f32 *)(sp_frame + 0x10))
#define arg_sp34 (*(f32 *)(sp_frame + 0x14))
#define arg_sp38 (*(f32 *)(sp_frame + 0x18))
#define arg_sp40 (*(f32 *)(sp_frame + 0x20))
#define arg_sp44 (*(f32 *)(sp_frame + 0x24))
#define arg_sp48 (*(f32 *)(sp_frame + 0x28))
#define arg_sp50 (*(M2C_UNK *)(sp_frame + 0x30))
#define arg_sp60 (*(M2C_UNK *)(sp_frame + 0x40))

    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f31;
    u16 temp_r3;
    u32 *temp_r31;
    u32 *temp_r31_2;
    u32 *temp_r4;
    u8 temp_r0;
    u8 *temp_r6;
    f32 phi_f2;
    f32 phi_f1;

    f32 __m2c_bw1;
    temp_r4 = M2C_FIELD(arg0, u32 **, 0x10);
    if (((u32) M2C_FIELD((u32) arg0, u32 *, 0x150) != (u32) temp_r4) || ((u32) M2C_FIELD(arg0, u32 *, 0x154) != (u32) *temp_r4)) {
        fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
        return;
    }
    fn_801243BC(arg0 + 0xE8);
    temp_r31 = M2C_FIELD(arg0, u32 **, 0x10);
    if ((s32) M2C_FIELD(temp_r31, u8 *, 0xFE) == 1) {
        fn_8001DA20(0U, (u32) &arg_sp50);
        fn_8015E8A8(&arg_sp60, &arg_sp50, arg0 + 0x70);
        __m2c_bw1 = (fn_8015ECE4(((s32)0), ((s32)0), ((s32)0), ((s32)0)));
        temp_f31 = (*( f32 *)(void *)&__m2c_bw1);
        fn_8015E904(&arg_sp60, &arg_sp60);
        fn_800315D8((u32) (arg0 + 0x110), (u32) &arg_sp60, 0x1AEU, ((s32)0), lbl_12_rodata_3E8, ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
        fn_80123F20((s32) (arg0 + 0x90), (s32) (arg0 + 0x110));
        M2C_FIELD(arg0, s32 *, 0x90) = (s32) (M2C_FIELD(arg0, s32 *, 0x90) - M2C_FIELD(temp_r31, s32 *, 0x90));
        M2C_FIELD(arg0, s32 *, 0x94) = (s32) (M2C_FIELD(arg0, s32 *, 0x94) - M2C_FIELD(temp_r31, s32 *, 0x94));
        M2C_FIELD(arg0, s32 *, 0x98) = (s32) (M2C_FIELD(arg0, s32 *, 0x98) - M2C_FIELD(temp_r31, s32 *, 0x98));
        temp_r0 = M2C_FIELD(arg0, u8 *, 0x160);
        temp_r31_2 = M2C_FIELD(arg0, u32 **, 0x10);
        if ((s8) temp_r0 < 2) {
            temp_r6 = arg0 + (((s8) temp_r0 * 4) & 4);
            M2C_FIELD(temp_r6, s32 *, 0x158) = (s32) -((lbl_12_rodata_3EC * lbl_80385B08) - (f32) M2C_FIELD(temp_r6, s32 *, 0x158));
            temp_f1 = M2C_FIELD(arg0, f32 *, 0x11C);
            ((s32)0);
            if (temp_f1 == lbl_12_rodata_3B8) {
                temp_f1_2 = M2C_FIELD(temp_r31_2, f32 *, 0x1C8);
                ((s32)0);
                if (temp_f1_2 == lbl_12_rodata_3B8) {
                    M2C_FIELD(temp_r31_2, f32 *, 0x1C8) = (f32) lbl_12_rodata_3B8;
                    if (M2C_FIELD(arg0, u8 *, 0x160) & 1) {
                        M2C_FIELD(temp_r31_2, s16 *, 0x1C4) = 0x37;
                        M2C_FIELD(temp_r31_2, f32 *, 0x1CC) = (f32) lbl_12_rodata_3B0;
                        M2C_FIELD(temp_r31_2, f32 *, 0x1D0) = (f32) lbl_12_rodata_3B4;
                        M2C_FIELD(temp_r31_2, s8 *, 0x1C6) = 6;
                        arg_sp40 = lbl_12_rodata_408;
                        arg_sp44 = lbl_12_rodata_40C;
                        arg_sp48 = lbl_12_rodata_410;
                    } else {
                        M2C_FIELD(temp_r31_2, s16 *, 0x1C4) = 0x3A;
                        M2C_FIELD(temp_r31_2, f32 *, 0x1CC) = (f32) lbl_12_rodata_3A8;
                        M2C_FIELD(temp_r31_2, f32 *, 0x1D0) = (f32) lbl_12_rodata_3AC;
                        M2C_FIELD(temp_r31_2, s8 *, 0x1C6) = 3;
                        arg_sp40 = lbl_12_rodata_3D8;
                        arg_sp44 = lbl_12_rodata_3F4;
                        arg_sp48 = lbl_12_rodata_3F8;
                    }
                    fn_12_8868(arg0, &arg_sp60, &arg_sp40, temp_f31, lbl_12_rodata_3FC);
                    if ((s8) M2C_FIELD(arg0, u8 *, 0x160) > 1) {
                        M2C_FIELD(temp_r31_2, u8 *, 0x1C7) = 4U;
                    }
                } else {
                    M2C_FIELD(temp_r31_2, f32 *, 0x1C8) = (f32) (temp_f1_2 - lbl_80385B08);
                }
            } else {
                M2C_FIELD(arg0, f32 *, 0x11C) = (f32) (temp_f1 - lbl_80385B08);
            }
        } else {
            temp_f1_3 = M2C_FIELD(arg0, f32 *, 0x11C);
            ((s32)0);
            if (temp_f1_3 == lbl_12_rodata_3B8) {
                if (M2C_FIELD(temp_r31_2, u8 *, 0x1C7) & 1) {
                    phi_f2 = lbl_12_rodata_428;
                } else {
                    phi_f2 = lbl_12_rodata_42C;
                }
                arg_sp30 = phi_f2;
                arg_sp34 = lbl_12_rodata_430;
                arg_sp38 = lbl_12_rodata_3B8;
                fn_80124110((s32) &arg_sp30, (s32) &arg_sp30, (s32) arg0);
                fn_800CF3D0((u32) arg0, 0x2EU, 0U, (u32) &arg_sp30, 1U, lbl_12_rodata_3C4);
                fn_80125C0C((u32) M2C_FIELD(arg0, u32 **, 0x10), (u32) &arg_sp30, (u32) &arg_sp60, 0x3EU);
                fn_8009145C(3U, (u32) &arg_sp30, 0U, 0U, ((s32)0), ((s32)0), ((s32)0), lbl_12_rodata_3C4, lbl_12_rodata_3B8);
                M2C_FIELD(temp_r31_2, u8 *, 0x1C7) = (u8) (M2C_FIELD(temp_r31_2, u8 *, 0x1C7) - 1);
                M2C_FIELD(arg0, f32 *, 0x11C) = (f32) lbl_12_rodata_434;
                if ((s8) M2C_FIELD(temp_r31_2, u8 *, 0x1C7) <= 0) {
                    M2C_FIELD(arg0, u8 *, 0x160) = 0U;
                    M2C_FIELD(temp_r31_2, u8 *, 0x1C7) = 6U;
                }
            } else {
                M2C_FIELD(arg0, f32 *, 0x11C) = (f32) (temp_f1_3 - lbl_80385B08);
            }
        }
    }
    fn_80124060((s32) arg0, (s32) (arg0 + 0x70), 0x40, ((s32)0));
    temp_r3 = M2C_FIELD(arg0, u16 *, 0x100);
    if (temp_r3 & 0x4000) {
        if (temp_r3 & 0x2000) {
            fn_8009145C(0x46U, (u32) (arg0 + 0x70), 0U, 0U, ((s32)0), ((s32)0), ((s32)0), lbl_12_rodata_3C4, lbl_12_rodata_3B8);
            fn_80160E14(M2C_FIELD(arg0, u32 *, 0xA8), -1U, (u32) &arg_sp20);
            if (lbl_12_rodata_3B8 != arg_sp2C) {
                phi_f1 = lbl_12_rodata_3E0 * arg_sp2C;
            } else {
                phi_f1 = lbl_12_rodata_3C4;
            }
            fn_800D335C((u32) &arg_sp10, 0U, 0U, 0x18U, (u32) (arg0 + 0x70), 0U, 0U, 1U, phi_f1);
            M2C_FIELD(arg0, u16 *, 0x100) = (u16) (M2C_FIELD(arg0, u16 *, 0x100) & 0xFFFFDFFF);
            fn_80121C0C((u32) (arg0 + 0x70), (u32) &lbl_8021D22C, 4U);
            return;
        }
        fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
    }
}
