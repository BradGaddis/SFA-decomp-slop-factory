#include "types.h"
extern u32 sp;

f32 fn_800D1834(u32 **, s32 *, M2C_UNK, u32 *, s8, s8, f32); /* extern */
f32 fn_80106FBC(f32 *);                             /* extern */
s8 fn_80114918();                                   /* extern */
u32 fn_8011497C();                                  /* extern */
M2C_UNK fn_8015D214(s32);                           /* extern */
M2C_UNK fn_8015EAE8(f32 *, f32 *, void *, void *, f32, f32); /* extern */
__declspec(section ".data") extern M2C_UNK lbl_12_data_420;
__declspec(section ".data") extern s32 lbl_12_rodata_73C;
__declspec(section ".data") extern f32 lbl_12_rodata_74C;
__declspec(section ".data") extern f32 lbl_12_rodata_758;
__declspec(section ".data") extern f32 lbl_12_rodata_75C;
__declspec(section ".data") extern f32 lbl_12_rodata_760;
__declspec(section ".data") extern f32 lbl_12_rodata_764;
__declspec(section ".data") extern f32 lbl_12_rodata_768;
__declspec(section ".data") extern f32 lbl_12_rodata_76C;
__declspec(section ".data") extern f32 lbl_12_rodata_770;
__declspec(section ".data") extern f32 lbl_12_rodata_774;
__declspec(section ".data") extern f32 lbl_12_rodata_778;
__declspec(section ".data") extern f32 lbl_12_rodata_77C;
__declspec(section ".data") extern f32 lbl_12_rodata_780;
__declspec(section ".data") extern f32 lbl_12_rodata_784;
__declspec(section ".data") extern f32 lbl_12_rodata_788;
__declspec(section ".data") extern f32 lbl_12_rodata_78C;
extern M2C_UNK lbl_80223CE8;
extern M2C_UNK lbl_802B2900;
extern f32 lbl_80385B08;

void fn_12_F560(u8 *arg0, void *arg_sp0, s32 arg_sp10, s32 arg_sp14, s8 arg_sp18, s16 arg_sp1C, M2C_UNK arg_sp24, u32 *arg_sp2C, u32 *arg_sp34, u32 *arg_sp3C, u32 *arg_sp44, M2C_UNK arg_sp4C, M2C_UNK arg_sp54, M2C_UNK arg_sp60, M2C_UNK arg_sp6C, f32 arg_sp78, f32 arg_sp7C, f32 arg_sp80, f32 arg_sp90, f32 arg_sp94, f32 arg_sp98, f32 arg_spA0, f32 arg_spA4, f32 arg_spA8, M2C_UNK arg_spB0, f32 arg_spE0, f32 arg_spE4, f32 arg_spE8, s32 arg_sp14C) {
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f1_5;
    f32 temp_f28;
    f32 temp_f29;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f30;
    f32 temp_f31;
    f32 temp_f31_2;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f4_3;
    f32 var_f1;
    f32 var_f2;
    f32 var_f2_2;
    f32 var_f2_3;
    f32 var_f2_4;
    f32 var_f3;
    f32 var_f3_2;
    f32 var_f3_3;
    s32 temp_r0_4;
    s32 var_r28;
    s32 var_r29;
    s8 temp_r3_5;
    s8 temp_r7;
    s8 temp_r8;
    u16 temp_r3;
    u32 *temp_r3_11;
    u32 *temp_r3_8;
    u32 *temp_r4;
    u32 *temp_r6;
    u32 *temp_r6_3;
    u32 temp_r0_3;
    u32 temp_r3_10;
    u32 temp_r3_6;
    u32 temp_r3_9;
    u8 temp_r0;
    u8 temp_r0_2;
    u8 temp_r3_7;
    u8 var_r4;
    u8 var_r4_2;
    void *temp_r3_2;
    void *temp_r3_3;
    void *temp_r3_4;
    void *temp_r5;
    void *temp_r5_2;
    u8 *temp_r6_2;
    u8 *var_r22;
    u8 *var_r23;
    u8 *var_r24;
    u8 *var_r27;

    *(sp + (-0x200 - ((s32) sp & 0xF))) = sp;
    M2C_FIELD(sp, s32 *, 4) = (s32) saved_reg_lr;
    M2C_FIELD(sp, f64 *, -0x10) = (f64) saved_reg_f31;
    M2C_FIELD(sp, f64 *, -0x20) = (f64) saved_reg_f30;
    M2C_FIELD(sp, f64 *, -0x30) = (f64) saved_reg_f29;
    M2C_FIELD(sp, f64 *, -0x40) = (f64) saved_reg_f28;
    temp_r4 = M2C_FIELD(arg0, u32 **, 0x10);
    if (((u32) M2C_FIELD(arg0, u32 *, 0x2E8) != temp_r4) || ((u32) M2C_FIELD(arg0, u32 *, 0x2EC) != (u32) *temp_r4)) {
        fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
        return;
    }
    temp_r3 = M2C_FIELD(arg0, u16 *, 0x100);
    if (temp_r3 & 0x4000) {
        M2C_FIELD(arg0, u16 *, 6) = (u16) (M2C_FIELD(arg0, u16 *, 6) & 0xFFFFFFFD);
    } else if ((temp_r3 & 0x100) && (temp_r3 & 0x1000)) {
        M2C_FIELD(arg0, u16 *, 6) = (u16) (M2C_FIELD(arg0, u16 *, 6) | 2);
    } else {
        M2C_FIELD(arg0, u16 *, 6) = (u16) (M2C_FIELD(arg0, u16 *, 6) & 0xFFFFFFFD);
    }
    var_f1 = fn_80106FBC(&arg_spE0);
    if (!(M2C_FIELD(arg0, u16 *, 0x100) & 0x100) && ((s32) M2C_FIELD(arg0, s32 *, 0x2E4) < arg_sp14C) && ((temp_r0 = M2C_FIELD(arg0, u8 *, 0x200), ((temp_r0 < 2U) != 0)) || (temp_r0 > 4U))) {
        M2C_FIELD(arg0, u16 *, 0x100) = (u16) (M2C_FIELD(arg0, u16 *, 0x100) | 0x4000);
        M2C_FIELD(arg0, u8 *, 0x200) = 6U;
    } else {
        fn_801243BC(arg0 + 0xE8);
        if ((u8) M2C_FIELD(arg0, u8 *, 0x201) == 0) {
            M2C_FIELD(arg0, s32 *, 0x2DC) = (s32) ((lbl_80385B08 * (f32) fn_80015AB8(3U)) + (f32) M2C_FIELD(arg0, s32 *, 0x2DC));
            M2C_FIELD(arg0, s32 *, 0x2E0) = (s32) ((lbl_80385B08 * (f32) fn_80015AB8(3U)) + (f32) M2C_FIELD(arg0, s32 *, 0x2E0));
        }
        temp_f1 = lbl_12_rodata_74C + M2C_BITWISE(f32, fn_8015EFD0((u32) M2C_FIELD(arg0, s32 *, 0x2DC), M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $f1 */)));
        M2C_FIELD(arg0, f32 *, 0x2D4) = (f32) (lbl_12_rodata_760 * temp_f1);
        var_r24 = arg0;
        temp_f31 = lbl_12_rodata_758;
        temp_f29 = lbl_12_rodata_75C;
        var_r23 = arg0;
        temp_f30 = lbl_12_rodata_764;
        var_r22 = (u8 *)&lbl_12_data_420 + 0x10;
        var_r28 = 0;
        M2C_FIELD(arg0, f32 *, 0x2D8) = (f32) (lbl_12_rodata_760 * (lbl_12_rodata_74C + M2C_BITWISE(f32, fn_8015EFD0((u32) M2C_FIELD(arg0, s32 *, 0x2E0), (u32) &lbl_12_rodata_74C, temp_f1))));
        do {
            var_r27 = var_r23;
            var_r29 = 0;
            temp_f28 = temp_f29 * (M2C_FIELD(var_r24, f32 *, 0x2D4) / temp_f30);
loop_18:
            arg_sp1C = 0;
            arg_sp20 = 0;
            arg_sp1C = (s16) (-0x4000 / (s32) (4 - var_r29));
            temp_f1_2 = M2C_BITWISE(f32, fn_8001295C((u32) &arg_spB0, (u32) &arg_sp1C, 2U));
            arg_sp7C = temp_f28;
            arg_sp78 = M2C_FIELD(var_r22, f32 *, 0);
            arg_sp80 = temp_f31;
            fn_800131C4(temp_f1_2, M2C_ERROR(/* Read from unset register $f2 */));
            if (var_r29 != 0) {
                M2C_FIELD(var_r27, f32 *, 0x214) = (f32) (M2C_FIELD(var_r27, f32 *, 0x208) + arg_sp78);
                M2C_FIELD(var_r27, f32 *, 0x218) = (f32) (M2C_FIELD(var_r27, f32 *, 0x20C) + arg_sp7C);
                M2C_FIELD(var_r27, f32 *, 0x21C) = (f32) (M2C_FIELD(var_r27, f32 *, 0x210) + arg_sp80);
            } else {
                M2C_FIELD(var_r27, f32 *, 0x214) = (f32) M2C_FIELD(var_r22, f32 *, 0);
                M2C_FIELD(var_r27, f32 *, 0x218) = (f32) M2C_FIELD(var_r22, f32 *, 4);
                M2C_FIELD(var_r27, f32 *, 0x21C) = (f32) M2C_FIELD(var_r22, f32 *, 8);
            }
            var_r29 += 1;
            var_r27 += 0xC;
            if (var_r29 < 4) {
                goto loop_18;
            }
            var_r28 += 1;
            var_r23 += 0x60;
            var_r22 += 0xC;
            var_r24 += 4;
        } while (var_r28 < 2);
        if ((s32) M2C_FIELD(arg0, u8 *, 0xFE) == 1) {
            if (M2C_FIELD(arg0, u16 *, 0x100) & 0x4000) {
                M2C_FIELD(arg0, u8 *, 0x200) = 6U;
            }
            temp_r0_2 = M2C_FIELD(arg0, u8 *, 0x200);
            switch (temp_r0_2) {
            case 0:
                temp_f31_2 = M2C_BITWISE(f32, fn_8015ECE4(M2C_BITWISE(f32, fn_8015E8A8(M2C_BITWISE(f32, fn_8001DA20(0U, (u32) &arg_sp6C)), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */))), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */)));
                fn_8015E904(arg0 + 0x1F0, &arg_sp6C);
                var_f2 = M2C_FIELD(arg0, f32 *, 0x110);
                temp_f4 = M2C_FIELD(arg0, f32 *, 0x118);
                var_f3 = M2C_FIELD(arg0, f32 *, 0x1F8);
                if (((temp_f4 * var_f3) + ((var_f2 * M2C_FIELD(arg0, f32 *, 0x1F0)) + (M2C_FIELD(arg0, f32 *, 0x114) * M2C_FIELD(arg0, f32 *, 0x1F4)))) < lbl_12_rodata_768) {
                    var_f2 = lbl_80385B08;
                    var_f3 = lbl_12_rodata_76C * M2C_FIELD(arg0, f32 *, 0x1FC);
                    M2C_FIELD(arg0, f32 *, 0x180) = (f32) -((var_f3 * var_f2) - M2C_FIELD(arg0, f32 *, 0x180));
                    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
                    if (M2C_FIELD(arg0, f32 *, 0x180) == lbl_12_rodata_758) {
                        M2C_FIELD(arg0, f32 *, 0x180) = (f32) (M2C_FIELD(arg0, f32 *, 0x1FC) * lbl_80385B08);
                    }
                }
                fn_800315D8((u32) (arg0 + 0x110), (u32) (arg0 + 0x1F0), 0x1AEU, M2C_ERROR(/* Read from unset register $r6 */), lbl_12_rodata_770, var_f2, var_f3, temp_f4, M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */));
                temp_r3_2 = arg0 + 0x110;
                fn_8015E904(temp_r3_2, temp_r3_2);
                M2C_FIELD(arg0, f32 *, 0x11C) = (f32) (M2C_FIELD(arg0, f32 *, 0x11C) + lbl_80385B08);
                M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
                if (M2C_FIELD(arg0, f32 *, 0x11C) == lbl_12_rodata_74C) {
                    M2C_FIELD(arg0, f32 *, 0x11C) = (f32) lbl_12_rodata_758;
                    M2C_FIELD(arg0, f32 *, 0x15C) = arg_spE0;
                    M2C_FIELD(arg0, f32 *, 0x160) = arg_spE4;
                    M2C_FIELD(arg0, f32 *, 0x164) = arg_spE8;
                    M2C_FIELD(arg0, u8 *, 0x200) = 1U;
                } else if (temp_f31_2 < lbl_12_rodata_774) {
                    M2C_FIELD(arg0, f32 *, 0x11C) = (f32) lbl_12_rodata_758;
                    M2C_FIELD(arg0, u8 *, 0x201) = (u8) (M2C_FIELD(arg0, u8 *, 0x201) + 1);
                    M2C_FIELD(arg0, u8 *, 0x200) = 2U;
                }
            default:
block_66:
                if (!(M2C_FIELD(arg0, u16 *, 0x100) & 0x4000)) {
                    if ((u8) M2C_FIELD(arg0, u8 *, 0x200) != 1) {
                        var_f2_2 = M2C_FIELD(arg0, f32 *, 0x1FC);
                        M2C_FIELD(arg0, f32 *, 0x180) = (f32) ((var_f2_2 * lbl_80385B08) + M2C_FIELD(arg0, f32 *, 0x180));
                        temp_f1_3 = M2C_FIELD(arg0, f32 *, 0x1FC);
                        if (M2C_FIELD(arg0, f32 *, 0x180) > temp_f1_3) {
                            M2C_FIELD(arg0, f32 *, 0x180) = temp_f1_3;
                        }
                    } else {
                        var_f2_2 = lbl_80385B08;
                        M2C_FIELD(arg0, f32 *, 0x180) = (f32) -((M2C_FIELD(arg0, f32 *, 0x1FC) * var_f2_2) - M2C_FIELD(arg0, f32 *, 0x180));
                        M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
                        if (M2C_FIELD(arg0, f32 *, 0x180) == lbl_12_rodata_758) {
                            M2C_FIELD(arg0, f32 *, 0x180) = (f32) lbl_12_rodata_758;
                        }
                    }
                    temp_f1_4 = M2C_FIELD(arg0, f32 *, 0x180);
                    if (temp_f1_4 > lbl_12_rodata_758) {
                        fn_8015E8DC(temp_f1_4 * lbl_80385B08, var_f2_2, M2C_ERROR(/* Read from unset register $f3 */));
                        M2C_FIELD(arg0, f32 *, 0x80) = (f32) (M2C_FIELD(arg0, f32 *, 0x80) + arg_sp90);
                        M2C_FIELD(arg0, f32 *, 0x84) = (f32) (M2C_FIELD(arg0, f32 *, 0x84) + arg_sp94);
                        M2C_FIELD(arg0, f32 *, 0x88) = (f32) (M2C_FIELD(arg0, f32 *, 0x88) + arg_sp98);
                    }
                    if (((u8) M2C_FIELD(arg0, u8 *, 0x200) < 5U) && (fn_8011497C() != 0U)) {
                        fn_8015E8DC(lbl_80385B08, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */));
                        M2C_FIELD(arg0, f32 *, 0x80) = (f32) (M2C_FIELD(arg0, f32 *, 0x80) + arg_sp90);
                        M2C_FIELD(arg0, f32 *, 0x84) = (f32) (M2C_FIELD(arg0, f32 *, 0x84) + arg_sp94);
                        M2C_FIELD(arg0, f32 *, 0x88) = (f32) (M2C_FIELD(arg0, f32 *, 0x88) + arg_sp98);
                    }
                }
                goto block_77;
            case 1:
                M2C_FIELD(arg0, f32 *, 0x11C) = (f32) (M2C_FIELD(arg0, f32 *, 0x11C) + lbl_80385B08);
                M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
                if (M2C_FIELD(arg0, f32 *, 0x11C) == lbl_12_rodata_74C) {
                    M2C_FIELD(arg0, f32 *, 0x11C) = (f32) lbl_12_rodata_758;
                    M2C_FIELD(arg0, f32 *, 0x15C) = arg_spE0;
                    M2C_FIELD(arg0, f32 *, 0x160) = arg_spE4;
                    M2C_FIELD(arg0, f32 *, 0x164) = arg_spE8;
                    M2C_FIELD(arg0, u8 *, 0x200) = 0U;
                }
                goto block_66;
            case 2:
                fn_8015ECE4(M2C_BITWISE(f32, fn_8015E8A8(M2C_BITWISE(f32, fn_8001DA20(0U, (u32) &arg_sp60)), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */))), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */));
                fn_8015E904(arg0 + 0x1F0, &arg_sp60);
                var_f2_3 = M2C_FIELD(arg0, f32 *, 0x110);
                temp_f4_2 = M2C_FIELD(arg0, f32 *, 0x118);
                var_f3_2 = M2C_FIELD(arg0, f32 *, 0x1F8);
                if (((temp_f4_2 * var_f3_2) + ((var_f2_3 * M2C_FIELD(arg0, f32 *, 0x1F0)) + (M2C_FIELD(arg0, f32 *, 0x114) * M2C_FIELD(arg0, f32 *, 0x1F4)))) < lbl_12_rodata_768) {
                    var_f2_3 = lbl_80385B08;
                    var_f3_2 = lbl_12_rodata_76C * M2C_FIELD(arg0, f32 *, 0x1FC);
                    M2C_FIELD(arg0, f32 *, 0x180) = (f32) -((var_f3_2 * var_f2_3) - M2C_FIELD(arg0, f32 *, 0x180));
                    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
                    if (M2C_FIELD(arg0, f32 *, 0x180) == lbl_12_rodata_758) {
                        M2C_FIELD(arg0, f32 *, 0x180) = (f32) (M2C_FIELD(arg0, f32 *, 0x1FC) * lbl_80385B08);
                    }
                }
                fn_800315D8((u32) (arg0 + 0x110), (u32) (arg0 + 0x1F0), 0x1AEU, M2C_ERROR(/* Read from unset register $r6 */), lbl_12_rodata_770, var_f2_3, var_f3_2, temp_f4_2, M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */));
                temp_r3_3 = arg0 + 0x110;
                fn_8015E904(temp_r3_3, temp_r3_3);
                M2C_FIELD(arg0, f32 *, 0x11C) = (f32) (M2C_FIELD(arg0, f32 *, 0x11C) + lbl_80385B08);
                M2C_FIELD(arg0, s32 *, 0x2DC) = fn_80031934((u32) M2C_FIELD(arg0, s32 *, 0x2DC), 0x8000U, 0x1AEU, 0x100U);
                M2C_FIELD(arg0, s32 *, 0x2E0) = fn_80031934((u32) M2C_FIELD(arg0, s32 *, 0x2E0), 0x8000U, 0x1AEU, 0x100U);
                M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
                if (M2C_FIELD(arg0, f32 *, 0x11C) == lbl_12_rodata_74C) {
                    M2C_FIELD(arg0, f32 *, 0x11C) = (f32) lbl_12_rodata_758;
                    M2C_FIELD(arg0, u8 *, 0x200) = 3U;
                }
                goto block_66;
            case 3:
                fn_8015ECE4(M2C_BITWISE(f32, fn_8015E8A8(M2C_BITWISE(f32, fn_8001DA20(0U, (u32) &arg_sp54)), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */))), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */));
                fn_8015E904(arg0 + 0x1F0, &arg_sp54);
                var_f2_4 = M2C_FIELD(arg0, f32 *, 0x110);
                temp_f4_3 = M2C_FIELD(arg0, f32 *, 0x118);
                var_f3_3 = M2C_FIELD(arg0, f32 *, 0x1F8);
                if (((temp_f4_3 * var_f3_3) + ((var_f2_4 * M2C_FIELD(arg0, f32 *, 0x1F0)) + (M2C_FIELD(arg0, f32 *, 0x114) * M2C_FIELD(arg0, f32 *, 0x1F4)))) < lbl_12_rodata_768) {
                    var_f2_4 = lbl_80385B08;
                    var_f3_3 = lbl_12_rodata_76C * M2C_FIELD(arg0, f32 *, 0x1FC);
                    M2C_FIELD(arg0, f32 *, 0x180) = (f32) -((var_f3_3 * var_f2_4) - M2C_FIELD(arg0, f32 *, 0x180));
                    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
                    if (M2C_FIELD(arg0, f32 *, 0x180) == lbl_12_rodata_758) {
                        M2C_FIELD(arg0, f32 *, 0x180) = (f32) (M2C_FIELD(arg0, f32 *, 0x1FC) * lbl_80385B08);
                    }
                }
                fn_800315D8((u32) (arg0 + 0x110), (u32) (arg0 + 0x1F0), 0x1AEU, M2C_ERROR(/* Read from unset register $r6 */), lbl_12_rodata_770, var_f2_4, var_f3_3, temp_f4_3, M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */));
                temp_r3_4 = arg0 + 0x110;
                fn_8015E904(temp_r3_4, temp_r3_4);
                M2C_FIELD(arg0, f32 *, 0x11C) = (f32) (M2C_FIELD(arg0, f32 *, 0x11C) + lbl_80385B08);
                M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
                if (M2C_FIELD(arg0, f32 *, 0x11C) == lbl_12_rodata_764) {
                    M2C_FIELD(arg0, f32 *, 0x11C) = (f32) lbl_12_rodata_758;
                    M2C_FIELD(arg0, u8 *, 0x200) = 5U;
                } else if (fn_80124060((u32) arg0, (u32) (arg0 + 0x80), 0x3FU, M2C_FIELD(&lbl_80223CE8, f32 *, 0x1098)) != 0) {
                    temp_r3_5 = fn_80114918();
                    temp_r3_6 = (u32) temp_r3_5 >> 0x1FU;
                    temp_r0_3 = (temp_r3_5 << 0x1E) - temp_r3_6;
                    M2C_FIELD(arg0, u8 *, 0x203) = (u8) (((temp_r0_3 << 2) | (temp_r0_3 >> 0x1EU)) + temp_r3_6);
                    temp_r3_7 = M2C_FIELD(arg0, u8 *, 0x203);
                    if ((s8) temp_r3_7 < 0) {
                        M2C_FIELD(arg0, f32 *, 0x11C) = (f32) lbl_12_rodata_758;
                        M2C_FIELD(arg0, u8 *, 0x200) = 5U;
                    } else {
                        fn_801148EC((u32) (s8) temp_r3_7);
                        M2C_FIELD(arg0, u8 *, 0x200) = 4U;
                        M2C_FIELD(arg0, f32 *, 0x180) = (f32) lbl_12_rodata_758;
                        M2C_FIELD(arg0, f32 *, 0x11C) = (f32) lbl_12_rodata_778;
                        M2C_FIELD(arg0, u32 *, 0x204) = fn_800911D4(0xB5U, (u32) (arg0 + 0x80), 0U, 0U, M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), lbl_12_rodata_74C, lbl_12_rodata_758);
                        var_r4 = 0;
                        temp_r3_8 = M2C_FIELD(arg0, u32 **, 0x20C);
                        if ((temp_r3_8 != NULL) && ((u32) *temp_r3_8 == (u32) M2C_FIELD(arg0, u32 *, 0x210))) {
                            var_r4 = 1;
                        }
                        if (var_r4 == 0) {
                            fn_800D335C((u32) &arg_sp4C, (u32) (arg0 + 0x20C), (u32) arg0, 0xBAU, 0U, 0U, 0U, 1U, lbl_12_rodata_74C);
                            arg_sp44 = M2C_FIELD(arg0, u32 **, 0x20C);
                            arg_sp48 = M2C_FIELD(arg0, u32 *, 0x210);
                            fn_800D2D78(&arg_sp44, (s32) (arg0 + 0x80));
                            arg_sp3C = M2C_FIELD(arg0, u32 **, 0x20C);
                            arg_sp40 = M2C_FIELD(arg0, u32 *, 0x210);
                            fn_800D2250(lbl_12_rodata_764);
                            arg_sp14 = lbl_12_rodata_73C;
                            temp_r6 = M2C_FIELD(arg0, u32 **, 0x20C);
                            arg_sp34 = temp_r6;
                            arg_sp38 = M2C_FIELD(arg0, u32 *, 0x210);
                            fn_800D1834(&arg_sp34, &arg_sp14, 0xFF, temp_r6);
                        }
                    }
                }
                goto block_66;
            case 4:
                fn_8001DA20(0U, (u32) &arg_spA0);
                temp_r3_9 = fn_8001DB04(0U);
                if ((temp_r3_9 != 0) && ((u8) M2C_FIELD(temp_r3_9, u8 *, 4) == 6)) {
                    fn_8015D214(temp_r3_9 + 0x40);
                    temp_r6_2 = (u8 *)&lbl_12_data_420 + 0x28;
                    temp_r0_4 = (s8) M2C_FIELD(arg0, u8 *, 0x203) * 0xC;
                    temp_r5 = temp_r6_2 + temp_r0_4;
                    temp_f2 = *(temp_r6_2 + temp_r0_4);
                    temp_f1_5 = M2C_FIELD(temp_r5, f32 *, 4);
                    arg_spA0 = temp_f2;
                    arg_spA4 = temp_f1_5;
                    arg_spA8 = M2C_FIELD(temp_r5, f32 *, 8);
                    fn_8015EAE8(&arg_spA0, &arg_spA0, temp_r5, temp_r6_2, temp_f1_5, temp_f2);
                    arg_spA0 += M2C_FIELD(temp_r3_9, f32 *, 0x70);
                    arg_spA4 += M2C_FIELD(temp_r3_9, f32 *, 0x74);
                    arg_spA8 += M2C_FIELD(temp_r3_9, f32 *, 0x78);
                }
                fn_800315D8((u32) (arg0 + 0x80), (u32) &arg_spA0, 0x898U, M2C_ERROR(/* Read from unset register $r6 */), lbl_12_rodata_77C, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */));
                if (fn_80123AE4(0U) & 1) {
                    M2C_FIELD(arg0, f32 *, 0x11C) = (f32) lbl_12_rodata_758;
                }
                temp_f2_2 = M2C_FIELD(arg0, f32 *, 0x11C);
                if (temp_f2_2 > lbl_12_rodata_758) {
                    M2C_FIELD(arg0, f32 *, 0x11C) = (f32) (temp_f2_2 - lbl_80385B08);
                    fn_8015EF74((lbl_12_rodata_778 - M2C_FIELD(arg0, f32 *, 0x11C)) * lbl_12_rodata_780, lbl_12_rodata_778, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */));
                    temp_r5_2 = (u8 *)&lbl_12_data_420 + 0x90;
                    temp_r8 = (s8) (lbl_12_rodata_784 * M2C_FIELD(&lbl_12_data_420, f32 *, 0x90));
                    temp_r7 = (s8) (lbl_12_rodata_784 * M2C_FIELD(temp_r5_2, f32 *, 4));
                    arg_sp18 = temp_r8;
                    arg_sp18 = temp_r7;
                    (s16) arg_sp18 = (s8) (lbl_12_rodata_784 * M2C_FIELD(temp_r5_2, f32 *, 8));
                    arg_sp18 = (s8) (lbl_12_rodata_784 * M2C_FIELD(temp_r5_2, f32 *, 0xC));
                    arg_sp10 = (s32) arg_sp18;
                    temp_r6_3 = M2C_FIELD(arg0, u32 **, 0x20C);
                    arg_sp2C = temp_r6_3;
                    arg_sp30 = M2C_FIELD(arg0, u32 *, 0x210);
                    var_f1 = fn_800D1834(&arg_sp2C, &arg_sp10, 0xFF, temp_r6_3, temp_r7, temp_r8, lbl_12_rodata_784);
                } else {
                    M2C_FIELD(arg0, f32 *, 0x11C) = (f32) lbl_12_rodata_758;
                    M2C_FIELD(arg0, u8 *, 0x200) = 5U;
                    fn_80091020(M2C_FIELD(arg0, u32 *, 0x204), lbl_12_rodata_758);
                    M2C_FIELD(arg0, u32 *, 0x204) = -1U;
                    var_f1 = M2C_BITWISE(f32, fn_801148EC((u32) (s8) M2C_FIELD(arg0, u8 *, 0x203)));
                }
                break;
            case 5:
                M2C_FIELD(arg0, f32 *, 0x180) = (f32) -((M2C_FIELD(arg0, f32 *, 0x1FC) * lbl_80385B08) - M2C_FIELD(arg0, f32 *, 0x180));
                M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
                if (M2C_FIELD(arg0, f32 *, 0x180) == lbl_12_rodata_758) {
                    M2C_FIELD(arg0, f32 *, 0x180) = (f32) lbl_12_rodata_758;
                }
                M2C_FIELD(arg0, s16 *, 0x1DC) = (s16) -((lbl_12_rodata_788 * lbl_80385B08) - (f32) M2C_FIELD(arg0, s16 *, 0x1DC));
                M2C_FIELD(arg0, s16 *, 0x1E0) = (s16) ((lbl_12_rodata_78C * lbl_80385B08) + (f32) M2C_FIELD(arg0, s16 *, 0x1E0));
                goto block_66;
            }
        } else {
block_77:
            var_f1 = M2C_BITWISE(f32, fn_80123F20((u32) (arg0 + 0x90), (u32) (arg0 + 0x110)));
        }
    }
    fn_8008C92C((u32) (arg0 + 0x80), (u32) (arg0 + 0x1A0), (u32) (arg0 + 0x1B8), (u32) (arg0 + 0x190), (u32) arg0, 6U, 0U, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */));
    if (M2C_FIELD(arg0, u16 *, 0x100) & 0x4000) {
        temp_r3_10 = M2C_FIELD(arg0, u32 *, 0x204);
        if ((s32) temp_r3_10 >= 0) {
            fn_80091020(temp_r3_10, lbl_12_rodata_758);
            M2C_FIELD(arg0, u32 *, 0x204) = -1U;
        }
        temp_r3_11 = M2C_FIELD(arg0, u32 **, 0x20C);
        var_r4_2 = 0;
        if ((temp_r3_11 != NULL) && ((u32) *temp_r3_11 == (u32) M2C_FIELD(arg0, u32 *, 0x210))) {
            var_r4_2 = 1;
        }
        if (var_r4_2 != 0) {
            fn_800D31D8((u32) (arg0 + 0x20C), 1U, lbl_12_rodata_75C, M2C_ERROR(/* Read from unset register $f2 */));
        }
        if (M2C_FIELD(arg0, u16 *, 0x100) & 0x2000) {
            fn_8009145C(0x38U, (u32) (arg0 + 0x80), 0U, 0U, M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), lbl_12_rodata_74C, lbl_12_rodata_758);
            fn_800D335C((u32) &arg_sp24, 0U, 0U, 0x22FU, (u32) (arg0 + 0x80), 0U, 0U, 1U, lbl_12_rodata_74C);
            M2C_FIELD(arg0, u16 *, 0x100) = (u16) (M2C_FIELD(arg0, u16 *, 0x100) & 0xFFFFDFFF);
            return;
        }
        fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
    }
}
