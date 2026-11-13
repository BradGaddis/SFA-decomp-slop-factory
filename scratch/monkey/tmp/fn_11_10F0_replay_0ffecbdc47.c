#include "types.h"

__declspec(section ".data") extern f32 lbl_11_rodata_350;
__declspec(section ".data") extern f32 lbl_11_rodata_354;
__declspec(section ".data") extern f32 lbl_11_rodata_358;
__declspec(section ".data") extern f32 lbl_11_rodata_35C;
__declspec(section ".data") extern f32 lbl_11_rodata_360;
__declspec(section ".data") extern f32 lbl_11_rodata_364;
__declspec(section ".data") extern f32 lbl_11_rodata_368;
__declspec(section ".data") extern f32 lbl_11_rodata_36C;
extern M2C_UNK lbl_802B2900;
extern f32 lbl_80385AF8;
extern f32 lbl_80385B08;

void fn_11_10F0(u8 *arg0, void *arg_sp0, M2C_UNK arg_sp10, f32 arg_sp20, f32 arg_sp24, f32 arg_sp28, f32 arg_sp30, f32 arg_sp34, f32 arg_sp38) {
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f1_5;
    f32 temp_f1_6;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f3;
    f32 temp_ret;
    s32 temp_r3_2;
    u32 *var_r30;
    u32 var_r4;
    void *temp_r3;

extern u8 sp[];
    u32 saved_reg_lr;
    u32 saved_reg_f31;
    u32 saved_reg_r31;
    u32 saved_reg_r30;
    M2C_FIELD(sp + (-0x70 - ((s32) sp & 0xF)), M2C_UNK *, 0) = (int) (sp);
    M2C_FIELD(sp, s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(sp, f64 *, -0x10) = (f64) saved_reg_f31;
    M2C_FIELD(sp, s32 *, -0x14) = (s32) saved_reg_r31;
    M2C_FIELD(sp, s32 *, -0x18) = (s32) saved_reg_r30;
    var_r30 = M2C_FIELD(arg0, u32 **, 0x100);
    if ((var_r30 != NULL) && ((u32) *var_r30 == (u32) M2C_FIELD(arg0, u32 *, 0x104))) {

    } else {
        var_r30 = NULL;
    }
    if ((var_r30 != NULL) && (M2C_FIELD(var_r30, u8 *, 5) & 2)) {
        fn_8015E8A8(arg0 + 0x120, var_r30 + 0x70, arg0 + 0x110);
        M2C_FIELD(arg0, f32 *, 0x110) = (f32) M2C_FIELD(var_r30, f32 *, 0x70);
        M2C_FIELD(arg0, f32 *, 0x114) = (f32) M2C_FIELD(var_r30, f32 *, 0x74);
        M2C_FIELD(arg0, f32 *, 0x118) = (f32) M2C_FIELD(var_r30, f32 *, 0x78);
        M2C_FIELD(arg0, f32 *, 0x120) = (f32) (M2C_FIELD(arg0, f32 *, 0x120) * lbl_80385AF8);
        M2C_FIELD(arg0, f32 *, 0x124) = (f32) (M2C_FIELD(arg0, f32 *, 0x124) * lbl_80385AF8);
        temp_f1 = M2C_FIELD(arg0, f32 *, 0x128);
        M2C_FIELD(arg0, f32 *, 0x128) = (f32) (temp_f1 * lbl_80385AF8);
        fn_8015ECE4(temp_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */));
        fn_8015E8A8(&arg_sp30, var_r30 + 0x70, arg0 + 0x140);
        temp_f2 = arg_sp34;
        temp_f1_2 = arg_sp38;
        arg_sp30 += M2C_FIELD(arg0, f32 *, 0x1D0);
        arg_sp34 = temp_f2 + M2C_FIELD(arg0, f32 *, 0x1D4);
        arg_sp38 = temp_f1_2 + M2C_FIELD(arg0, f32 *, 0x1D8);
        temp_f1_3 = M2C_BITWISE(f32, fn_80020510(temp_f1_2, temp_f2));
        M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
        if (temp_f1_3 == lbl_11_rodata_350) {
            if (arg_sp34 > lbl_11_rodata_354) {
                arg_sp34 = lbl_11_rodata_354;
            }
            fn_8015E8A8(&arg_sp20, &arg_sp30, arg0 + 0x150);
            temp_f1_4 = M2C_BITWISE(f32, fn_8015ECE4(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */)));
            if (temp_f1_4 < lbl_11_rodata_358) {
                M2C_FIELD(arg0, f32 *, 0x150) = arg_sp30;
                M2C_FIELD(arg0, f32 *, 0x154) = arg_sp34;
                M2C_FIELD(arg0, f32 *, 0x158) = arg_sp38;
            } else {
                temp_r3 = arg0 + 0x150;
                temp_f3 = M2C_FIELD(arg0, f32 *, 0x130) / temp_f1_4;
                temp_f2_2 = arg_sp20 * temp_f3;
                arg_sp20 = temp_f2_2;
                arg_sp24 *= temp_f3;
                arg_sp28 *= temp_f3;
                M2C_FIELD(arg0, f32 *, 0x150) = (f32) (M2C_FIELD(arg0, f32 *, 0x150) + temp_f2_2);
                M2C_FIELD(arg0, f32 *, 0x154) = (f32) (M2C_FIELD(arg0, f32 *, 0x154) + arg_sp24);
                M2C_FIELD(arg0, f32 *, 0x158) = (f32) (M2C_FIELD(arg0, f32 *, 0x158) + arg_sp28);
                fn_8015E904(temp_r3, temp_r3);
            }
            temp_ret = fn_8015ECBC(arg0 + 0x150, arg0 + 0x120);
            var_r4 = (u32) M2C_BITWISE(u64, temp_ret);
            M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
            if (temp_ret == lbl_11_rodata_35C) {
                temp_f1_5 = M2C_FIELD(arg0, f32 *, 0x1C0);
                if (temp_f1_5 > lbl_11_rodata_360) {
                    if (temp_f1_3 < lbl_11_rodata_364) {
                        M2C_FIELD(arg0, f32 *, 0x1C0) = (f32) (temp_f1_5 - lbl_80385B08);
                        M2C_FIELD(arg0, s16 *, 0x1DC) = 1;
                    } else {
                        M2C_FIELD(arg0, f32 *, 0x1C0) = (f32) lbl_11_rodata_368;
                    }
                }
            } else {
                var_r4 = (u32) &lbl_11_rodata_368;
                M2C_FIELD(arg0, f32 *, 0x1C0) = (f32) *(u32) &lbl_11_rodata_368;
            }
            if (((s16) M2C_FIELD(arg0, s16 *, 0x1DC) != 0) && (temp_f1_3 > lbl_11_rodata_36C)) {
                M2C_FIELD(arg0, f32 *, 0x160) = (f32) lbl_11_rodata_360;
            }
            M2C_FIELD(arg0, f32 *, 0x15C) = fn_800317AC((s32) M2C_FIELD(arg0, f32 *, 0x1C8), (s32) var_r4, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */));
        }
    }
    temp_r3_2 = fn_8002731C((u32) (arg0 + 0x140), 0U);
    if (temp_r3_2 != 1) {
        if ((temp_r3_2 >= 1) && (temp_r3_2 < 4)) {
            goto block_27;
        }
    } else {
        fn_800D335C((u32) &arg_sp10, 0U, 0U, 0x18U, (u32) (arg0 + 0x80), 0U, 0U, 1U, lbl_11_rodata_350);
block_27:
        M2C_FIELD(arg0, u16 *, 0xE2) = 1U;
        M2C_FIELD(arg0, s16 *, 0xDE) = 0;
    }
    if ((u16) M2C_FIELD(arg0, u16 *, 0xE2) != 0) {
        if ((s16) M2C_FIELD(arg0, s16 *, 0xDE) <= 0) {
            fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
            return;
        }
        M2C_FIELD(arg0, u16 *, 0xE2) = 0U;
        goto block_32;
    }
block_32:
    fn_8001FDE0(arg0);
    temp_f1_6 = M2C_BITWISE(f32, fn_800FE83C(0, 2, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */)));
    M2C_FIELD(arg0, f32 *, 0x80) = (f32) M2C_FIELD(arg0, f32 *, 0x140);
    M2C_FIELD(arg0, f32 *, 0x84) = (f32) M2C_FIELD(arg0, f32 *, 0x144);
    M2C_FIELD(arg0, f32 *, 0x88) = (f32) M2C_FIELD(arg0, f32 *, 0x148);
    fn_800319F0((u32) (arg0 + 0x90), (u32) (arg0 + 0x94), (u32) (arg0 + 0x150), temp_f1_6, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */));
}
