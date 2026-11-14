#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_8022BB20;
__declspec(section ".data") extern M2C_UNK lbl_8022C390;
extern s32 lbl_80385AFC;
extern const f32 lbl_803882D0;
extern const f32 lbl_803882D4;
extern const f32 lbl_80388310;
extern f32 lbl_80388314;

void fn_80080A34(u32 arg0, f32 farg0, f32 farg1, f32 farg2) {
    u8 sp_frame[96] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(s32 *)(sp_frame - 0x10))
#define arg_sp14 (*(s8 *)(sp_frame - 0xC))
#define arg_sp18 (*(u32* *)(sp_frame - 0x8))
#define arg_sp1C (*(s32 *)(sp_frame - 0x4))
#define arg_sp20 (*(u32* *)(sp_frame + 0x0))
#define arg_sp24 (*(s32 *)(sp_frame + 0x4))
#define arg_sp28 (*(u32* *)(sp_frame + 0x8))
#define arg_sp2C (*(s32 *)(sp_frame + 0xC))
#define arg_sp30 (*(u32* *)(sp_frame + 0x10))
#define arg_sp34 (*(s32 *)(sp_frame + 0x14))
#define arg_sp38 (*(u32* *)(sp_frame + 0x18))
#define arg_sp3C (*(s32 *)(sp_frame + 0x1C))
#define arg_sp40 (*(u32* *)(sp_frame + 0x20))
#define arg_sp44 (*(s32 *)(sp_frame + 0x24))
#define arg_sp48 (*(u32* *)(sp_frame + 0x28))
#define arg_sp4C (*(s32 *)(sp_frame + 0x2C))
#define arg_sp50 (*(M2C_UNK *)(sp_frame + 0x30))
#define arg_sp58 (*(M2C_UNK *)(sp_frame + 0x38))
#define arg_sp70 (*(f32 *)(sp_frame + 0x50))
#define arg_sp74 (*(f32 *)(sp_frame + 0x54))
#define arg_sp78 (*(f32 *)(sp_frame + 0x58))
#define arg_sp7C (*(f32 *)(sp_frame + 0x5C))

    f32 temp_f2;
    s32 var_r4;
    s32 var_r5;
    u16 temp_r3_4;
    u32 *temp_r3_2;
    u32 *temp_r3_5;
    u32 *temp_r4_2;
    u32 *temp_r4_3;
    u32 *temp_r5_3;
    u32 var_r0;
    u8 temp_r0;
    u8 temp_r0_2;
    u8 temp_r0_3;
    u8 temp_r3_3;
    u8 var_r4_2;
    u8 var_r5_2;
    u8 *temp_r3;
    u8 *temp_r3_6;
    u8 *temp_r4;
    u8 *temp_r5;
    u8 *temp_r5_2;
    u8 *temp_r6;
    u8 *temp_r6_2;
    u8 *temp_r6_3;
    u8 *temp_r6_4;
    u8 *temp_r7;

    f32 __m2c_bw1;
    temp_r0 = M2C_FIELD(arg0, u8 *, 0x1FF);
    if ((s8) temp_r0 == 2) {
        if ((s8) M2C_FIELD(arg0, u8 *, 0x110) != 0) {
            temp_r0_2 = M2C_FIELD(arg0, u8 *, 0x1FB);
            var_r5 = M2C_FIELD(arg0, u16 *, 0x24E) + lbl_80385AFC;
            if ((s8) temp_r0_2 == 2) {
                var_r5 += lbl_80385AFC;
            } else if ((s8) temp_r0_2 == 4) {
                var_r5 = var_r5 + lbl_80385AFC + lbl_80385AFC;
            }
            if (var_r5 > 0xFFFF) {
                var_r5 = 0xFFFF;
            }
            M2C_FIELD(arg0, u16 *, 0x24E) = (u16) var_r5;
        } else {
            M2C_FIELD(arg0, u16 *, 0x24E) = 0U;
        }
    } else {
        temp_r0_3 = M2C_FIELD(arg0, u8 *, 0x1FE);
        if ((s8) temp_r0_3 != 0xA) {
            if ((s8) temp_r0 != 9) {
                if ((s8) temp_r0_3 != 0x11) {
                    if ((s8) temp_r0 != 4) {
                        M2C_FIELD(arg0, u16 *, 0x24E) = 0U;
                    }
                }
            }
        }
    }
    temp_r6 = M2C_FIELD(arg0, void **, 0x104);
    if (temp_r6 != NULL) {
        if (M2C_FIELD(((u8 *)&lbl_8022BB20 + ((s8) M2C_FIELD(arg0, u8 *, 0x200) * 0x24)), s32 *, 0x20) & 1) {
            if ((u16) M2C_FIELD(arg0, u16 *, 0x24E) >= 0x1900U) {
                __m2c_bw1 = (fn_80013454(farg0, farg1, farg2, ((s32)0), ((s32)0), ((s32)0)));
                fn_80013454((*( f32 *)(void *)&__m2c_bw1), ((s32)0), ((s32)0), ((s32)0), ((s32)0), ((s32)0));
                temp_r3 = M2C_FIELD(arg0, void **, 0x104);
                var_r5_2 = 0;
                temp_r4 = temp_r3 + 0x12C;
                temp_r3_2 = M2C_FIELD(temp_r3, u32 **, 0x12C);
                if (temp_r3_2 != NULL) {
                    if ((u32) *temp_r3_2 == (u32) M2C_FIELD(temp_r4, u32 *, 4)) {
                        var_r5_2 = 1;
                    }
                }
                if (var_r5_2 == 0) {
                    fn_800D335C((u32) &arg_sp50, (u32) temp_r4, arg0, 0x49U, 0U, 0U, 0U, 1U, lbl_803882D0);
                    temp_r6_2 = M2C_FIELD(arg0, void **, 0x104);
                    arg_sp48 = M2C_FIELD(temp_r6_2, u32 **, 0x12C);
                    arg_sp4C = M2C_FIELD(temp_r6_2, u32 *, 0x130);
                    fn_800D2DF8(&arg_sp48, arg0 + 0x40);
                    temp_r6_3 = M2C_FIELD(arg0, void **, 0x104);
                    arg_sp40 = M2C_FIELD(temp_r6_3, u32 **, 0x12C);
                    arg_sp44 = M2C_FIELD(temp_r6_3, u32 *, 0x130);
                    fn_800D2D78(&arg_sp40, (s32) (temp_r6_3 + 0x140));
                    temp_r5 = M2C_FIELD(arg0, void **, 0x104);
                    temp_r4_2 = M2C_FIELD(temp_r5, u32 **, 0x12C);
                    arg_sp38 = temp_r4_2;
                    arg_sp3C = M2C_FIELD(temp_r5, u32 *, 0x130);
                    fn_800D2250(&arg_sp38, (s32) temp_r4_2);
                    temp_r6_4 = M2C_FIELD(arg0, void **, 0x104);
                    arg_sp30 = M2C_FIELD(temp_r6_4, u32 **, 0x12C);
                    arg_sp34 = M2C_FIELD(temp_r6_4, u32 *, 0x130);
                    fn_800D1D54((u32) &arg_sp30, 4U);
                }
                temp_r3_3 = M2C_FIELD(arg0, u8 *, 0xE6);
                if (temp_r3_3 < 4U) {
                    if ((s16) M2C_FIELD(M2C_FIELD(arg0, void **, 0x104), s16 *, 0x134) < 0) {
                        M2C_FIELD(M2C_FIELD(arg0, void **, 0x104), s16 *, 0x134) = fn_80091A44((u32) temp_r3_3, 5U, 0U, 0U, 0U, lbl_803882D0, lbl_803882D4, ((s32)0), ((s32)0));
                    }
                }
                temp_r3_4 = M2C_FIELD(arg0, u16 *, 0x24E);
                if (temp_r3_4 < 0x5E00U) {
                    var_r4 = 0;
                } else if (temp_r3_4 < 0x7000U) {
                    var_r4 = 0;
                } else if (temp_r3_4 < -0x7000U) {
                    var_r4 = 1;
                } else if (temp_r3_4 < -0x5E00U) {
                    var_r4 = 1;
                } else {
                    var_r4 = 2;
                }
                fn_8015EF74(&arg_sp70, (u8 *)&lbl_8022C390 + (var_r4 * 0x10), (u8 *)&lbl_8022C390 + ((var_r4 + 1) * 0x10), ((s32)0));
                arg_sp14 = (s8) (lbl_80388310 * arg_sp70);
                arg_sp14 = (s8) (lbl_80388310 * arg_sp74);
                arg_sp14 = (s8) (lbl_80388310 * arg_sp78);
                arg_sp14 = (s8) (lbl_80388310 * arg_sp7C);
                arg_sp10 = (s32) arg_sp14;
                temp_r7 = M2C_FIELD(arg0, void **, 0x104);
                arg_sp28 = M2C_FIELD(temp_r7, u32 **, 0x12C);
                arg_sp2C = M2C_FIELD(temp_r7, u32 *, 0x130);
                fn_800D1834(&arg_sp28, &arg_sp10, 0xFF);
                temp_f2 = lbl_80388314 * (f32) (M2C_FIELD(arg0, u16 *, 0x24E) - 0x3200);
                if (temp_f2 < lbl_803882D4) {

                } else if (temp_f2 > lbl_803882D0) {

                }
                temp_r5_2 = M2C_FIELD(arg0, void **, 0x104);
                arg_sp20 = M2C_FIELD(temp_r5_2, u32 **, 0x12C);
                arg_sp24 = M2C_FIELD(temp_r5_2, u32 *, 0x130);
                fn_800D27A8(&arg_sp20);
                return;
            }
            goto block_40;
        }
block_40:
        if (temp_r6 != NULL) {
            temp_r3_5 = M2C_FIELD(temp_r6, u32 **, 0x12C);
            var_r4_2 = 0;
            if (temp_r3_5 != NULL) {
                if ((u32) *temp_r3_5 == (u32) M2C_FIELD(temp_r6, u32 *, 0x130)) {
                    var_r4_2 = 1;
                }
            }
            if (var_r4_2 != 0) {
                temp_r5_3 = M2C_FIELD(temp_r6, u32 **, 0x12C);
                arg_sp18 = temp_r5_3;
                arg_sp1C = M2C_FIELD(temp_r6, u32 *, 0x130);
                fn_800D32DC(&arg_sp18, 0, (s32) temp_r5_3, (s32) temp_r6);
                temp_r3_6 = M2C_FIELD(arg0, void **, 0x104);
                M2C_FIELD(temp_r3_6, u32 **, 0x12C) = NULL;
                temp_r4_3 = M2C_FIELD(temp_r3_6, u32 **, 0x12C);
                if (temp_r4_3 != NULL) {
                    var_r0 = *temp_r4_3;
                } else {
                    var_r0 = -1U;
                }
                M2C_FIELD(temp_r3_6, u32 *, 0x130) = var_r0;
            }
            M2C_FIELD(M2C_FIELD(arg0, void **, 0x104), s16 *, 0x134) = fn_80091020((u32) M2C_FIELD(M2C_FIELD(arg0, void **, 0x104), s16 *, 0x134), lbl_803882D4);
        }
    }
}
