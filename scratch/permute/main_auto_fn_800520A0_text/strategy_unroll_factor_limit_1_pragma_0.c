#pragma ppc_unroll_factor_limit 1
#include "types.h"
extern u32 sp24;
extern u32 sp20;

u32 fn_80047C18(u32, M2C_UNK, M2C_UNK);             /* extern */
extern f32 lbl_80385B00;
extern f32 lbl_80385B08;
extern const f32 lbl_80387918;
extern f32 lbl_80387934;
extern const f32 lbl_8038793C;
extern f32 lbl_80387944;
extern const f32 lbl_80387948;
extern f32 lbl_80387954;
extern const f32 lbl_8038795C;
extern const f32 lbl_80387960;
extern const f32 lbl_80387964;
extern f32 lbl_80387968;
extern f32 lbl_8038796C;
extern const f32 lbl_80387970;
extern const f32 lbl_80387974;
extern f32 lbl_80387978;
extern const f32 lbl_8038797C;
extern const f32 lbl_80387980;
extern const f32 lbl_80387984;
extern f32 lbl_80387988;
extern f32 lbl_8038798C;
extern f32 lbl_80387990;

u32 fn_800520A0(u32 arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3) {
    M2C_UNK sp70;
    M2C_UNK sp4C;
    M2C_UNK sp28;
    f32 sp1C;
    f32 sp18;
    f32 sp14;
    f32 sp10;
    s16 spC;
    s16 spA;
    s16 sp8;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f0_3;
    f32 temp_f1;
    f32 temp_f1_10;
    f32 temp_f1_11;
    f32 temp_f1_12;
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
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f4;
    f32 var_f0;
    f32 var_f0_2;
    f32 var_f0_3;
    f32 var_f0_4;
    f32 var_f1;
    f32 var_f1_2;
    f32 var_f1_3;
    f32 var_f1_4;
    f32 var_f1_5;
    f32 var_f2;
    f32 var_f3;
    s32 temp_r30;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 temp_ret_3;
    u32 temp_ret_4;
    u32 temp_ret_5;
    u32 var_r3;
    u32 var_r4;
    u32 var_r4_2;
    void *__restrict temp_r6;

    if ((s32) M2C_FIELD(arg0, s32 *, 0x2AC) == 0) {
        M2C_FIELD(arg0, u8 *, 0x10D) = (u8) (M2C_FIELD(arg0, u8 *, 0x10D) | 0x10);
        M2C_FIELD(arg0, f32 *, 0x358) = (f32) M2C_FIELD(arg0, f32 *, 0x110);
        M2C_FIELD(arg0, f32 *, 0x35C) = (f32) lbl_80387918;
        M2C_FIELD(arg0, f32 *, 0x360) = (f32) lbl_80387918;
        M2C_FIELD(arg0, f32 *, 0x36C) = (f32) lbl_80387918;
        M2C_FIELD(arg0, f32 *, 0x368) = (f32) lbl_80387918;
        M2C_FIELD(arg0, f32 *, 0x364) = (f32) lbl_80387918;
        M2C_FIELD(arg0, s16 *, 0x370) = -1;
        M2C_FIELD(arg0, u8 *, 0x372) = 0U;
        M2C_FIELD(arg0, f32 *, 0x378) = (f32) lbl_80387918;
        M2C_FIELD(arg0, f32 *, 0x37C) = (f32) lbl_80387918;
        if ((u8) M2C_FIELD(arg0, u8 *, 0x39A) == 0) {
            fn_8004363C((u32) M2C_FIELD(arg0, u8 *, 0xE6), 3U, 2U, 1U, lbl_8038795C);
        }
        M2C_FIELD(arg0, s32 *, 0x2AC) = (s32) (M2C_FIELD(arg0, s32 *, 0x2AC) + 1);
    }
    if ((s16) M2C_FIELD(arg0, s16 *, 0x370) < 0) {
        M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
        if (M2C_FIELD(arg0, f32 *, 0x360) == lbl_80387970) {
            M2C_FIELD(arg0, s16 *, 0x370) = 0;
            temp_f1 = M2C_FIELD(arg0, f32 *, 0x344);
            if (temp_f1 < lbl_8038793C) {
                *((s32 *) &var_f0) = lbl_80387974;
                temp_f3 = -temp_f1;
                temp_f1_2 = M2C_FIELD(arg0, f32 *, 0x354);
                if ((temp_f1_2 < var_f0) != 0) {

                } else {
                    var_f0 = temp_f1_2;
                }
                M2C_FIELD(arg0, f32 *, 0x374) = (f32) (lbl_8038795C * (lbl_80387978 * (temp_f3 / (temp_f3 + var_f0))));
                M2C_FIELD(arg0, s16 *, 0x370) = 1;
            }
        }
    }
    temp_f2 = M2C_FIELD(arg0, f32 *, 0x360);
    if (temp_f2 < lbl_8038797C) {
        M2C_FIELD(arg0, f32 *, 0x35C) = (f32) (M2C_FIELD(arg0, f32 *, 0x35C) + lbl_80385B08);
        M2C_FIELD(arg0, f32 *, 0x360) = (f32) (M2C_FIELD(arg0, f32 *, 0x35C) / lbl_80387960);
    } else {
        M2C_FIELD(arg0, f32 *, 0x360) = (f32) (temp_f2 + ((lbl_80387980 - temp_f2) / lbl_80387954));
    }
    temp_f1_3 = M2C_FIELD(arg0, f32 *, 0x360);
    var_f0_2 = lbl_80387934;
    if (temp_f1_3 > var_f0_2) {

    } else {
        var_f0_2 = temp_f1_3;
    }
    M2C_FIELD(arg0, f32 *, 0x360) = var_f0_2;
    temp_f3_2 = M2C_FIELD(arg0, f32 *, 0x360);
    temp_r30 = (s32) (lbl_8038796C * temp_f3_2);
    if ((u8) M2C_FIELD(arg0, u8 *, 0x372) != 0) {
        temp_ret = fn_8003C180(1U, M2C_FIELD(arg0, f32 *, 0x378), lbl_80387918, temp_f3_2);
        var_f1 = M2C_BITWISE(f32, temp_ret);
        var_r4 = (u32) (u64) temp_ret;
        M2C_FIELD(arg0, f32 *, 0x368) = var_f1;
    } else {
        temp_ret_2 = fn_8015EFD0((u32) temp_r30, M2C_ERROR(/* Read from unset register $r4 */), temp_f1_3);
        var_r4 = (u32) (u64) temp_ret_2;
        var_f1 = lbl_80387934 - M2C_BITWISE(f32, temp_ret_2);
        temp_f0 = lbl_80387978 * var_f1;
        M2C_FIELD(arg0, f32 *, 0x378) = temp_f0;
        M2C_FIELD(arg0, f32 *, 0x368) = temp_f0;
    }
    temp_ret_3 = fn_8015F068((u32) temp_r30, var_r4, var_f1);
    var_r4_2 = (u32) (u64) temp_ret_3;
    M2C_FIELD(arg0, f32 *, 0x36C) = (f32) (lbl_80387984 * -M2C_BITWISE(f32, temp_ret_3));
    temp_f1_4 = M2C_FIELD(arg0, f32 *, 0x360);
    if ((temp_f1_4 < lbl_80387988) || (temp_f1_4 > lbl_8038798C)) {
        temp_ret_4 = fn_8015EFD0((u32) temp_r30, var_r4_2, temp_f1_4);
        temp_f1_5 = M2C_BITWISE(f32, temp_ret_4);
        var_r4_2 = (u32) (u64) temp_ret_4;
        M2C_FIELD(arg0, f32 *, 0x110) = (f32) (M2C_FIELD(arg0, f32 *, 0x358) * temp_f1_5);
    } else {
        M2C_FIELD(arg0, f32 *, 0x110) = (f32) lbl_80387918;
    }
    temp_f0_2 = M2C_FIELD(arg0, f32 *, 0x360);
    if (temp_f0_2 > lbl_80387948) {
        temp_ret_5 = fn_8003C180(1U, lbl_80387944, lbl_80387934, (temp_f0_2 - lbl_80387948) / lbl_80387948);
        var_f1_2 = M2C_BITWISE(f32, temp_ret_5);
        var_r4_2 = (u32) (u64) temp_ret_5;
    } else {
        var_f1_2 = lbl_80387944;
    }
    temp_f4 = lbl_80387964 * M2C_BITWISE(f32, fn_80054C98(arg0, var_r4_2, M2C_ERROR(/* Read from unset register $r5 */), M2C_FIELD(arg0, f32 *, 0x134) * var_f1_2, lbl_80387918, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */))) * lbl_80385B00;
    var_f2 = lbl_80387990 * M2C_FIELD(arg0, f32 *, 0x13C) * lbl_80385B00;
    if (temp_f4 < lbl_80387918) {
        var_f1_3 = -temp_f4;
    } else {
        var_f1_3 = temp_f4;
    }
    if (var_f2 < lbl_80387918) {
        var_f0_3 = -var_f2;
    } else {
        var_f0_3 = var_f2;
    }
    if (var_f0_3 < var_f1_3) {
        var_f2 = temp_f4;
    }
    M2C_FIELD(arg0, f32 *, 0x2E0) = (f32) (M2C_FIELD(arg0, f32 *, 0x2E0) + var_f2);
    var_f1_4 = M2C_FIELD(arg0, f32 *, 0x13C);
    if (var_f1_4 < lbl_80387918) {
        var_f1_4 = -var_f1_4;
    }
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if (var_f1_4 == lbl_80387968) {
        temp_f1_6 = M2C_FIELD(arg0, f32 *, 0x2E0);
        M2C_FIELD(arg0, f32 *, 0x2E0) = (f32) -((lbl_80387968 * (lbl_80385B00 * temp_f1_6)) - temp_f1_6);
    } else {
        temp_f1_7 = M2C_FIELD(arg0, f32 *, 0x2E0);
        M2C_FIELD(arg0, f32 *, 0x2E0) = (f32) -((lbl_80387968 * (lbl_80385B00 * temp_f1_7)) - temp_f1_7);
    }
    var_f1_5 = M2C_FIELD(arg0, f32 *, 0x13C);
    if (var_f1_5 < lbl_80387918) {
        var_f1_5 = -var_f1_5;
    }
    M2C_FIELD(arg0, f32 *, 0x2E4) = var_f1_5;
    var_f0_4 = lbl_80387934;
    temp_f1_8 = M2C_FIELD(arg0, f32 *, 0x2E4);
    if (temp_f1_8 > var_f0_4) {

    } else {
        var_f0_4 = temp_f1_8;
    }
    M2C_FIELD(arg0, f32 *, 0x2E4) = var_f0_4;
    fn_8004A6E8(arg0, -1U, temp_f1_8, lbl_80387968);
    var_f3 = lbl_80387918;
    M2C_FIELD(arg0, f32 *, 0x380) = (f32) -((lbl_80387948 * lbl_80385B00) - M2C_FIELD(arg0, f32 *, 0x380));
    temp_f0_3 = M2C_FIELD(arg0, f32 *, 0x380);
    if (var_f3 > temp_f0_3) {

    } else {
        var_f3 = temp_f0_3;
    }
    M2C_FIELD(arg0, f32 *, 0x380) = var_f3;
    fn_80053628(arg0, lbl_80385B00, lbl_80387948, var_f3, M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */));
    temp_r6 = M2C_FIELD(arg0, void **, 0x2B0);
    sp8 = (s16) M2C_FIELD(temp_r6, s32 *, 0x20);
    spA = (s16) M2C_FIELD(temp_r6, s32 *, 0x24);
    spC = (s16) M2C_FIELD(temp_r6, s32 *, 0x28);
    temp_f1_9 = M2C_BITWISE(f32, fn_8001295C((u32) &sp28, (u32) &sp8, 4U));
    if ((s32) M2C_FIELD(arg0, s32 *, 0x34) == 1) {
        sp10 = M2C_FIELD(arg0, f32 *, 0x2B4) + M2C_FIELD(arg0, f32 *, 0x364);
        sp14 = M2C_FIELD(arg0, f32 *, 0x2B8) + M2C_FIELD(arg0, f32 *, 0x368);
        temp_f1_10 = M2C_FIELD(arg0, f32 *, 0x2BC);
        sp18 = temp_f1_10 + M2C_FIELD(arg0, f32 *, 0x36C);
        fn_800131C4(temp_f1_10, M2C_ERROR(/* Read from unset register $f2 */));
        sp8 = (s16) (lbl_8038796C * (M2C_FIELD(arg0, f32 *, 0x2D8) - M2C_FIELD(arg0, f32 *, 0x360)));
    } else {
        fn_800131C4(temp_f1_9, M2C_ERROR(/* Read from unset register $f2 */));
        sp8 = (s16) (lbl_8038796C * M2C_FIELD(arg0, f32 *, 0x2D8));
    }
    spA = 0x8000 - (s32) (lbl_8038796C * M2C_FIELD(arg0, f32 *, 0x2DC));
    spC = (s16) (lbl_8038796C * M2C_FIELD(arg0, f32 *, 0x2E0));
    M2C_FIELD(arg0, f32 *, 0x80) = (f32) (M2C_FIELD(M2C_FIELD(arg0, void **, 0x2B0), f32 *, 0) + sp1C);
    M2C_FIELD(arg0, f32 *, 0x84) = (f32) (M2C_FIELD(M2C_FIELD(arg0, void **, 0x2B0), f32 *, 4) + sp20);
    M2C_FIELD(arg0, f32 *, 0x88) = (f32) (M2C_FIELD(M2C_FIELD(arg0, void **, 0x2B0), f32 *, 8) + sp24);
    fn_8001295C((u32) &sp4C, (u32) &sp8, 4U);
    fn_80013228(&sp70, &sp4C, &sp28);
    temp_f1_11 = M2C_BITWISE(f32, fn_80011F78((u32) &sp70, (u32) &sp8, M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */)));
    M2C_FIELD(arg0, s32 *, 0x90) = (s32) sp8;
    M2C_FIELD(arg0, s32 *, 0x94) = (s32) spA;
    M2C_FIELD(arg0, s32 *, 0x98) = (s32) spC;
    sp10 = M2C_FIELD(arg0, f32 *, 0x2B4);
    sp14 = M2C_FIELD(arg0, f32 *, 0x2B8);
    sp18 = M2C_FIELD(arg0, f32 *, 0x2BC);
    fn_800131C4(temp_f1_11, M2C_ERROR(/* Read from unset register $f2 */));
    M2C_FIELD(arg0, f32 *, 0x348) = (f32) (M2C_FIELD(M2C_FIELD(arg0, void **, 0x2B0), f32 *, 0) + sp1C);
    M2C_FIELD(arg0, f32 *, 0x34C) = (f32) (M2C_FIELD(M2C_FIELD(arg0, void **, 0x2B0), f32 *, 4) + sp20);
    temp_f2_2 = M2C_FIELD(M2C_FIELD(arg0, void **, 0x2B0), f32 *, 8);
    M2C_FIELD(arg0, f32 *, 0x350) = (f32) (temp_f2_2 + sp24);
    temp_f1_12 = sp14;
    sp14 = temp_f1_12 + lbl_8038793C;
    fn_800131C4(temp_f1_12, temp_f2_2);
    M2C_FIELD(arg0, f32 *, 0x338) = (f32) (M2C_FIELD(M2C_FIELD(arg0, void **, 0x2B0), f32 *, 0) + sp1C);
    M2C_FIELD(arg0, f32 *, 0x33C) = (f32) (M2C_FIELD(M2C_FIELD(arg0, void **, 0x2B0), f32 *, 4) + sp20);
    M2C_FIELD(arg0, f32 *, 0x340) = (f32) (M2C_FIELD(M2C_FIELD(arg0, void **, 0x2B0), f32 *, 8) + sp24);
    var_r3 = fn_80046ABC(arg0, M2C_BITWISE(f32, fn_80052F80(arg0)), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */));
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if (M2C_FIELD(arg0, f32 *, 0x360) == lbl_80387934) {
        if ((u8) M2C_FIELD(arg0, u8 *, 0x39A) == 0) {
            fn_8004363C((u32) M2C_FIELD(arg0, u8 *, 0xE6), 1U, 1U, 1U, lbl_8038795C);
        }
        M2C_FIELD(arg0, f32 *, 0x360) = (f32) lbl_80387918;
        M2C_FIELD(arg0, u8 *, 0x10D) = (u8) (M2C_FIELD(arg0, u8 *, 0x10D) & ~0x10);
        var_r3 = fn_80047C18(arg0, 0, 0);
    }
    return var_r3;
}
