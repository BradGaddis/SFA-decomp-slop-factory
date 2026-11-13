#include "types.h"

extern f32 fn_11_38D38();               /* extern */
extern s32 fn_11_416B8();           /* extern */
__declspec(section ".data") extern f32 lbl_11_rodata_1028;
__declspec(section ".data") extern f32 lbl_11_rodata_102C;
__declspec(section ".data") extern f32 lbl_11_rodata_1030;
__declspec(section ".data") extern f32 lbl_11_rodata_1034;
__declspec(section ".data") extern f32 lbl_11_rodata_1038;
__declspec(section ".data") extern f32 lbl_11_rodata_103C;
__declspec(section ".data") extern f32 lbl_11_rodata_1040;
__declspec(section ".data") extern f32 lbl_11_rodata_1044;
__declspec(section ".data") extern f32 lbl_11_rodata_1048;
__declspec(section ".data") extern f32 lbl_11_rodata_104C;
__declspec(section ".data") extern f32 lbl_11_rodata_1050;
__declspec(section ".data") extern f32 lbl_11_rodata_1054;
extern M2C_UNK lbl_802A2B50;
extern f32 lbl_80385AF8;
extern s32 lbl_80385AFC;
extern f32 lbl_80385B00;
extern f32 lbl_80385B08;

s32 fn_11_1EA9C(void *arg0, u32 arg1, s32 *arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    u8 sp_frame[60] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(s32 *)(sp_frame - 0x10))
#define arg_sp14 (*(s32 *)(sp_frame - 0xC))
#define arg_sp18 (*(M2C_UNK *)(sp_frame - 0x8))
#define arg_sp20 (*(f32 *)(sp_frame + 0x0))
#define arg_sp24 (*(f32 *)(sp_frame + 0x4))
#define arg_sp28 (*(f32 *)(sp_frame + 0x8))
#define arg_sp30 (*(f32 *)(sp_frame + 0x10))
#define arg_sp38 (*(f32 *)(sp_frame + 0x18))
#define arg_sp40 (*(f32 *)(sp_frame + 0x20))
#define arg_sp48 (*(f32 *)(sp_frame + 0x28))
#define arg_sp50 (*(f32 *)(sp_frame + 0x30))
#define arg_sp54 (*(f32 *)(sp_frame + 0x34))
#define arg_sp58 (*(f32 *)(sp_frame + 0x38))
#define arg_sp60 (*(f32 *)(sp_frame + 0x40))
#define arg_sp68 (*(f32 *)(sp_frame + 0x48))

    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f29;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f30;
    f32 temp_f30_2;
    f32 temp_f30_3;
    f32 temp_f30_4;
    f32 temp_f31;
    f32 temp_f31_2;
    f32 temp_f3;
    f32 var_f30;
    s32 temp_r0;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r0_4;
    s32 temp_r0_5;
    s32 temp_r3_2;
    s32 temp_ret;
    u32 temp_r3;
    u32 temp_r3_3;
    u32 temp_r3_4;
    u32 temp_r3_5;
    u8 *temp_r30;

    f32 __m2c_bw1;
    f32 __m2c_bw2;
    f32 __m2c_bw3;
    temp_r30 = M2C_FIELD(arg0, void **, 0x10);
    if ((u32) (M2C_FIELD(temp_r30, s32 *, 0) + 0x10000) != 0xFFFF) {
        goto block_2;
    }
    return 0;
block_2:
    if ((s16) M2C_FIELD(temp_r30, s16 *, 0xDE) > 0) {
        goto block_4;
    }
    return 0;
block_4:
    if (arg1 != 0U) {
        goto block_7;
    }
    if ((s32) *arg2 != 1) {
        goto block_86;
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
    M2C_FIELD(temp_r30, u16 *, 6) = (u16) (M2C_FIELD(temp_r30, u16 *, 6) | 2);
    return 1;
block_10:
    if (temp_r0 != 3) {
        goto block_86;
    }
    temp_f3 = M2C_FIELD(temp_r30, f32 *, 0x128);
    if (!(temp_f3 < lbl_11_rodata_1028)) {
        goto block_14;
    }
    M2C_FIELD(temp_r30, f32 *, 0x128) = (f32) ((lbl_80385B00 * lbl_11_rodata_102C) + temp_f3);
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if (M2C_FIELD(temp_r30, f32 *, 0x128) != lbl_11_rodata_1028) {
        goto block_14;
    }
    M2C_FIELD(temp_r30, f32 *, 0x128) = (f32) lbl_11_rodata_1028;
    M2C_FIELD(arg0, s32 *, 8) = 2;
    M2C_FIELD(arg0, s8 *, 0xC) = 1;
block_14:
    return 1;
block_15:
    if (arg1 != 2U) {
        goto block_29;
    }
    temp_r0_2 = *arg2;
    if (temp_r0_2 != 1) {
        goto block_20;
    }
    M2C_FIELD(temp_r30, f32 *, 0x140) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 0);
    M2C_FIELD(temp_r30, f32 *, 0x144) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 4);
    M2C_FIELD(temp_r30, f32 *, 0x148) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 8);
    if ((u32) M2C_FIELD(temp_r30, u32 *, 0x16C) == 0U) {
        goto block_19;
    }
    fn_80094B80((s32) (temp_r30 + 0x170), 1, (s32) &lbl_11_rodata_1030, arg3, arg4, arg5, arg6);
block_19:
    M2C_FIELD(temp_r30, f32 *, 0x134) = (f32) lbl_11_rodata_1034;
    fn_800D335C((u32) &arg_sp18, (u32) (temp_r30 + 0x250), (u32) temp_r30, 0xA9U, 0U, 0U, 0U, 1U, lbl_11_rodata_1028);
    arg_sp10 = M2C_FIELD(temp_r30, s32 *, 0x250);
    arg_sp14 = M2C_FIELD(temp_r30, s32 *, 0x254);
    fn_800D2EF8(&arg_sp10, (s32) (temp_r30 + 0x210));
    return 1;
block_20:
    if (temp_r0_2 != 3) {
        goto block_86;
    }
    M2C_FIELD(temp_r30, f32 *, 0x134) = (f32) (M2C_FIELD(temp_r30, f32 *, 0x134) - lbl_80385B08);
    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
    if (M2C_FIELD(temp_r30, f32 *, 0x134) != lbl_11_rodata_1038) {
        goto block_23;
    }
    M2C_FIELD(arg0, s32 *, 8) = 3;
    M2C_FIELD(arg0, s8 *, 0xC) = 1;
block_23:
    temp_f2 = M2C_FIELD(temp_r30, f32 *, 0x14C);
    if (!(temp_f2 < fn_11_38D38(M2C_FIELD(temp_r30, s32 *, 0x11C), 4))) {
        goto block_28;
    }
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if (temp_f2 >= lbl_11_rodata_1038) {
        goto block_28;
    }
    temp_r3 = fn_8001DB04(0U);
    if (temp_r3 == 0) {
        goto block_28;
    }
    if ((u8) M2C_FIELD(temp_r3, u8 *, 4) == 6) {
        goto block_28;
    }
    M2C_FIELD(arg0, s32 *, 8) = 6;
    M2C_FIELD(arg0, s8 *, 0xC) = 1;
block_28:
    return 1;
block_29:
    if (arg1 != 3U) {
        goto block_43;
    }
    temp_r0_3 = *arg2;
    if (temp_r0_3 != 2) {
        goto block_32;
    }
    M2C_FIELD(temp_r30, f32 *, 0x140) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 0);
    M2C_FIELD(temp_r30, f32 *, 0x144) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 4);
    M2C_FIELD(temp_r30, f32 *, 0x148) = (f32) M2C_FIELD(&lbl_802A2B50, f32 *, 8);
    return 1;
block_32:
    if (temp_r0_3 != 1) {
        goto block_34;
    }
    temp_f30 = M2C_FIELD(temp_r30, f32 *, 0x160);
    temp_f31 = M2C_FIELD(temp_r30, f32 *, 0x168);
    temp_f29 = (lbl_11_rodata_103C * ((f32) fn_80015AB8(3) / lbl_11_rodata_1040)) + lbl_11_rodata_1028;
    temp_r3_2 = fn_80015AB8(3);
    arg_sp60 = (temp_f29 * fn_8015F068(temp_r3_2)) + temp_f30;
    arg_sp68 = (temp_f29 * fn_8015EFD0(temp_r3_2)) + temp_f31;
    fn_8015E8A8(&arg_sp50, &arg_sp60, temp_r30 + 0x80);
  __m2c_bw1 = (fn_8015ECE4(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */)));
     arg_sp54 = lbl_11_rodata_1038;
    temp_f30_2 = (*( f32 *)(void *)&__m2c_bw1);
    fn_8015E904(&arg_sp50, &arg_sp50);
    M2C_FIELD(temp_r30, u32 *, 0x130) = fn_8015F1BC(arg_sp50, arg_sp58, M2C_ERROR(/* Read from unset register $f3 */));
    fn_8015E8DC(temp_r30 + 0x140, &arg_sp50, (s32) &lbl_80385AF8);
    M2C_FIELD(temp_r30, f32 *, 0x134) = (f32) (temp_f30_2 * lbl_11_rodata_1044);
    return 1;
block_34:
    if (temp_r0_3 != 3) {
        goto block_86;
    }
    M2C_FIELD(temp_r30, s32 *, 0x94) = fn_11_416B8(M2C_FIELD(temp_r30, s32 *, 0x94), M2C_FIELD(temp_r30, u32 *, 0x130), (s32) (lbl_80385AFC << 8) / 256);
    M2C_FIELD(temp_r30, f32 *, 0x134) = (f32) (M2C_FIELD(temp_r30, f32 *, 0x134) - lbl_80385B08);
    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
    if (M2C_FIELD(temp_r30, f32 *, 0x134) != lbl_11_rodata_1038) {
        goto block_37;
    }
    M2C_FIELD(arg0, s32 *, 8) = 2;
    M2C_FIELD(arg0, s8 *, 0xC) = 1;
block_37:
    temp_f2_2 = M2C_FIELD(temp_r30, f32 *, 0x14C);
    if (!(temp_f2_2 < fn_11_38D38(M2C_FIELD(temp_r30, s32 *, 0x11C), 4))) {
        goto block_42;
    }
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    keep the source, add -opt nocse so lbl_11_rodata_1038 is reloaded per chain {
        goto block_42;
    }
    temp_r3_3 = fn_8001DB04(0U);
    if (temp_r3_3 == 0) {
        goto block_42;
    }
    if ((u8) M2C_FIELD(temp_r3_3, u8 *, 4) == 6) {
        goto block_42;
    }
    M2C_FIELD(arg0, s32 *, 8) = 6;
    M2C_FIELD(arg0, s8 *, 0xC) = 1;
block_42:
    return 1;
block_43:
    if (arg1 != 6U) {
        goto block_56;
    }
    temp_r0_4 = *arg2;
    if (temp_r0_4 != 1) {
        goto block_48;
    }
    if ((u32) M2C_FIELD(temp_r30, u32 *, 0x16C) == 0U) {
        goto block_47;
    }
    fn_80094B80((s32) (temp_r30 + 0x170), 2, (s32) &lbl_11_rodata_1030, arg3, arg4, arg5, arg6);
block_47:
    return 1;
block_48:
    if (temp_r0_4 != 3) {
        goto block_86;
    }
    temp_r3_4 = fn_8001DB04(0U);
    if (temp_r3_4 != 0) {
        goto block_51;
    }
    M2C_FIELD(arg0, s32 *, 8) = 2;
    M2C_FIELD(arg0, s8 *, 0xC) = 1;
    goto block_55;
block_51:
    if ((u8) M2C_FIELD(temp_r3_4, u8 *, 4) != 6) {
        goto block_53;
    }
    M2C_FIELD(arg0, s32 *, 8) = 2;
    M2C_FIELD(arg0, s8 *, 0xC) = 1;
    goto block_55;
block_53:
    fn_8015E8A8(&arg_sp40, temp_r3_4 + 0x80, temp_r30 + 0x80);
    M2C_FIELD(temp_r30, u32 *, 0x130) = fn_8015F1BC(arg_sp40, arg_sp48, M2C_ERROR(/* Read from unset register $f3 */));
    M2C_FIELD(temp_r30, s32 *, 0x94) = fn_11_416B8(M2C_FIELD(temp_r30, s32 *, 0x94), M2C_FIELD(temp_r30, u32 *, 0x130), (s32) (lbl_80385AFC << 0xA) / 256);
    if ((s32) M2C_FIELD(temp_r30, u8 *, 0x190) != 1) {
        goto block_55;
    }
    M2C_FIELD(arg0, s32 *, 8) = 4;
    M2C_FIELD(arg0, s8 *, 0xC) = 1;
block_55:
    return 1;
block_56:
    if (arg1 != 4U) {
        goto block_82;
    }
    temp_r0_5 = *arg2;
    if (temp_r0_5 != 1) {
        goto block_61;
    }
    M2C_FIELD(temp_r30, f32 *, 0x134) = fn_11_38D38(M2C_FIELD(temp_r30, s32 *, 0x11C), 1);
    if ((u32) M2C_FIELD(temp_r30, u32 *, 0x16C) == 0U) {
        goto block_60;
    }
    fn_80094B80((s32) (temp_r30 + 0x170), 3, (s32) &lbl_11_rodata_1030, M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */));
block_60:
    return 1;
block_61:
    if (temp_r0_5 != 2) {
        goto block_63;
    }
    M2C_FIELD(temp_r30, f32 *, 0x15C) = (f32) lbl_11_rodata_103C;
    return 1;
block_63:
    if (temp_r0_5 != 3) {
        goto block_86;
    }
    temp_r3_5 = fn_8001DB04(0U);
    if (temp_r3_5 != 0) {
        goto block_66;
    }
    M2C_FIELD(arg0, s32 *, 8) = 2;
    M2C_FIELD(arg0, s8 *, 0xC) = 1;
    goto block_81;
block_66:
    if ((u8) M2C_FIELD(temp_r3_5, u8 *, 4) != 6) {
        goto block_68;
    }
    M2C_FIELD(arg0, s32 *, 8) = 2;
    M2C_FIELD(arg0, s8 *, 0xC) = 1;
    goto block_81;
block_68:
    fn_8015E8A8(&arg_sp30, temp_r3_5 + 0x80, temp_r30 + 0x80);
    M2C_FIELD(temp_r30, u32 *, 0x130) = fn_8015F1BC(arg_sp30, arg_sp38, M2C_ERROR(/* Read from unset register $f3 */));
    temp_f1 = (lbl_11_rodata_1048 * fn_11_38D38(M2C_FIELD(temp_r30, s32 *, 0x11C), 9)) / lbl_11_rodata_104C;
    temp_ret = fn_11_416B8(M2C_FIELD(temp_r30, s32 *, 0x94), M2C_FIELD(temp_r30, u32 *, 0x130), (s32) (temp_f1 / lbl_80385AF8), temp_f1, lbl_11_rodata_104C);
    M2C_FIELD(temp_r30, s32 *, 0x94) = temp_ret;
    __m2c_bw2 = (fn_8015ECE4((*( f32 *)(void *)&(temp_ret)), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */)));
    temp_f31_2 = (*( f32 *)(void *)&__m2c_bw2);
    if (!((lbl_11_rodata_1050 + fn_11_38D38(M2C_FIELD(temp_r30, s32 *, 0x11C), 3)) < temp_f31_2)) {
        goto block_70;
    }
    M2C_FIELD(temp_r30, f32 *, 0x15C) = (f32) lbl_11_rodata_1038;
block_70:
    temp_f30_3 = lbl_80385AF8;
    arg_sp24 = lbl_11_rodata_1038;
    arg_sp20 = lbl_11_rodata_1038;
    arg_sp28 = (fn_11_38D38(M2C_FIELD(temp_r30, s32 *, 0x11C), 0xE, &lbl_11_rodata_1038) / temp_f30_3) / temp_f30_3;
    fn_8015D214((s32) (temp_r30 + 0x40));
    fn_8015EAE8(&arg_sp20, &arg_sp20);
    arg_sp24 = lbl_11_rodata_1038;
    M2C_FIELD(temp_r30, f32 *, 0x140) = (f32) (M2C_FIELD(temp_r30, f32 *, 0x140) + arg_sp20);
    temp_f1_2 = M2C_FIELD(temp_r30, f32 *, 0x148);
    M2C_FIELD(temp_r30, f32 *, 0x148) = (f32) (temp_f1_2 + arg_sp28);
    arg_sp20 = M2C_FIELD(temp_r30, f32 *, 0x140);
    arg_sp28 = M2C_FIELD(temp_r30, f32 *, 0x148);
    __m2c_bw3 = (fn_80020510(temp_f1_2, M2C_ERROR(/* Read from unset register $f2 */)));
    temp_f30_4 = (*( f32 *)(void *)&__m2c_bw3);
    if (!(temp_f30_4 > (fn_11_38D38(M2C_FIELD(temp_r30, s32 *, 0x11C), 5) / lbl_80385AF8))) {
        goto block_72;
    }
    fn_8015E8DC(&arg_sp20, &arg_sp20, M2C_ERROR(/* Read from unset register $r5 */));
    M2C_FIELD(temp_r30, f32 *, 0x140) = arg_sp20;
    M2C_FIELD(temp_r30, f32 *, 0x148) = arg_sp28;
block_72:
    if (!(M2C_FIELD(temp_r3_5, f32 *, 0x84) > M2C_FIELD(temp_r30, f32 *, 0x84))) {
        goto block_74;
    }
    M2C_FIELD(temp_r30, f32 *, 0x144) = (f32) (M2C_FIELD(temp_r30, f32 *, 0x144) + (lbl_11_rodata_1054 * lbl_80385B08 * lbl_80385B08));
    goto block_75;
block_74:
    M2C_FIELD(temp_r30, f32 *, 0x144) = (f32) (M2C_FIELD(temp_r30, f32 *, 0x144) - (lbl_11_rodata_1054 * lbl_80385B08 * lbl_80385B08));
block_75:
    if ((u8) M2C_FIELD(temp_r3_5, u8 *, 4) != 7) {
        goto block_77;
    }
    var_f30 = lbl_11_rodata_1034;
    goto block_78;
block_77:
    var_f30 = lbl_11_rodata_1038;
block_78:
    M2C_FIELD(temp_r30, f32 *, 0x134) = (f32) (M2C_FIELD(temp_r30, f32 *, 0x134) - lbl_80385B08);
    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
    if (M2C_FIELD(temp_r30, f32 *, 0x134) == lbl_11_rodata_1038) {
        goto block_80;
    }
    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
    if (temp_f31_2 != (var_f30 + fn_11_38D38(M2C_FIELD(temp_r30, s32 *, 0x11C), 3))) {
        goto block_81;
    }
block_80:
    M2C_FIELD(arg0, s32 *, 8) = 7;
    M2C_FIELD(arg0, s8 *, 0xC) = 1;
block_81:
    return 1;
block_82:
    if (arg1 != 7U) {
        goto block_85;
    }
    if ((s32) *arg2 != 1) {
        goto block_86;
    }
    M2C_FIELD(temp_r30, u16 *, 0x122) = (u16) (M2C_FIELD(temp_r30, u16 *, 0x122) | 0x40);
    return 1;
block_85:
    return 0;
block_86:
    return 0;
}