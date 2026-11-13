#include "types.h"

extern M2C_UNK fn_11_185F4(); /* extern */
extern f32 fn_11_38D38();               /* extern */
extern s32 fn_11_3C948();  /* extern */
extern s32 fn_11_416B8();      /* extern */
extern M2C_UNK fn_11_41E04();        /* extern */
extern s32 fn_11_41F98();                            /* extern */
__declspec(section ".data") extern f32 lbl_11_rodata_E90;
__declspec(section ".data") extern f32 lbl_11_rodata_E94;
__declspec(section ".data") extern f32 lbl_11_rodata_E98;
__declspec(section ".data") extern f32 lbl_11_rodata_E9C;
__declspec(section ".data") extern f32 lbl_11_rodata_EA0;
__declspec(section ".data") extern f32 lbl_11_rodata_EA4;
__declspec(section ".data") extern f32 lbl_11_rodata_EA8;
__declspec(section ".data") extern f32 lbl_11_rodata_EAC;
__declspec(section ".data") extern f32 lbl_11_rodata_EB0;
__declspec(section ".data") extern f32 lbl_11_rodata_EB4;
__declspec(section ".data") extern f64 lbl_11_rodata_EB8;
extern f32 lbl_80385AF8;
extern f32 lbl_80385B00;
extern f32 lbl_80385B08;

s32 fn_11_17758(void *arg0, u32 arg1, s32 *arg2) {
    u8 sp_frame[304] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x40))
#define arg_sp10 (*(f32 *)(sp_frame - 0x30))
#define arg_sp14 (*(M2C_UNK *)(sp_frame - 0x2C))
#define arg_sp18 (*(f32 *)(sp_frame - 0x28))
#define arg_sp1C (*(M2C_UNK *)(sp_frame - 0x24))
#define arg_sp20 (*(f32 *)(sp_frame - 0x20))
#define arg_sp24 (*(M2C_UNK *)(sp_frame - 0x1C))
#define arg_sp28 (*(f32 *)(sp_frame - 0x18))
#define arg_sp2C (*(M2C_UNK *)(sp_frame - 0x14))
#define arg_sp30 (*(f32 *)(sp_frame - 0x10))
#define arg_sp34 (*(M2C_UNK *)(sp_frame - 0xC))
#define arg_sp38 (*(M2C_UNK *)(sp_frame - 0x8))
#define arg_sp3C (*(f32 *)(sp_frame - 0x4))
#define arg_sp40 (*(M2C_UNK *)(sp_frame + 0x0))
#define arg_sp4C (*(M2C_UNK *)(sp_frame + 0xC))
#define arg_sp58 (*(M2C_UNK *)(sp_frame + 0x18))
#define arg_sp64 (*(M2C_UNK *)(sp_frame + 0x24))
#define arg_sp70 (*(M2C_UNK *)(sp_frame + 0x30))
#define arg_sp7C (*(M2C_UNK *)(sp_frame + 0x3C))
#define arg_sp88 (*(M2C_UNK *)(sp_frame + 0x48))
#define arg_sp94 (*(M2C_UNK *)(sp_frame + 0x54))
#define arg_spA0 (*(M2C_UNK *)(sp_frame + 0x60))
#define arg_spAC (*(M2C_UNK *)(sp_frame + 0x6C))
#define arg_spC0 (*(M2C_UNK *)(sp_frame + 0x80))
#define arg_spD0 (*(f32 *)(sp_frame + 0x90))
#define arg_spD4 (*(f32 *)(sp_frame + 0x94))
#define arg_spD8 (*(f32 *)(sp_frame + 0x98))
#define arg_spE0 (*(M2C_UNK *)(sp_frame + 0xA0))
#define arg_spF0 (*(f32 *)(sp_frame + 0xB0))
#define arg_spF4 (*(f32 *)(sp_frame + 0xB4))
#define arg_spF8 (*(f32 *)(sp_frame + 0xB8))
#define arg_sp100 (*(f32 *)(sp_frame + 0xC0))
#define arg_sp104 (*(f32 *)(sp_frame + 0xC4))
#define arg_sp108 (*(f32 *)(sp_frame + 0xC8))
#define arg_sp110 (*(f32 *)(sp_frame + 0xD0))
#define arg_sp118 (*(f32 *)(sp_frame + 0xD8))
#define arg_sp120 (*(f32 *)(sp_frame + 0xE0))
#define arg_sp128 (*(f32 *)(sp_frame + 0xE8))
#define arg_sp130 (*(f32 *)(sp_frame + 0xF0))
#define arg_sp134 (*(f32 *)(sp_frame + 0xF4))
#define arg_sp138 (*(f32 *)(sp_frame + 0xF8))
#define arg_sp140 (*(f32 *)(sp_frame + 0x100))
#define arg_sp144 (*(f32 *)(sp_frame + 0x104))
#define arg_sp148 (*(f32 *)(sp_frame + 0x108))
#define arg_sp150 (*(f32 *)(sp_frame + 0x110))
#define arg_sp158 (*(f32 *)(sp_frame + 0x118))

    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f30;
    f32 temp_f30_2;
    f32 temp_f31;
    f32 temp_f31_2;
    f32 temp_f31_3;
    f32 temp_f31_4;
    f32 temp_f31_5;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f3_3;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 var_f1;
    s32 temp_cr0_lt;
    s32 temp_r0;
    s32 temp_r0_10;
    s32 temp_r0_12;
    s32 temp_r0_2;
    s32 temp_r0_4;
    s32 temp_r0_5;
    s32 temp_r0_6;
    s32 temp_r0_8;
    s32 temp_r30;
    u32 var_r29;
    u32 var_r29_2;
    u32 var_r29_3;
    u32 var_r29_4;
    u32 var_r29_5;
    u8 temp_r0_11;
    u8 temp_r0_13;
    u8 temp_r0_3;
    u8 temp_r0_7;
    u8 temp_r0_9;
    u8 *temp_r31;
    u8 *temp_r4;

    f32 __m2c_bw1;
    f32 __m2c_bw2;
    f32 __m2c_bw3;
    f32 __m2c_bw4;
    f32 __m2c_bw5;
    f32 __m2c_bw6;
    temp_r31 = M2C_FIELD(arg0, void **, 0x10);
    if ((u32) (M2C_FIELD(temp_r31, s32 *, 0) + 0x10000) != 0xFFFF) {
        goto block_2;
    }
    return 0;
block_2:
    if ((s16) M2C_FIELD(temp_r31, s16 *, 0xDE) > 0) {
        goto block_4;
    }
    return 0;
block_4:
    if (arg1 != 0U) {
        goto block_7;
    }
    if ((s32) *arg2 != 1) {
        goto block_133;
    }
    M2C_FIELD(arg0, s32 *, 8) = 1;
    M2C_FIELD(arg0, s8 *, 0xC) = 1;
    return 1;
block_7:
    if (arg1 != 1U) {
        goto block_15;
    }
    temp_r0 = *arg2;
    if (temp_r0 != 2) {
        goto block_10;
    }
    M2C_FIELD(temp_r31, u16 *, 6) = (u16) (M2C_FIELD(temp_r31, u16 *, 6) | 2);
    temp_r4 = M2C_FIELD(temp_r31, void **, 0x1A0);
    M2C_FIELD(temp_r4, u16 *, 6) = (u16) (M2C_FIELD(temp_r4, u16 *, 6) | 2);
    M2C_FIELD(temp_r31, f32 *, 0x150) = (f32) M2C_FIELD(temp_r31, f32 *, 0x80);
    M2C_FIELD(temp_r31, f32 *, 0x154) = (f32) M2C_FIELD(temp_r31, f32 *, 0x84);
    M2C_FIELD(temp_r31, f32 *, 0x158) = (f32) M2C_FIELD(temp_r31, f32 *, 0x88);
    return 1;
block_10:
    if (temp_r0 != 3) {
        goto block_133;
    }
    temp_f3 = M2C_FIELD(temp_r31, f32 *, 0x124);
    if (!(temp_f3 < lbl_11_rodata_E90)) {
        goto block_14;
    }
    M2C_FIELD(temp_r31, f32 *, 0x124) = (f32) ((lbl_80385B00 * lbl_11_rodata_E94) + temp_f3);
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if (M2C_FIELD(temp_r31, f32 *, 0x124) != lbl_11_rodata_E90) {
        goto block_14;
    }
    M2C_FIELD(temp_r31, f32 *, 0x124) = (f32) lbl_11_rodata_E90;
    M2C_FIELD(arg0, s32 *, 8) = 2;
    M2C_FIELD(arg0, s8 *, 0xC) = 1;
block_14:
    return 1;
block_15:
    if (arg1 != 2U) {
        goto block_41;
    }
    temp_r0_2 = *arg2;
    if (temp_r0_2 != 1) {
        goto block_18;
    }
    M2C_FIELD(temp_r31, f32 *, 0x13C) = (f32) lbl_11_rodata_E98;
    M2C_FIELD(temp_r31, f32 *, 0x134) = (f32) lbl_11_rodata_E98;
    return 1;
block_18:
    if (temp_r0_2 != 3) {
        goto block_133;
    }
    var_r29 = fn_8001DB04(0U);
    if (var_r29 == 0) {
        goto block_26;
    }
    temp_r0_3 = M2C_FIELD(var_r29, u8 *, 4);
    if (temp_r0_3 == 5) {
        goto block_23;
    }
    if (temp_r0_3 == 7) {
        goto block_23;
    }
    var_r29 = 0;
    goto block_26;
block_23:
    if (fn_11_3C948(M2C_FIELD(temp_r31, s32 *, 0x11C), &arg_spA0, &arg_sp30, &arg_sp34) < 0) {
        goto block_26;
    }
    fn_8015E8A8(&arg_spAC, &arg_spA0, var_r29 + 0x80);
    __m2c_bw1 = (fn_8015ECE4(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */)));
    if (!((*( f32 *)(void *)&__m2c_bw1) > arg_sp30)) {
        goto block_26;
    }
    var_r29 = 0;
block_26:
    if (var_r29 != 0) {
        goto block_28;
    }
    M2C_FIELD(arg0, s32 *, 8) = 6;
    M2C_FIELD(arg0, s8 *, 0xC) = 1;
    goto block_29;
block_28:
    fn_8015E8A8(&arg_sp150, var_r29 + 0x80, temp_r31 + 0x80);
block_29:
    M2C_FIELD(temp_r31, f32 *, 0x128) = (f32) fn_8015F1BC(arg_sp150, arg_sp158, M2C_ERROR(/* Read from unset register $f3 */));
    temp_r0_4 = (s32) (M2C_FIELD(temp_r31, f32 *, 0x128) - (f32) M2C_FIELD(temp_r31, s32 *, 0x94));
    if ((s32) (u16) temp_r0_4 <= 0x2000) {
        goto block_33;
    }
    if ((s32) (u16) temp_r0_4 >= 0xE000) {
        goto block_33;
    }
    temp_f31 = lbl_80385AF8;
    M2C_FIELD(temp_r31, f32 *, 0x140) = (f32) (M2C_FIELD(temp_r31, f32 *, 0x140) - ((fn_11_38D38(M2C_FIELD(temp_r31, s32 *, 0x11C), 0xE, &lbl_80385AF8) / temp_f31) / temp_f31));
    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
    if (M2C_FIELD(temp_r31, f32 *, 0x140) != lbl_11_rodata_E98) {
        goto block_34;
    }
    M2C_FIELD(arg0, s32 *, 8) = 4;
    M2C_FIELD(arg0, s8 *, 0xC) = 1;
    goto block_34;
block_33:
    temp_f31_2 = lbl_80385AF8;
    M2C_FIELD(temp_r31, f32 *, 0x140) = (f32) (M2C_FIELD(temp_r31, f32 *, 0x140) + ((fn_11_38D38(M2C_FIELD(temp_r31, s32 *, 0x11C), 0xE, &lbl_80385AF8) / temp_f31_2) / temp_f31_2));
block_34:
    temp_f31_3 = fn_11_38D38(M2C_FIELD(temp_r31, s32 *, 0x11C), 5) / lbl_80385AF8;
    temp_f4 = (lbl_11_rodata_E9C * fn_11_38D38(M2C_FIELD(temp_r31, s32 *, 0x11C), 9, &lbl_80385AF8)) / lbl_11_rodata_EA0;
    temp_f1 = temp_f31_3 - M2C_FIELD(temp_r31, f32 *, 0x140);
    M2C_FIELD(temp_r31, s32 *, 0x94) = fn_11_416B8(M2C_FIELD(temp_r31, s32 *, 0x94), (s32) M2C_FIELD(temp_r31, f32 *, 0x128), (s32) (((f32) (s32) (temp_f4 / lbl_80385AF8) * temp_f1) / temp_f31_3), temp_f1, temp_f4);
    if (!(M2C_FIELD(temp_r31, f32 *, 0x140) > temp_f31_3)) {
        goto block_36;
    }
    M2C_FIELD(temp_r31, f32 *, 0x140) = temp_f31_3;
block_36:
    arg_sp144 = lbl_11_rodata_E98;
    arg_sp140 = lbl_11_rodata_E98;
    arg_sp148 = M2C_FIELD(temp_r31, f32 *, 0x140);
    fn_8015D214((s32) (temp_r31 + 0x40));
    fn_8015EAE8(&arg_sp140, &arg_sp140);
    M2C_FIELD(temp_r31, f32 *, 0x320) = arg_sp140;
    M2C_FIELD(temp_r31, f32 *, 0x328) = arg_sp148;
    if (!(M2C_FIELD(temp_r31, u16 *, 0x122) & 1)) {
        goto block_39;
    }
    M2C_FIELD(temp_r31, f32 *, 0x13C) = (f32) (M2C_FIELD(temp_r31, f32 *, 0x13C) + lbl_80385B08);
    if (!(M2C_FIELD(temp_r31, f32 *, 0x13C) > lbl_11_rodata_E90)) {
        goto block_40;
    }
    M2C_FIELD(arg0, s32 *, 8) = 5;
    M2C_FIELD(arg0, s8 *, 0xC) = 1;
    goto block_40;
block_39:
    M2C_FIELD(temp_r31, f32 *, 0x13C) = (f32) lbl_11_rodata_E98;
block_40:
    return 1;
block_41:
    if (arg1 != 3U) {
        goto block_48;
    }
    temp_r0_5 = *arg2;
    if (temp_r0_5 != 1) {
        goto block_44;
    }
    M2C_FIELD(temp_r31, f32 *, 0x134) = (f32) lbl_11_rodata_EA4;
    return 1;
block_44:
    if (temp_r0_5 != 3) {
        goto block_133;
    }
    arg_sp134 = lbl_11_rodata_E98;
    arg_sp130 = lbl_11_rodata_E98;
    arg_sp138 = -fn_11_38D38(M2C_FIELD(temp_r31, s32 *, 0x11C), 5) / lbl_80385AF8;
    fn_8015D214((s32) (temp_r31 + 0x40));
    fn_8015EAE8(&arg_sp130, &arg_sp130);
    M2C_FIELD(temp_r31, f32 *, 0x320) = arg_sp130;
    M2C_FIELD(temp_r31, f32 *, 0x328) = arg_sp138;
    M2C_FIELD(temp_r31, f32 *, 0x134) = (f32) (M2C_FIELD(temp_r31, f32 *, 0x134) - lbl_80385B08);
    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
    if (M2C_FIELD(temp_r31, f32 *, 0x134) != lbl_11_rodata_E98) {
        goto block_47;
    }
    M2C_FIELD(arg0, s32 *, 8) = 2;
    M2C_FIELD(arg0, s8 *, 0xC) = 1;
block_47:
    return 1;
block_48:
    if (arg1 != 4U) {
        goto block_65;
    }
    temp_r0_6 = *arg2;
    if (temp_r0_6 != 1) {
        goto block_51;
    }
    M2C_FIELD(temp_r31, f32 *, 0x140) = (f32) lbl_11_rodata_E98;
    return 1;
block_51:
    if (temp_r0_6 != 3) {
        goto block_133;
    }
    var_r29_2 = fn_8001DB04(0U);
    if (var_r29_2 == 0) {
        goto block_59;
    }
    temp_r0_7 = M2C_FIELD(var_r29_2, u8 *, 4);
    if (temp_r0_7 == 5) {
        goto block_56;
    }
    if (temp_r0_7 == 7) {
        goto block_56;
    }
    var_r29_2 = 0;
    goto block_59;
block_56:
    if (fn_11_3C948(M2C_FIELD(temp_r31, s32 *, 0x11C), &arg_sp88, &arg_sp28, &arg_sp2C) < 0) {
        goto block_59;
    }
    fn_8015E8A8(&arg_sp94, &arg_sp88, var_r29_2 + 0x80);
    __m2c_bw2 = (fn_8015ECE4(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */)));
    if (!((*( f32 *)(void *)&__m2c_bw2) > arg_sp28)) {
        goto block_59;
    }
    var_r29_2 = 0;
block_59:
    M2C_FIELD(temp_r31, f32 *, 0x328) = (f32) lbl_11_rodata_E98;
    M2C_FIELD(temp_r31, f32 *, 0x320) = (f32) lbl_11_rodata_E98;
    if (var_r29_2 != 0) {
        goto block_61;
    }
    M2C_FIELD(arg0, s32 *, 8) = 6;
    M2C_FIELD(arg0, s8 *, 0xC) = 1;
    goto block_62;
block_61:
    fn_8015E8A8(&arg_sp120, var_r29_2 + 0x80, temp_r31 + 0x80);
block_62:
    M2C_FIELD(temp_r31, f32 *, 0x128) = (f32) fn_8015F1BC(arg_sp120, arg_sp128, M2C_ERROR(/* Read from unset register $f3 */));
    temp_f3_2 = lbl_11_rodata_E9C * fn_11_38D38(M2C_FIELD(temp_r31, s32 *, 0x11C), 9);
    temp_f2 = temp_f3_2 / lbl_11_rodata_EA0;
    M2C_FIELD(temp_r31, s32 *, 0x94) = fn_11_416B8(M2C_FIELD(temp_r31, s32 *, 0x94), (s32) M2C_FIELD(temp_r31, f32 *, 0x128), (s32) (temp_f2 / lbl_80385AF8), lbl_80385AF8, temp_f2, temp_f3_2);
    if ((f32) M2C_FIELD(temp_r31, s32 *, 0x94) != M2C_FIELD(temp_r31, f32 *, 0x128)) {
        goto block_64;
    }
    M2C_FIELD(arg0, s32 *, 8) = 2;
    M2C_FIELD(arg0, s8 *, 0xC) = 1;
block_64:
    return 1;
block_65:
    if (arg1 != 5U) {
        goto block_84;
    }
    temp_r0_8 = *arg2;
    if (temp_r0_8 != 1) {
        goto block_78;
    }
    var_r29_3 = fn_8001DB04(0U);
    if (var_r29_3 == 0) {
        goto block_74;
    }
    temp_r0_9 = M2C_FIELD(var_r29_3, u8 *, 4);
    if (temp_r0_9 == 5) {
        goto block_71;
    }
    if (temp_r0_9 == 7) {
        goto block_71;
    }
    var_r29_3 = 0;
    goto block_74;
block_71:
    if (fn_11_3C948(M2C_FIELD(temp_r31, s32 *, 0x11C), &arg_sp70, &arg_sp20, &arg_sp24) < 0) {
        goto block_74;
    }
    fn_8015E8A8(&arg_sp7C, &arg_sp70, var_r29_3 + 0x80);
    __m2c_bw3 = (fn_8015ECE4(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */)));
    if (!((*( f32 *)(void *)&__m2c_bw3) > arg_sp20)) {
        goto block_74;
    }
    var_r29_3 = 0;
block_74:
    if (var_r29_3 != 0) {
        goto block_76;
    }
    M2C_FIELD(arg0, s32 *, 8) = 6;
    M2C_FIELD(arg0, s8 *, 0xC) = 1;
    goto block_77;
block_76:
    fn_8015E8A8(&arg_sp110, var_r29_3 + 0x80, temp_r31 + 0x80);
block_77:
    temp_r30 = fn_80015AB8(3);
    M2C_FIELD(temp_r31, f32 *, 0x128) = (f32) (u16) (fn_8015F1BC(arg_sp110, arg_sp118, M2C_ERROR(/* Read from unset register $f3 */)) + (temp_r30 - 0x8000));
    return 1;
block_78:
    if (temp_r0_8 != 3) {
        goto block_133;
    }
    temp_f31_4 = lbl_80385AF8;
    temp_f1_2 = (fn_11_38D38(M2C_FIELD(temp_r31, s32 *, 0x11C), 0xE, &lbl_80385AF8) / temp_f31_4) / temp_f31_4;
    M2C_FIELD(temp_r31, f32 *, 0x140) = (f32) (M2C_FIELD(temp_r31, f32 *, 0x140) + temp_f1_2);
    temp_f1_3 = fn_11_38D38(M2C_FIELD(temp_r31, s32 *, 0x11C), 5, (*( f32 * *)(void *)&(temp_f1_2))) / lbl_80385AF8;
    if (!(M2C_FIELD(temp_r31, f32 *, 0x140) > temp_f1_3)) {
        goto block_81;
    }
    M2C_FIELD(temp_r31, f32 *, 0x140) = temp_f1_3;
block_81:
    arg_sp104 = lbl_11_rodata_E98;
    arg_sp100 = lbl_11_rodata_E98;
    arg_sp108 = M2C_FIELD(temp_r31, f32 *, 0x140);
    fn_8015D214((s32) (temp_r31 + 0x40));
    fn_8015EAE8(&arg_sp100, &arg_sp100);
    M2C_FIELD(temp_r31, f32 *, 0x320) = arg_sp100;
    M2C_FIELD(temp_r31, f32 *, 0x328) = arg_sp108;
    temp_f3_3 = lbl_11_rodata_E9C * fn_11_38D38(M2C_FIELD(temp_r31, s32 *, 0x11C), 9);
    temp_f2_2 = temp_f3_3 / lbl_11_rodata_EA0;
    M2C_FIELD(temp_r31, s32 *, 0x94) = fn_11_416B8(M2C_FIELD(temp_r31, s32 *, 0x94), (s32) M2C_FIELD(temp_r31, f32 *, 0x128), (s32) (temp_f2_2 / lbl_80385AF8), lbl_80385AF8, temp_f2_2, temp_f3_3);
    if ((f32) M2C_FIELD(temp_r31, s32 *, 0x94) != M2C_FIELD(temp_r31, f32 *, 0x128)) {
        goto block_83;
    }
    M2C_FIELD(arg0, s32 *, 8) = 2;
    M2C_FIELD(arg0, s8 *, 0xC) = 1;
block_83:
    return 1;
block_84:
    if (arg1 != 6U) {
        goto block_114;
    }
    temp_r0_10 = *arg2;
    if (temp_r0_10 != 1) {
        goto block_87;
    }
    M2C_FIELD(temp_r31, f32 *, 0x134) = (f32) lbl_11_rodata_E98;
    M2C_FIELD(temp_r31, f32 *, 0x138) = (f32) lbl_11_rodata_E98;
    return 1;
block_87:
    if (temp_r0_10 != 3) {
        goto block_133;
    }
    if (fn_11_3C948(M2C_FIELD(temp_r31, s32 *, 0x11C), &arg_spE0, &arg_sp3C, &arg_sp38) < 0) {
        goto block_90;
    }
    fn_8015E8A8(&arg_spF0, &arg_spE0, temp_r31 + 0x80);
block_90:
    temp_f1_4 = (f32) fn_8015F1BC(arg_spF0, arg_spF8, M2C_ERROR(/* Read from unset register $f3 */));
    M2C_FIELD(temp_r31, f32 *, 0x128) = temp_f1_4;
    arg_spF4 = lbl_11_rodata_E98;
    __m2c_bw4 = (fn_8015ECE4(temp_f1_4, (f32) lbl_11_rodata_EB8, M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */)));
    temp_f31_5 = (*( f32 *)(void *)&__m2c_bw4);
    temp_cr0_lt = temp_f31_5 < lbl_11_rodata_EA8;
    M2C_FIELD(temp_r31, f32 *, 0x138) = (f32) (M2C_FIELD(temp_r31, f32 *, 0x138) + lbl_80385B08);
    if (temp_cr0_lt != 0) {
        goto block_92;
    }
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if (M2C_FIELD(temp_r31, f32 *, 0x138) != lbl_11_rodata_EAC) {
        goto block_99;
    }
block_92:
    M2C_FIELD(temp_r31, f32 *, 0x138) = (f32) lbl_11_rodata_EAC;
    temp_f30 = lbl_80385AF8;
    M2C_FIELD(temp_r31, f32 *, 0x140) = (f32) (M2C_FIELD(temp_r31, f32 *, 0x140) - ((fn_11_38D38(M2C_FIELD(temp_r31, s32 *, 0x11C), 0xE, &lbl_11_rodata_EAC) / temp_f30) / temp_f30));
    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
    if (M2C_FIELD(temp_r31, f32 *, 0x140) != lbl_11_rodata_E98) {
        goto block_100;
    }
    fn_8001DB04(0U);
    M2C_FIELD(temp_r31, f32 *, 0x140) = (f32) lbl_11_rodata_E98;
    M2C_FIELD(temp_r31, u16 *, 0x122) = (u16) (M2C_FIELD(temp_r31, u16 *, 0x122) | 0x1000);
    M2C_FIELD(temp_r31, u16 *, 6) = (u16) (M2C_FIELD(temp_r31, u16 *, 6) & 0xFFFFFFFD);
    M2C_FIELD(temp_r31, f32 *, 0x128) = (f32) M2C_FIELD(temp_r31, s32 *, 0x94);
    M2C_FIELD(temp_r31, f32 *, 0x134) = (f32) (M2C_FIELD(temp_r31, f32 *, 0x134) + lbl_80385B08);
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if (M2C_FIELD(temp_r31, f32 *, 0x134) != lbl_11_rodata_EA8) {
        goto block_100;
    }
    if (lbl_11_rodata_E98 != M2C_FIELD(temp_r31, f32 *, 0x140)) {
        goto block_100;
    }
    temp_f2_3 = M2C_FIELD(temp_r31, f32 *, 0x148);
    if (!(temp_f2_3 < fn_11_38D38(M2C_FIELD(temp_r31, s32 *, 0x11C), 3))) {
        goto block_100;
    }
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if (temp_f2_3 != lbl_11_rodata_E98) {
        goto block_100;
    }
    if (fn_11_41F98(temp_r31 + 0x80) != 1) {
        goto block_100;
    }
    M2C_FIELD(temp_r31, f32 *, 0x134) = (f32) lbl_11_rodata_E98;
    fn_11_41E04(&arg_spC0, M2C_FIELD(M2C_FIELD(temp_r31, void **, 0x1A0), s32 *, 0xC0), temp_r31 + 0x40);
    fn_11_185F4(temp_r31, &arg_spC0, temp_r31 + 0x40, 0x54);
    goto block_100;
block_99:
    temp_f30_2 = lbl_80385AF8;
    M2C_FIELD(temp_r31, f32 *, 0x140) = (f32) (M2C_FIELD(temp_r31, f32 *, 0x140) + ((fn_11_38D38(M2C_FIELD(temp_r31, s32 *, 0x11C), 0xE, &lbl_80385AF8) / temp_f30_2) / temp_f30_2));
block_100:
    var_f1 = (fn_11_38D38(M2C_FIELD(temp_r31, s32 *, 0x11C), 5) / lbl_80385AF8) / lbl_11_rodata_EA8;
    if (!(temp_f31_5 < lbl_11_rodata_EAC)) {
        goto block_102;
    }
    var_f1 *= lbl_11_rodata_EB0;
block_102:
    if (!(M2C_FIELD(temp_r31, f32 *, 0x140) > var_f1)) {
        goto block_104;
    }
    M2C_FIELD(temp_r31, f32 *, 0x140) = var_f1;
block_104:
    temp_f4_2 = (lbl_11_rodata_E9C * fn_11_38D38(M2C_FIELD(temp_r31, s32 *, 0x11C), 9)) / lbl_11_rodata_EA0;
    M2C_FIELD(temp_r31, s32 *, 0x94) = fn_11_416B8(M2C_FIELD(temp_r31, s32 *, 0x94), (s32) M2C_FIELD(temp_r31, f32 *, 0x128), (s32) ((f32) (s32) (temp_f4_2 / lbl_80385AF8) * lbl_11_rodata_EB4), lbl_11_rodata_EB4, temp_f4_2);
    arg_spD4 = lbl_11_rodata_E98;
    arg_spD0 = lbl_11_rodata_E98;
    arg_spD8 = M2C_FIELD(temp_r31, f32 *, 0x140);
    fn_8015D214((s32) (temp_r31 + 0x40));
    fn_8015EAE8(&arg_spD0, &arg_spD0);
    M2C_FIELD(temp_r31, f32 *, 0x320) = arg_spD0;
    M2C_FIELD(temp_r31, f32 *, 0x328) = arg_spD8;
    var_r29_4 = fn_8001DB04(0U);
    if (var_r29_4 == 0) {
        goto block_111;
    }
    temp_r0_11 = M2C_FIELD(var_r29_4, u8 *, 4);
    if (temp_r0_11 == 5) {
        goto block_108;
    }
    if (temp_r0_11 == 7) {
        goto block_108;
    }
    var_r29_4 = 0;
    goto block_111;
block_108:
    if (fn_11_3C948(M2C_FIELD(temp_r31, s32 *, 0x11C), &arg_sp58, &arg_sp18, &arg_sp1C) < 0) {
        goto block_111;
    }
    fn_8015E8A8(&arg_sp64, &arg_sp58, var_r29_4 + 0x80);
    __m2c_bw5 = (fn_8015ECE4(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */)));
    if (!((*( f32 *)(void *)&__m2c_bw5) > arg_sp18)) {
        goto block_111;
    }
    var_r29_4 = 0;
block_111:
    if (var_r29_4 == 0) {
        goto block_113;
    }
    M2C_FIELD(arg0, s32 *, 8) = 7;
    M2C_FIELD(arg0, s8 *, 0xC) = 1;
block_113:
    return 1;
block_114:
    if (arg1 != 7U) {
        goto block_132;
    }
    temp_r0_12 = *arg2;
    if (temp_r0_12 != 1) {
        goto block_117;
    }
    M2C_FIELD(temp_r31, u16 *, 0x122) = (u16) (M2C_FIELD(temp_r31, u16 *, 0x122) & 0xFFFFEFFF);
    return 1;
block_117:
    if (temp_r0_12 != 2) {
        goto block_119;
    }
    M2C_FIELD(temp_r31, u16 *, 6) = (u16) (M2C_FIELD(temp_r31, u16 *, 6) | 2);
    return 1;
block_119:
    if (temp_r0_12 != 3) {
        goto block_133;
    }
    /* add `extern f32 fn_8001DB04(s32);` at file scope if retail shows a bare `bl` with no conversion */
    var_r29_5 = fn_8001DB04(0U);
    if (var_r29_5 == 0) {
        goto block_127;
    }
    temp_r0_13 = M2C_FIELD(var_r29_5, u8 *, 4);
    if (temp_r0_13 == 5) {
        goto block_124;
    }
    if (temp_r0_13 == 7) {
        goto block_124;
    }
    var_r29_5 = 0;
    goto block_127;
block_124:
    if (fn_11_3C948(M2C_FIELD(temp_r31, s32 *, 0x11C), &arg_sp40, &arg_sp10, &arg_sp14) < 0) {
        goto block_127;
    }
    fn_8015E8A8(&arg_sp4C, &arg_sp40, var_r29_5 + 0x80);
    __m2c_bw6 = (fn_8015ECE4(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */)));
    if (!((*( f32 *)(void *)&__m2c_bw6) > arg_sp10)) {
        goto block_127;
    }
    var_r29_5 = 0;
block_127:
    if (var_r29_5 != 0) {
        goto block_129;
    }
    M2C_FIELD(arg0, s32 *, 8) = 6;
    M2C_FIELD(arg0, s8 *, 0xC) = 1;
    goto block_131;
block_129:
    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
    if (M2C_FIELD(temp_r31, f32 *, 0x1A8) != lbl_11_rodata_E98) {
        goto block_131;
    }
    M2C_FIELD(arg0, s32 *, 8) = 2;
    M2C_FIELD(arg0, s8 *, 0xC) = 1;
block_131:
    return 1;
block_132:
    return 0;
block_133:
    return 0;
}