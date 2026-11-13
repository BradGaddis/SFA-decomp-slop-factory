#include "types.h"

extern M2C_UNK memset();        /* extern */
__declspec(section ".data") extern M2C_UNK lbl_18_bss_26C;
__declspec(section ".data") extern f32 lbl_18_rodata_100;
__declspec(section ".data") extern f32 lbl_18_rodata_104;
__declspec(section ".data") extern f32 lbl_18_rodata_74;
__declspec(section ".data") extern f32 lbl_18_rodata_7C;
__declspec(section ".data") extern f32 lbl_18_rodata_AC;
__declspec(section ".data") extern f64 lbl_18_rodata_F0;
__declspec(section ".data") extern f64 lbl_18_rodata_F8;
extern M2C_UNK lbl_802B2900;
extern f32 lbl_80385AA8;
extern f32 lbl_80385B08;
extern M2C_UNK lbl_80386170;

void fn_18_22AC(u8 *arg0, f32 farg1, f32 farg2, f32 farg3) {
    u8 sp_frame[96] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x30))
#define arg_sp10 (*(f32 *)(sp_frame - 0x20))
#define arg_sp14 (*(s32 *)(sp_frame - 0x1C))
#define arg_sp18 (*(s32 *)(sp_frame - 0x18))
#define arg_sp1C (*(M2C_UNK *)(sp_frame - 0x14))
#define arg_sp24 (*(s32 *)(sp_frame - 0xC))
#define arg_sp28 (*(s32 *)(sp_frame - 0x8))
#define arg_sp2C (*(M2C_UNK *)(sp_frame - 0x4))
#define arg_sp34 (*(f32 *)(sp_frame + 0x4))
#define arg_sp38 (*(f32 *)(sp_frame + 0x8))
#define arg_sp3C (*(f32 *)(sp_frame + 0xC))
#define arg_sp40 (*(f32 *)(sp_frame + 0x10))
#define arg_sp44 (*(f32 *)(sp_frame + 0x14))
#define arg_sp48 (*(f32 *)(sp_frame + 0x18))
#define arg_sp50 (*(M2C_UNK *)(sp_frame + 0x20))
#define arg_sp80 (*(f32 *)(sp_frame + 0x50))
#define arg_sp84 (*(f32 *)(sp_frame + 0x54))
#define arg_sp88 (*(f32 *)(sp_frame + 0x58))

    f32 temp_f1;
    f32 temp_f1_5;
    f32 temp_f1_6;
    f32 temp_f30;
    f32 temp_f30_2;
    f32 temp_f4;
    f32 var_f2;
    f64 temp_f1_2;
    f64 temp_f1_3;
    f64 temp_f1_4;
    s32 temp_cr0_eq;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r3;
    s32 temp_r5_2;
    s32 var_r0;
    s32 var_r26;
    u32 temp_r3_3;
    u32 temp_ret;
    u8 *temp_r29;
    u8 *temp_r3_2;
    u8 *temp_r4;
    u8 *temp_r5;
    u8 *var_r27;

    f32 __m2c_bw1;
    temp_r5 = M2C_FIELD(arg0, void **, 0x50);
    temp_r4 = M2C_FIELD(arg0, void **, 0x4C);
    arg_sp40 = M2C_FIELD(temp_r5, f32 *, 0) - M2C_FIELD(temp_r4, f32 *, 0);
    arg_sp44 = M2C_FIELD(temp_r5, f32 *, 4) - M2C_FIELD(temp_r4, f32 *, 4);
    temp_f1 = M2C_FIELD(temp_r5, f32 *, 8);
    arg_sp48 = temp_f1 - M2C_FIELD(temp_r4, f32 *, 8);
    __m2c_bw1 = (fn_8015ECE4(temp_f1, farg1, farg2, farg3));
    temp_f30 = (*( f32 *)(void *)&__m2c_bw1);
    fn_8015E904(&arg_sp34, &arg_sp40);
    M2C_FIELD(arg0, f32 *, 0xA4) = (f32) (M2C_FIELD(M2C_FIELD(arg0, void **, 0x4C), f32 *, 0) - arg_sp34);
    M2C_FIELD(arg0, f32 *, 0xA8) = (f32) (M2C_FIELD(M2C_FIELD(arg0, void **, 0x4C), f32 *, 4) - arg_sp38);
    M2C_FIELD(arg0, f32 *, 0xAC) = (f32) (M2C_FIELD(M2C_FIELD(arg0, void **, 0x4C), f32 *, 8) - arg_sp3C);
    M2C_FIELD(arg0, f32 *, 0xB0) = (f32) M2C_FIELD(M2C_FIELD(arg0, void **, 0x4C), f32 *, 0);
    M2C_FIELD(arg0, f32 *, 0xB4) = (f32) M2C_FIELD(M2C_FIELD(arg0, void **, 0x4C), f32 *, 4);
    M2C_FIELD(arg0, f32 *, 0xB8) = (f32) M2C_FIELD(M2C_FIELD(arg0, void **, 0x4C), f32 *, 8);
    M2C_FIELD(arg0, f32 *, 0x11C) = (f32) M2C_FIELD(M2C_FIELD(arg0, void **, 0x50), f32 *, 0);
    M2C_FIELD(arg0, f32 *, 0x120) = (f32) M2C_FIELD(M2C_FIELD(arg0, void **, 0x50), f32 *, 4);
    M2C_FIELD(arg0, f32 *, 0x124) = (f32) M2C_FIELD(M2C_FIELD(arg0, void **, 0x50), f32 *, 8);
    M2C_FIELD(arg0, f32 *, 0x128) = (f32) (M2C_FIELD(M2C_FIELD(arg0, void **, 0x50), f32 *, 0) + arg_sp34);
    M2C_FIELD(arg0, f32 *, 0x12C) = (f32) (M2C_FIELD(M2C_FIELD(arg0, void **, 0x50), f32 *, 4) + arg_sp38);
    M2C_FIELD(arg0, f32 *, 0x130) = (f32) (M2C_FIELD(M2C_FIELD(arg0, void **, 0x50), f32 *, 8) + arg_sp3C);
    var_f2 = (arg_sp40 * arg_sp40) + (arg_sp48 * arg_sp48);
    if (!(var_f2 > lbl_18_rodata_74)) {
        goto block_2;
    }
    temp_f1_2 = __frsqrte(var_f2);
    temp_f1_3 = lbl_18_rodata_F0 * temp_f1_2 * -(((f64) var_f2 * (temp_f1_2 * temp_f1_2)) - lbl_18_rodata_F8);
    temp_f1_4 = lbl_18_rodata_F0 * temp_f1_3 * -(((f64) var_f2 * (temp_f1_3 * temp_f1_3)) - lbl_18_rodata_F8);
    var_f2 = (f32) ((f64) var_f2 * (lbl_18_rodata_F0 * temp_f1_4 * -(((f64) var_f2 * (temp_f1_4 * temp_f1_4)) - lbl_18_rodata_F8)));
    goto block_17;
block_2:
    if (!(var_f2 < lbl_18_rodata_74)) {
        goto block_4;
    }
    var_f2 = lbl_80385AA8;
    goto block_17;
block_4:
    arg_sp10 = var_f2;
    temp_r3 = (*( s32 *)(void *)&(arg_sp10)) & 0x7F800000;
    if (temp_r3 == 0x7F800000) {
        goto block_8;
    }
    if (temp_r3 >= 0x7F800000) {
        goto block_14;
    }
    if (temp_r3 == 0) {
        goto block_11;
    }
    goto block_14;
block_8:
    if (!((*( s32 *)(void *)&(arg_sp10)) & 0x7FFFFF)) {
        goto block_10;
    }
    var_r0 = 1;
    goto block_15;
block_10:
    var_r0 = 2;
    goto block_15;
block_11:
    if (!((*( s32 *)(void *)&(arg_sp10)) & 0x7FFFFF)) {
        goto block_13;
    }
    var_r0 = 5;
    goto block_15;
block_13:
    var_r0 = 3;
    goto block_15;
block_14:
    var_r0 = 4;
block_15:
    if (var_r0 != 1) {
        goto block_17;
    }
    *((s32 *) &var_f2) = lbl_80385AA8;
block_17:
    M2C_FIELD(arg0, s16 *, 0x60) = (s16) -fn_8015F1BC(arg_sp44, var_f2, M2C_ERROR(/* Read from unset register $f3 */));
    M2C_FIELD(arg0, s16 *, 0x62) = fn_8015F1BC(arg_sp40, arg_sp48, M2C_ERROR(/* Read from unset register $f3 */));
    fn_8015D1C4();
    temp_ret = fn_8015D484((u32) M2C_FIELD(arg0, s16 *, 0x62), M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    fn_8015D2A4((u32) M2C_FIELD(arg0, s16 *, 0x60), (u32) (u64) temp_ret, M2C_ERROR(/* Read from unset register $r5 */), (*( f32 *)(void *)&(temp_ret)), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    temp_f30_2 = temp_f30 / lbl_18_rodata_100;
    var_r27 = arg0;
    var_r26 = 0;
loop_18:
    fn_8015CD34();
    fn_8015D840(M2C_ERROR(/* Read from unset register $r3 */), M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */));
    fn_8015D25C(&arg_sp50);
    fn_8015CD98();
    temp_r0 = var_r26 + 1;
    temp_r3_2 = M2C_FIELD(arg0, void **, 0x4C);
    var_r26 += 1;
    temp_f4 = temp_f30_2 * (f32) temp_r0;
    temp_f1_5 = (arg_sp34 * temp_f4) + M2C_FIELD(temp_r3_2, f32 *, 0);
    arg_sp40 = temp_f1_5;
    arg_sp44 = (arg_sp38 * temp_f4) + M2C_FIELD(temp_r3_2, f32 *, 4);
    arg_sp48 = (arg_sp3C * temp_f4) + M2C_FIELD(temp_r3_2, f32 *, 8);
    M2C_FIELD(var_r27, f32 *, 0xBC) = (f32) (arg_sp80 + temp_f1_5);
    M2C_FIELD(var_r27, f32 *, 0xC0) = (f32) (arg_sp84 + arg_sp44);
    M2C_FIELD(var_r27, f32 *, 0xC4) = (f32) (arg_sp88 + arg_sp48);
    var_r27 += 0xC;
    if (var_r26 < 8) {
        goto loop_18;
    }
    temp_r0_2 = M2C_FIELD(arg0, s32 *, 0x34);
    if (temp_r0_2 == 1) {
        goto block_26;
    }
    if (temp_r0_2 >= 1) {
        goto block_23;
    }
    if (temp_r0_2 >= 0) {
        goto block_25;
    }
    return;
block_23:
    if (temp_r0_2 >= 3) {
        goto block_32;
    }
    goto block_30;
block_25:
    M2C_FIELD(arg0, f32 *, 0x54) = (f32) M2C_FIELD(M2C_FIELD(arg0, void **, 0x4C), f32 *, 0);
    M2C_FIELD(arg0, f32 *, 0x58) = (f32) M2C_FIELD(M2C_FIELD(arg0, void **, 0x4C), f32 *, 4);
    M2C_FIELD(arg0, f32 *, 0x5C) = (f32) M2C_FIELD(M2C_FIELD(arg0, void **, 0x4C), f32 *, 8);
    fn_800D335C((u32) &arg_sp2C, (u32) (arg0 + 0x38), (u32) arg0, 0x267U, 0U, 0U, 0U, 1U, lbl_18_rodata_7C);
    arg_sp24 = M2C_FIELD(arg0, s32 *, 0x38);
    arg_sp28 = M2C_FIELD(arg0, s32 *, 0x3C);
    fn_800D2D78(&arg_sp24, (s32) (arg0 + 0x54));
    M2C_FIELD(arg0, s32 *, 0x34) = (s32) (M2C_FIELD(arg0, s32 *, 0x34) + 1);
    return;
block_26:
    M2C_FIELD(arg0, f32 *, 0x40) = (f32) (M2C_FIELD(arg0, f32 *, 0x40) + lbl_80385B08);
    temp_r5_2 = (s32) (lbl_18_rodata_100 * (M2C_FIELD(arg0, f32 *, 0x40) / M2C_FIELD(arg0, f32 *, 0x44)));
    fn_8003B898(arg0 + 0x54, arg0 + (((temp_r5_2 + 1) * 0xC) + 0xA4), arg0 + (((temp_r5_2 + 2) * 0xC) + 0xA4), 0, M2C_ERROR(/* Read from unset register $r7 */));
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if ((M2C_FIELD(arg0, f32 *, 0x40) / M2C_FIELD(arg0, f32 *, 0x44)) != lbl_18_rodata_7C) {
        goto block_32;
    }
    temp_r29 = M2C_FIELD(arg0, void **, 0x50);
    memset(&lbl_18_bss_26C, 0, 0x2C);
    M2C_FIELD(&lbl_18_bss_26C, void **, 0) = arg0;
    M2C_FIELD(&lbl_18_bss_26C, s32 *, 0x24) = 0x2F0;
    M2C_FIELD(&lbl_18_bss_26C, s8 *, 0x20) = 1;
    M2C_FIELD(&lbl_18_bss_26C, f32 *, 4) = (f32) M2C_FIELD(temp_r29, f32 *, 0);
    M2C_FIELD(&lbl_18_bss_26C, f32 *, 8) = (f32) M2C_FIELD(temp_r29, f32 *, 4);
    temp_f1_6 = M2C_FIELD(temp_r29, f32 *, 8);
    M2C_FIELD(&lbl_18_bss_26C, f32 *, 0xC) = temp_f1_6;
    M2C_FIELD(&lbl_18_bss_26C, f32 *, 0x10) = (f32) lbl_18_rodata_104;
    M2C_FIELD(&lbl_18_bss_26C, s16 *, 0x28) = 0xA5;
    M2C_FIELD(&lbl_18_bss_26C, s8 *, 0x2A) = 5;
    temp_cr0_eq = fn_80025494((u32) &lbl_18_bss_26C, temp_f1_6) == 0;
    M2C_FIELD(arg0, f32 *, 0x48) = (f32) lbl_18_rodata_AC;
    M2C_FIELD(arg0, s32 *, 0x34) = (s32) (M2C_FIELD(arg0, s32 *, 0x34) + 1);
    if (temp_cr0_eq != 0) {
        goto block_32;
    }
    temp_r3_3 = fn_8001DB04(0U);
    if (temp_r3_3 == 0) {
        goto block_32;
    }
    fn_800D335C((u32) &arg_sp1C, (u32) &lbl_80386170, temp_r3_3, 0x269U, 0U, 0U, 0U, 1U, lbl_18_rodata_7C);
    arg_sp14 = M2C_FIELD(&lbl_80386170, s32 *, 0);
    arg_sp18 = M2C_FIELD(&lbl_80386170, s32 *, 4);
    fn_800D2D78(&arg_sp14, temp_r3_3 + 0x80);
    return;
block_30:
    M2C_FIELD(arg0, f32 *, 0x54) = (f32) M2C_FIELD(M2C_FIELD(arg0, void **, 0x50), f32 *, 0);
    M2C_FIELD(arg0, f32 *, 0x58) = (f32) M2C_FIELD(M2C_FIELD(arg0, void **, 0x50), f32 *, 4);
    M2C_FIELD(arg0, f32 *, 0x5C) = (f32) M2C_FIELD(M2C_FIELD(arg0, void **, 0x50), f32 *, 8);
    M2C_FIELD(arg0, f32 *, 0x48) = (f32) (M2C_FIELD(arg0, f32 *, 0x48) - lbl_80385B08);
    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
    if (M2C_FIELD(arg0, f32 *, 0x48) != lbl_18_rodata_74) {
        goto block_32;
    }
    fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
block_32:
    return;
}