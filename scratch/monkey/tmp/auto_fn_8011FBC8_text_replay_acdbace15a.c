#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_802A2B60;
extern u32 lbl_80385AE8;
extern f32 lbl_80385B08;
extern const f32 lbl_8038A6D8;
extern const f32 lbl_8038A720;
extern f32 lbl_8038A740;
extern f32 lbl_8038A758;
extern const f32 lbl_8038A774;
extern const f32 lbl_8038A7A8;
extern const f32 lbl_8038A7AC;
extern const f32 lbl_8038A7B0;
extern f32 lbl_8038A7B4;

u32 fn_8011FBC8(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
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

    M2C_UNK *var_r3;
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
    s32 var_r3_2;
    s32 var_r3_3;
    s32 var_r3_4;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 temp_ret_3;
    u32 temp_ret_4;
    u32 temp_ret_5;
    u32 temp_ret_6;
    u32 temp_ret_7;
    u32 temp_ret_8;
    u32 var_r0;
    u32 var_r0_3;
    u32 var_r0_5;
    u32 var_r0_6;
    u8 temp_r0;
    u8 var_r0_2;
    u8 var_r0_4;
    u8 *temp_r31;
    u8 *temp_r3;

    temp_r30 = arg2 * 0x14;
    temp_r31 = arg0 + temp_r30;
    temp_r0 = M2C_FIELD(temp_r31, u8 *, 0xE0);
    arg_sp10 = lbl_80385AE8 % M2C_FIELD(&lbl_802A2B60, u8 *, 0x153);
    __typeof__(fn_8015ECE4(temp_f1, temp_f2, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */))) __m2c_bw1;
    __typeof__(fn_8015ECE4(temp_f1_3, temp_f2_2, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */))) __m2c_bw2;
    __typeof__(fn_8015ECE4(temp_f1_4, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */))) __m2c_bw3;
    __typeof__(fn_8015ECE4(temp_f1_4, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */))) __m2c_bw4;
    __typeof__(fn_8015ECE4(temp_f1_5, temp_f2_3, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */))) __m2c_bw5;
    __typeof__(fn_8015ECE4(temp_f1_7, temp_f2_4, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */))) __m2c_bw6;
    __typeof__(fn_8015ECE4(temp_f1_9, temp_f2_5, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */))) __m2c_bw7;
    if ((u32) (s8) temp_r0 > 7U) {
        goto block_2;
    }
    var_r3 = &jumptable_8025FF6C;
    switch ((s8) temp_r0);                          /* jump table: jumptable_8025FF6C */
case 0:
block_2:
    fn_8001DA20(arg_sp10, (u32) &arg_sp38);
    var_r3 = fn_8006F1A8(&arg_sp38);
    if (var_r3 == NULL) {
        goto block_8;
    }
    arg_sp38 = M2C_FIELD(arg1, f32 *, 0x80) - arg_sp38;
    temp_f2 = M2C_FIELD(arg1, f32 *, 0x84);
    arg_sp3C = temp_f2 - arg_sp3C;
    temp_f1 = M2C_FIELD(arg1, f32 *, 0x88);
    arg_sp40 = temp_f1 - arg_sp40;
    __m2c_bw1 = (fn_8015ECE4(temp_f1, temp_f2, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */)));
    temp_f1_2 = (*( f32 *)(void *)&__m2c_bw1);
    if (!(temp_f1_2 < lbl_8038A6D8)) {
        goto block_5;
    }
    temp_ret = fn_8015ECE4(temp_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */));
    var_r3 = temp_ret;
    var_f1 = -(*( f32 *)(void *)&(temp_ret));
    goto block_6;
block_5:
    temp_ret_2 = fn_8015ECE4(temp_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */));
    var_f1 = (*( f32 *)(void *)&(temp_ret_2));
    var_r3 = temp_ret_2;
block_6:
    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
    if (var_f1 != lbl_8038A774) {
        goto block_8;
    }
    var_r0 = 1U;
    goto block_9;
block_8:
    var_r0 = 0U;
block_9:
    if (var_r0 == 0U) {
        goto block_62;
    }
    var_r0_2 = 1;
    if ((s32) arg3 == 0) {
        goto block_12;
    }
    var_r0_2 = 3;
block_12:
    M2C_FIELD(temp_r31, u8 *, 0xE0) = var_r0_2;
    return (u32) var_r3;
case 1:
    M2C_FIELD(temp_r31, f32 *, 0xD0) = (f32) ((lbl_8038A758 * lbl_80385B08) + M2C_FIELD(temp_r31, f32 *, 0xD0));
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if (M2C_FIELD(temp_r31, f32 *, 0xD0) != lbl_8038A7A8) {
        goto block_62;
    }
    M2C_FIELD(temp_r31, f32 *, 0xD0) = (f32) lbl_8038A7A8;
    M2C_FIELD(temp_r31, u8 *, 0xE0) = 2U;
    return (u32) &jumptable_8025FF6C;
case 2:
    M2C_FIELD(temp_r31, f32 *, 0xD4) = (f32) ((lbl_8038A758 * lbl_80385B08) + M2C_FIELD(temp_r31, f32 *, 0xD4));
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if (M2C_FIELD(temp_r31, f32 *, 0xD4) != lbl_8038A7AC) {
        goto block_62;
    }
    M2C_FIELD(temp_r31, f32 *, 0xD4) = (f32) lbl_8038A7AC;
    M2C_FIELD(temp_r31, u8 *, 0xE0) = 3U;
    return (u32) &jumptable_8025FF6C;
case 3:
    M2C_FIELD(temp_r31, f32 *, 0xD8) = (f32) ((lbl_8038A7B0 * lbl_80385B08) + M2C_FIELD(temp_r31, f32 *, 0xD8));
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if (M2C_FIELD(temp_r31, f32 *, 0xD8) != lbl_8038A740) {
        goto block_62;
    }
    M2C_FIELD(temp_r31, f32 *, 0xD8) = (f32) lbl_8038A740;
    M2C_FIELD(temp_r31, u8 *, 0xE0) = 4U;
    M2C_FIELD(temp_r31, f32 *, 0xDC) = (f32) lbl_8038A6D8;
    return (u32) &jumptable_8025FF6C;
case 4:
    fn_8001DA20(arg_sp10, (u32) &arg_sp50);
    if (fn_8006F1A8(&arg_sp50) != 0) {
        goto block_25;
    }
    arg_sp50 = M2C_FIELD(arg1, f32 *, 0x80) - arg_sp50;
    temp_f2_2 = M2C_FIELD(arg1, f32 *, 0x84);
    arg_sp54 = temp_f2_2 - arg_sp54;
    temp_f1_3 = M2C_FIELD(arg1, f32 *, 0x88);
    arg_sp58 = temp_f1_3 - arg_sp58;
    __m2c_bw2 = (fn_8015ECE4(temp_f1_3, temp_f2_2, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */)));
    temp_f1_4 = (*( f32 *)(void *)&__m2c_bw2);
    if (!(temp_f1_4 < lbl_8038A6D8)) {
        goto block_22;
    }
    __m2c_bw3 = (fn_8015ECE4(temp_f1_4, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */)));
    var_f1_2 = -(*( f32 *)(void *)&__m2c_bw3);
    goto block_23;
block_22:
    __m2c_bw4 = (fn_8015ECE4(temp_f1_4, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */)));
    var_f1_2 = (*( f32 *)(void *)&__m2c_bw4);
block_23:
    if (!(var_f1_2 > lbl_8038A774)) {
        goto block_25;
    }
    temp_r3 = arg0 + temp_r30;
    M2C_FIELD(temp_r3, f32 *, 0xDC) = (f32) (M2C_FIELD(temp_r3, f32 *, 0xDC) + lbl_80385B08);
block_25:
    var_r3 = arg0 + temp_r30;
    if (!(M2C_FIELD(var_r3, f32 *, 0xDC) > lbl_8038A720)) {
        goto block_62;
    }
    M2C_FIELD(temp_r31, u8 *, 0xE0) = 5U;
    return (u32) var_r3;
case 5:
    fn_8001DA20(arg_sp10, (u32) &arg_sp2C);
    var_r3_2 = fn_8006F1A8(&arg_sp2C);
    if (var_r3_2 == 0) {
        goto block_33;
    }
    arg_sp2C = M2C_FIELD(arg1, f32 *, 0x80) - arg_sp2C;
    temp_f2_3 = M2C_FIELD(arg1, f32 *, 0x84);
    arg_sp30 = temp_f2_3 - arg_sp30;
    temp_f1_5 = M2C_FIELD(arg1, f32 *, 0x88);
    arg_sp34 = temp_f1_5 - arg_sp34;
    __m2c_bw5 = (fn_8015ECE4(temp_f1_5, temp_f2_3, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */)));
    temp_f1_6 = (*( f32 *)(void *)&__m2c_bw5);
    if (!(temp_f1_6 < lbl_8038A6D8)) {
        goto block_30;
    }
    temp_ret_3 = fn_8015ECE4(temp_f1_6, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */));
    var_r3_2 = temp_ret_3;
    var_f1_3 = -(*( f32 *)(void *)&(temp_ret_3));
    goto block_31;
block_30:
    temp_ret_4 = fn_8015ECE4(temp_f1_6, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */));
    var_f1_3 = (*( f32 *)(void *)&(temp_ret_4));
    var_r3_2 = temp_ret_4;
block_31:
    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
    if (var_f1_3 != lbl_8038A774) {
        goto block_33;
    }
    var_r0_3 = 1U;
    goto block_34;
block_33:
    var_r0_3 = 0U;
block_34:
    if (var_r0_3 == 0U) {
        goto block_36;
    }
    M2C_FIELD(temp_r31, u8 *, 0xE0) = 3U;
    return (u32) var_r3_2;
block_36:
    var_r3 = arg0 + temp_r30;
    M2C_FIELD(var_r3, f32 *, 0xD8) = (f32) -((lbl_8038A7B4 * lbl_80385B08) - M2C_FIELD(var_r3, f32 *, 0xD8));
    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
    if (M2C_FIELD(var_r3, f32 *, 0xD8) != lbl_8038A6D8) {
        goto block_62;
    }
    M2C_FIELD(var_r3, f32 *, 0xD8) = (f32) lbl_8038A6D8;
    var_r0_4 = 6;
    if ((s32) arg3 == 0) {
        goto block_39;
    }
    var_r0_4 = 0;
block_39:
    M2C_FIELD(temp_r31, u8 *, 0xE0) = var_r0_4;
    return (u32) var_r3;
case 6:
    fn_8001DA20(arg_sp10, (u32) &arg_sp20);
    var_r3_3 = fn_8006F1A8(&arg_sp20);
    if (var_r3_3 == 0) {
        goto block_46;
    }
    arg_sp20 = M2C_FIELD(arg1, f32 *, 0x80) - arg_sp20;
    temp_f2_4 = M2C_FIELD(arg1, f32 *, 0x84);
    arg_sp24 = temp_f2_4 - arg_sp24;
    temp_f1_7 = M2C_FIELD(arg1, f32 *, 0x88);
    arg_sp28 = temp_f1_7 - arg_sp28;
    __m2c_bw6 = (fn_8015ECE4(temp_f1_7, temp_f2_4, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */)));
    temp_f1_8 = (*( f32 *)(void *)&__m2c_bw6);
    if (!(temp_f1_8 < lbl_8038A6D8)) {
        goto block_43;
    }
    temp_ret_5 = fn_8015ECE4(temp_f1_8, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */));
    var_r3_3 = temp_ret_5;
    var_f1_4 = -(*( f32 *)(void *)&(temp_ret_5));
    goto block_44;
block_43:
    temp_ret_6 = fn_8015ECE4(temp_f1_8, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */));
    var_f1_4 = (*( f32 *)(void *)&(temp_ret_6));
    var_r3_3 = temp_ret_6;
block_44:
    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
    if (var_f1_4 != lbl_8038A774) {
        goto block_46;
    }
    var_r0_5 = 1U;
    goto block_47;
block_46:
    var_r0_5 = 0U;
block_47:
    if (var_r0_5 == 0U) {
        goto block_49;
    }
    M2C_FIELD(temp_r31, u8 *, 0xE0) = 2U;
    return (u32) var_r3_3;
block_49:
    var_r3 = arg0 + temp_r30;
    M2C_FIELD(var_r3, f32 *, 0xD4) = (f32) -((lbl_8038A7B0 * lbl_80385B08) - M2C_FIELD(var_r3, f32 *, 0xD4));
    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
    if (M2C_FIELD(var_r3, f32 *, 0xD4) != lbl_8038A6D8) {
        goto block_62;
    }
    M2C_FIELD(var_r3, f32 *, 0xD4) = (f32) lbl_8038A6D8;
    M2C_FIELD(temp_r31, u8 *, 0xE0) = 7U;
    return (u32) var_r3;
case 7:
    fn_8001DA20(arg_sp10, (u32) &arg_sp14);
    var_r3_4 = fn_8006F1A8(&arg_sp14);
    if (var_r3_4 == 0) {
        goto block_57;
    }
    arg_sp14 = M2C_FIELD(arg1, f32 *, 0x80) - arg_sp14;
    temp_f2_5 = M2C_FIELD(arg1, f32 *, 0x84);
    arg_sp18 = temp_f2_5 - arg_sp18;
    temp_f1_9 = M2C_FIELD(arg1, f32 *, 0x88);
    arg_sp1C = temp_f1_9 - arg_sp1C;
    __m2c_bw7 = (fn_8015ECE4(temp_f1_9, temp_f2_5, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */)));
    temp_f1_10 = (*( f32 *)(void *)&__m2c_bw7);
    if (!(temp_f1_10 < lbl_8038A6D8)) {
        goto block_54;
    }
    temp_ret_7 = fn_8015ECE4(temp_f1_10, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */));
    var_r3_4 = temp_ret_7;
    var_f1_5 = -(*( f32 *)(void *)&(temp_ret_7));
    goto block_55;
block_54:
    temp_ret_8 = fn_8015ECE4(temp_f1_10, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */));
    var_f1_5 = (*( f32 *)(void *)&(temp_ret_8));
    var_r3_4 = temp_ret_8;
block_55:
    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
    if (var_f1_5 != lbl_8038A774) {
        goto block_57;
    }
    var_r0_6 = 1U;
    goto block_58;
block_57:
    var_r0_6 = 0U;
block_58:
    if (var_r0_6 == 0U) {
        goto block_60;
    }
    M2C_FIELD(temp_r31, u8 *, 0xE0) = 1U;
    return (u32) var_r3_4;
block_60:
    var_r3 = arg0 + temp_r30;
    M2C_FIELD(var_r3, f32 *, 0xD0) = (f32) -((lbl_8038A7B0 * lbl_80385B08) - M2C_FIELD(var_r3, f32 *, 0xD0));
    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
    if (M2C_FIELD(var_r3, f32 *, 0xD0) != lbl_8038A6D8) {
        goto block_62;
    }
    M2C_FIELD(var_r3, f32 *, 0xD0) = (f32) lbl_8038A6D8;
    M2C_FIELD(temp_r31, u8 *, 0xE0) = 0U;
block_62:
    return (u32) var_r3;
}