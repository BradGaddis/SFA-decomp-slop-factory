#pragma ppc_unroll_factor_limit 1
#pragma ppc_unroll_factor_limit 1
#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8025FF90;
__declspec(section ".data") extern M2C_UNK lbl_802B2900;
extern s32 lbl_80385AE8;
extern f32 lbl_80385B08;
extern const f32 lbl_8038A7E4;
extern const f32 lbl_8038A7F0;
extern const f32 lbl_8038A7F4;
extern const f32 lbl_8038A804;
extern const f32 lbl_8038A80C;
extern const f32 lbl_8038A810;
extern const f32 lbl_8038A814;
extern const f32 lbl_8038A818;
extern const f32 lbl_8038A81C;
extern f32 lbl_8038A820;
extern f64 lbl_8038A828;

void fn_80121FD8(u32 arg0) {
    u8 sp_frame[108] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(M2C_UNK *)(sp_frame - 0x10))
#define arg_sp18 (*(M2C_UNK *)(sp_frame - 0x8))
#define arg_sp20 (*(M2C_UNK *)(sp_frame + 0x0))
#define arg_sp30 (*(M2C_UNK *)(sp_frame + 0x10))
#define arg_sp3C (*(f32 *)(sp_frame + 0x1C))
#define arg_sp40 (*(s16 *)(sp_frame + 0x20))
#define arg_sp44 (*(s16 *)(sp_frame + 0x24))
#define arg_sp54 (*(f32 *)(sp_frame + 0x34))
#define arg_sp58 (*(f32 *)(sp_frame + 0x38))
#define arg_sp5C (*(f32 *)(sp_frame + 0x3C))

    f32 __attribute__((aligned(16))) temp_f6;
    f32 __attribute__((aligned(16))) var_f1;
    s32 __attribute__((aligned(16))) temp_r26;
    s32 temp_r31;
    s32 __attribute__((aligned(16))) var_r24;
    s32 __attribute__((aligned(16))) var_r28;
    u32 *temp_r5;
    u32 var_r29;
    u32 var_r30;

    temp_r5 = M2C_FIELD(arg0, u32 **, 0x10);
    if (((u32) M2C_FIELD(arg0, u32 *, 0x128) != (u32) temp_r5) || ((u32) M2C_FIELD(arg0, u32 *, 0x12C) != (u32) *temp_r5)) {
        fn_8003CFD0((u32) &lbl_802B2900, arg0);
        return;
    }
    M2C_FIELD(arg0, f32 *, 0x10C) = (f32) (M2C_FIELD(arg0, f32 *, 0x10C) + lbl_80385B08);
    if (M2C_FIELD(arg0, f32 *, 0x10C) < lbl_8038A7F0) {
        var_r30 = arg0;
        var_r29 = arg0;
        var_r24 = 0;
        var_r28 = 0;
        temp_r31 = (((u32) M2C_FIELD(arg0, u32 *, 0x11C) >> 0x1FU) ^ 1) + 4;
loop_22:
        if (var_r24 < temp_r31) {
            temp_r26 = var_r24 + 0x123;
            if ((s8) M2C_FIELD(temp_r26 + arg0, M2C_UNK *, 0) == 0) {
                M2C_FIELD(var_r30, f32 *, 0xB0) = (f32) (M2C_FIELD(var_r30, f32 *, 0xB0) + lbl_8038A80C);
                M2C_FIELD(var_r30, f32 *, 0xB4) = (f32) (M2C_FIELD(var_r30, f32 *, 0xB4) + lbl_8038A7E4);
                M2C_FIELD(var_r30, f32 *, 0xB8) = (f32) (M2C_FIELD(var_r30, f32 *, 0xB8) + lbl_8038A80C);
                temp_f6 = M2C_FIELD(var_r30, f32 *, 0xB8);
                M2C_FIELD(var_r30, f32 *, 0x38) = (f32) (M2C_FIELD(var_r30, f32 *, 0x38) + (M2C_FIELD(var_r30, f32 *, 0xB0) * lbl_80385B08));
                M2C_FIELD(var_r30, f32 *, 0x3C) = (f32) (M2C_FIELD(var_r30, f32 *, 0x3C) + (M2C_FIELD(var_r30, f32 *, 0xB4) * lbl_80385B08));
                M2C_FIELD(var_r30, f32 *, 0x40) = (f32) (M2C_FIELD(var_r30, f32 *, 0x40) + (temp_f6 * lbl_80385B08));
                M2C_FIELD(var_r29, s16 *, 0xEC) = (s16) ((lbl_8038A810 * lbl_80385B08) + (f32) M2C_FIELD(var_r29, s16 *, 0xEC));
                M2C_FIELD(var_r29, s16 *, 0xEE) = (s16) -((lbl_8038A814 * lbl_80385B08) - (f32) M2C_FIELD(var_r29, s16 *, 0xEE));
                M2C_FIELD(var_r29, s16 *, 0xF0) = (s16) ((lbl_8038A818 * lbl_80385B08) + (f32) M2C_FIELD(var_r29, s16 *, 0xF0));
                if ((u32) (var_r24 & 1) == (u32) (lbl_80385AE8 & 1)) {
                    fn_80061EE4(lbl_8038A81C, lbl_8038A818, lbl_8038A814, (f32) lbl_8038A828, lbl_8038A810, temp_f6);
                    if (arg_sp40 >= 0) {
                        if (var_r24 != 4) {
                            fn_80160E14(*(M2C_FIELD(arg0, u8 ***, 0x114) + var_r28), -1U, (u32) &arg_sp30);
                        } else {
                            fn_80160E14(*((u8 *)&lbl_8025FF90 + ((s8) M2C_FIELD(arg0, u8 *, 0x121) * 4)), -1U, (u32) &arg_sp30);
                        }
                        if (lbl_8038A80C != arg_sp3C) {
                            var_f1 = arg_sp3C * M2C_FIELD(arg0, f32 *, 0x118);
                        } else {
                            var_f1 = lbl_8038A7F4;
                        }
                        if (arg_sp44 == 4) {
                            fn_800D335C((u32) &arg_sp20, 0U, 0U, 0x171U, (u32) &arg_sp54, 0U, 0U, 1U, lbl_8038A7F0 * var_f1);
                        } else if (arg_sp44 == 3) {
                            fn_800D335C((u32) &arg_sp18, 0U, 0U, 0x20EU, (u32) &arg_sp54, 0U, 0U, 1U, var_f1);
                        } else {
                            fn_800D335C((u32) &arg_sp10, 0U, 0U, 0x211U, (u32) &arg_sp54, 0U, 0U, 1U, var_f1);
                        }
                        M2C_FIELD(arg0 + temp_r26, M2C_UNK *, 0) = -1;
                        M2C_FIELD(var_r30, f32 *, 0x38) = arg_sp54;
                        M2C_FIELD(var_r30, f32 *, 0x3C) = arg_sp58;
                        M2C_FIELD(var_r30, f32 *, 0x40) = arg_sp5C;
                    }
                    M2C_FIELD(var_r30, f32 *, 0x74) = (f32) M2C_FIELD(var_r30, f32 *, 0x38);
                    M2C_FIELD(var_r30, f32 *, 0x78) = (f32) M2C_FIELD(var_r30, f32 *, 0x3C);
                    M2C_FIELD(var_r30, f32 *, 0x7C) = (f32) M2C_FIELD(var_r30, f32 *, 0x40);
                }
            }
            var_r30 += 0xC;
            var_r29 += 6;
            var_r28 += 4;
            var_r24 += 1;
            goto __attribute__((aligned(16))) loop_22;
        }
        M2C_FIELD(arg0, f32 *, 0x110) = (f32) -((lbl_8038A820 * (M2C_FIELD(arg0, f32 *, 0x10C) * lbl_8038A804)) - lbl_8038A7F4);
        if ((s32) M2C_FIELD(arg0, u32 *, 0x11C) >= 0) {
            M2C_FIELD(arg0, u8 *, 0x120) = (u8) (M2C_FIELD(arg0, u8 *, 0x120) + 1);
            if ((s8) M2C_FIELD(arg0, u8 *, 0x120) > 2) {
                M2C_FIELD(arg0, u8 *, 0x121) = (u8) (M2C_FIELD(arg0, u8 *, 0x121) + 1);
                if ((u32) (s8) M2C_FIELD(arg0, u8 *, 0x121) >= 4U) {
                    M2C_FIELD(arg0, u8 *, 0x121) = 0U;
                }
                M2C_FIELD(arg0, u32 *, 0x11C) = (u32) *((u8 *)&lbl_8025FF90 + ((s8) M2C_FIELD(arg0, u8 *, 0x121) * 4));
                M2C_FIELD(arg0, u8 *, 0x120) = 0U;
            }
        }
    } else {
        fn_8003CFD0((u32) &lbl_802B2900, arg0);
    }
}
