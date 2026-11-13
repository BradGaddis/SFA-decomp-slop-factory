#include "types.h"

extern M2C_UNK fn_11_3607C(); /* extern */
extern M2C_UNK fn_11_3B74C();                   /* extern */
extern s32 fn_11_3BD3C();                       /* extern */
extern M2C_UNK fn_11_3C3DC();                /* extern */
extern s32 fn_11_3D610();                               /* extern */
extern M2C_UNK fn_11_420F8();   /* extern */
extern M2C_UNK fn_80011CCC(); /* extern */
__declspec(section ".data") extern M2C_UNK lbl_11_rodata_1070;
__declspec(section ".data") extern const f32 lbl_11_rodata_1080;
__declspec(section ".data") extern const f32 lbl_11_rodata_108C;
__declspec(section ".data") extern f32 lbl_11_rodata_109C;
__declspec(section ".data") extern f32 lbl_11_rodata_10B0;
__declspec(section ".data") extern f32 lbl_11_rodata_10C8;
__declspec(section ".data") extern f32 lbl_11_rodata_10D4;
__declspec(section ".data") extern f32 lbl_11_rodata_10E4;
__declspec(section ".data") extern f32 lbl_11_rodata_10F8;
__declspec(section ".data") extern f32 lbl_11_rodata_10FC;
__declspec(section ".data") extern f32 lbl_11_rodata_1100;
__declspec(section ".data") extern f32 lbl_11_rodata_1104;
__declspec(section ".data") extern f32 lbl_11_rodata_1108;
__declspec(section ".data") extern f32 lbl_11_rodata_110C;
extern M2C_UNK lbl_802B2900;
extern volatile f32 lbl_80385B08;

void fn_11_217F4(u8 const *arg0) {
    u8 sp_frame __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x40))
#define arg_sp10 (*(s16 *)(sp_frame - 0x30))
#define arg_sp14 (*(u16 *)(sp_frame - 0x2C))
#define arg_sp20 (*(s32 *)(sp_frame - 0x20))
#define arg_sp24 (*(s32 *)(sp_frame - 0x1C))
#define arg_sp28 (*(s32 *)(sp_frame - 0x18))
#define arg_sp30 (*(f32 *)(sp_frame - 0x10))
#define arg_sp34 (*(f32 *)(sp_frame - 0xC))
#define arg_sp38 (*(f32 *)(sp_frame - 0x8))
#define arg_sp40 (*(f32 *)(sp_frame + 0x0))
#define arg_sp44 (*(f32 *)(sp_frame + 0x4))
#define arg_sp48 (*(f32 *)(sp_frame + 0x8))
#define arg_sp50 (*(f32 *)(sp_frame + 0x10))
#define arg_sp54 (*(f32 *)(sp_frame + 0x14))
#define arg_sp58 (*(f32 *)(sp_frame + 0x18))
#define arg_sp60 (*(f32 *)(sp_frame + 0x20))
#define arg_sp64 (*(f32 *)(sp_frame + 0x24))
#define arg_sp68 (*(f32 *)(sp_frame + 0x28))
#define arg_sp70 (*(M2C_UNK *)(sp_frame + 0x30))
#define arg_spB0 (*(M2C_UNK *)(sp_frame + 0x70))
#define arg_spB8 (*(M2C_UNK *)(sp_frame + 0x78))
#define arg_spC4 (*(M2C_UNK *)(sp_frame + 0x84))
#define arg_spE4 (*(M2C_UNK *)(sp_frame + 0xA4))
#define arg_spEC (*(M2C_UNK *)(sp_frame + 0xAC))

    f32 *var_r3;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f1_5;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f31;
    f32 var_f1;
    s32 temp_cr0_eq;
    u32 temp_r4;
    u32 temp_r5;
    u32 temp_ret;
    u32 temp_ret_2;
    u32 temp_ret_3;
    u32 temp_ret_4;
    u32 temp_ret_5;
    u32 temp_ret_6;
    u32 temp_ret_7;
    u32 temp_ret_8;
    u32 temp_ret_9;

    f32 __m2c_bw1;
    __typeof__(fn_80066520((u32) &arg_sp40, (u32) &arg_spB0, 0U, 0x20U, temp_f1_4)) __m2c_bw2;
    __typeof__(fn_80067728((u32) var_r3, temp_r4, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */))) __m2c_bw3;
    if (M2C_FIELD(arg0, s16 *, 0xDE) <= 0) {
        goto block_2;
    }
    fn_800FE83C(0, fn_11_3D610(M2C_FIELD(arg0, s32 *, 0x11C)), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */));
block_2:
    fn_8001FDE0(arg0);
    if (!(M2C_FIELD(arg0, u16 *, 0x122) & 0x400)) {
        goto block_5;
    }
    M2C_FIELD(arg0, f32 *, 0x220) = (f32) ((lbl_11_rodata_108C * lbl_80385B08) + M2C_FIELD(arg0, f32 *, 0x220));
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if (M2C_FIELD(arg0, f32 *, 0x220) != lbl_11_rodata_1080) {
        goto block_7;
    }
    M2C_FIELD(arg0, f32 *, 0x220) = (f32) lbl_11_rodata_1080;
    goto block_7;
block_5:
    M2C_FIELD(arg0, f32 *, 0x220) = (f32) -((lbl_11_rodata_10F8 * lbl_80385B08) - M2C_FIELD(arg0, f32 *, 0x220));
    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
    if (M2C_FIELD(arg0, f32 *, 0x220) != lbl_11_rodata_109C) {
        goto block_7;
    }
    M2C_FIELD(arg0, f32 *, 0x220) = (f32) lbl_11_rodata_109C;
block_7:
    fn_11_3C3DC(arg0, arg0 + 0x1E0);
    M2C_FIELD(arg0, f32 *, 0x144) = (f32) (M2C_FIELD(arg0, f32 *, 0x144) - (lbl_80385B08 * (M2C_FIELD(arg0, f32 *, 0x174) * lbl_80385B08)));
    M2C_FIELD(arg0, f32 *, 0x84) = (f32) (M2C_FIELD(arg0, f32 *, 0x84) + M2C_FIELD(arg0, f32 *, 0x144));
    M2C_FIELD(arg0, f32 *, 0x80) = (f32) (M2C_FIELD(arg0, f32 *, 0x80) + M2C_FIELD(arg0, f32 *, 0x140));
    temp_f2 = M2C_FIELD(arg0, f32 *, 0x88);
    M2C_FIELD(arg0, f32 *, 0x88) = (f32) (temp_f2 + M2C_FIELD(arg0, f32 *, 0x148));
    fn_11_420F8(arg0 + 0xD0, &lbl_11_rodata_10C8, lbl_11_rodata_10C8, temp_f2, lbl_80385B08);
    M2C_FIELD(arg0, f32 *, 0x80) = (f32) (M2C_FIELD(arg0, f32 *, 0x80) + M2C_FIELD(arg0, f32 *, 0xD0));
    M2C_FIELD(arg0, f32 *, 0x84) = (f32) (M2C_FIELD(arg0, f32 *, 0x84) + M2C_FIELD(arg0, f32 *, 0xD4));
    temp_f2_2 = M2C_FIELD(arg0, f32 *, 0x88);
    temp_f1 = temp_f2_2 + M2C_FIELD(arg0, f32 *, 0xD8);
    M2C_FIELD(arg0, f32 *, 0x88) = temp_f1;
    M2C_FIELD(arg0, f32 *, 0xD0) = (f32) lbl_11_rodata_109C;
    M2C_FIELD(arg0, f32 *, 0xD4) = (f32) lbl_11_rodata_109C;
    M2C_FIELD(arg0, f32 *, 0xD8) = (f32) lbl_11_rodata_109C;
    fn_80024194((u32) arg0, (u32) &arg_sp60, temp_f1, temp_f2_2, M2C_ERROR(/* Read from unset register $f3 */));
    fn_11_420F8(&arg_sp60, &lbl_11_rodata_10C8, lbl_11_rodata_10C8);
    M2C_FIELD(arg0, f32 *, 0x80) = (f32) (M2C_FIELD(arg0, f32 *, 0x80) + arg_sp60);
    M2C_FIELD(arg0, f32 *, 0x84) = (f32) (M2C_FIELD(arg0, f32 *, 0x84) + arg_sp64);
    M2C_FIELD(arg0, f32 *, 0x88) = (f32) (M2C_FIELD(arg0, f32 *, 0x88) + arg_sp68);
    fn_80067828(M2C_FIELD(arg0, f32 *, 0x80), M2C_FIELD(arg0, f32 *, 0x88), lbl_11_rodata_10B0);
    arg_sp50 = M2C_FIELD(arg0, f32 *, 0x80);
    temp_f1_2 = M2C_FIELD(arg0, f32 *, 0x84);
    arg_sp54 = temp_f1_2;
    arg_sp58 = M2C_FIELD(arg0, f32 *, 0x88);
    arg_sp54 = temp_f1_2 + lbl_11_rodata_10D4;
    __m2c_bw1 = (fn_80065284((u32) &arg_sp50, (u32) &arg_spE4, 0U, 0x20U, M2C_FIELD(arg0, f32 *, 0x12C)));
    temp_cr0_eq = (*( f32 *)(void *)&__m2c_bw1) == lbl_11_rodata_109C;
    M2C_FIELD(arg0, u16 *, 0x122) = (u16) (M2C_FIELD(arg0, u16 *, 0x122) & 0xFFFFFF7F);
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if (!temp_cr0_eq) {
        goto block_9;
    }
    fn_8015E8DC(&arg_sp50, &arg_spEC, M2C_ERROR(/* Read from unset register $r5 */));
    M2C_FIELD(arg0, f32 *, 0x80) = (f32) (M2C_FIELD(arg0, f32 *, 0x80) + arg_sp50);
    M2C_FIELD(arg0, f32 *, 0x84) = (f32) (M2C_FIELD(arg0, f32 *, 0x84) + arg_sp54);
    M2C_FIELD(arg0, f32 *, 0x88) = (f32) (M2C_FIELD(arg0, f32 *, 0x88) + arg_sp58);
    M2C_FIELD(arg0, u16 *, 0x122) = (u16) (M2C_FIELD(arg0, u16 *, 0x122) | 0x80);
block_9:
    arg_sp40 = M2C_FIELD(arg0, f32 *, 0x80);
    temp_f1_3 = M2C_FIELD(arg0, f32 *, 0x84);
    *((s32 *) &arg_sp44) = temp_f1_3;
    temp_f1_4 = M2C_FIELD(arg0, f32 *, 0x88);
    arg_sp48 = temp_f1_4;
    arg_sp44 = temp_f1_3 + lbl_11_rodata_1080;
    __m2c_bw2 = (fn_80066520((u32) &arg_sp40, (u32) &arg_spB0, 0U, 0x20U, temp_f1_4));
    temp_f31 = (*( f32 *)(void *)&__m2c_bw2);
    arg_sp10 = (s16) M2C_FIELD(arg0, s32 *, 0x90);
    arg_sp10 = (s16) M2C_FIELD(arg0, s32 *, 0x94);
    arg_sp14 = (s16) M2C_FIELD(arg0, s32 *, 0x98);
    temp_r4 = (u32) (u64) fn_8008DFAC((s32) M2C_FIELD(arg0, s16 *, 0x120), (s32) &arg_spC4, (s32) &arg_spB8, (s32) &arg_sp10, 0);
    var_r3 = &lbl_11_rodata_10C8;
    temp_f1_5 = M2C_FIELD(arg0, f32 *, 0x84) - temp_f31;
    M2C_FIELD(arg0, u16 *, 0x122) = (u16) (M2C_FIELD(arg0, u16 *, 0x122) & 0xFFFFF7FF);
    if (!(temp_f1_5 < lbl_11_rodata_10C8)) {
        goto block_11;
    }
    var_r3 = &lbl_11_rodata_109C;
    M2C_FIELD(arg0, u16 *, 0x122) = (u16) (M2C_FIELD(arg0, u16 *, 0x122) | 0x800);
    M2C_FIELD(arg0, f32 *, 0x84) = (f32) (M2C_FIELD(arg0, f32 *, 0x84) - (temp_f1_5 - lbl_11_rodata_10C8));
    M2C_FIELD(arg0, f32 *, 0x144) = (f32) lbl_11_rodata_109C;
block_11:
    __m2c_bw3 = (fn_80067728((u32) var_r3, temp_r4, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */)));
    var_f1 = (*( f32 *)(void *)&__m2c_bw3);
    if ((u16) M2C_FIELD(arg0, u16 *, 0x1DC) == 0) {
        goto block_18;
    }
    temp_f2_3 = M2C_FIELD(arg0, f32 *, 0x158);
    var_f1 = lbl_11_rodata_109C;
    if (!(temp_f2_3 > var_f1)) {
        goto block_15;
    }
    M2C_FIELD(arg0, f32 *, 0x158) = (f32) (temp_f2_3 - lbl_80385B08);
    if (!(M2C_FIELD(arg0, f32 *, 0x158) < var_f1)) {
        goto block_18;
    }
    M2C_FIELD(arg0, f32 *, 0x158) = var_f1;
    goto block_18;
block_15:
    if ((u32) M2C_FIELD(arg0, u32 *, 0x104) != 7U) {
        goto block_18;
    }
    arg_sp30 = M2C_FIELD(arg0, f32 *, 0x140);
    arg_sp34 = M2C_FIELD(arg0, f32 *, 0x144);
    arg_sp38 = M2C_FIELD(arg0, f32 *, 0x148);
    fn_8015E8DC(&arg_sp30, &arg_sp30, (s32) &lbl_11_rodata_108C);
    fn_8015E874(arg0 + 0x1B8, arg0 + 0x80, &arg_sp30);
    temp_ret = fn_80025494((u32) (arg0 + 0x1B4), M2C_ERROR(/* Read from unset register $f1 */));
    var_f1 = (*( f32 *)(void *)&(temp_ret));
    if ((temp_ret <= 0) != 0) {
        goto block_18;
    }
    M2C_FIELD(arg0, f32 *, 0x158) = (f32) lbl_11_rodata_1080;
block_18:
    temp_r5 = M2C_FIELD(arg0, u32 *, 0x180);
    if (!temp_r5) {
        goto block_20;
    }
    fn_800940CC(M2C_FIELD(arg0, s32 *, 0x1AC) + 0x38, (u32) (arg0 + 0x184), temp_r5, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */));
    fn_80094654(lbl_11_rodata_1080, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */));
block_20:
    arg_sp20 = M2C_FIELD(&lbl_11_rodata_1070, s32 *, 0);
    arg_sp24 = M2C_FIELD(&lbl_11_rodata_1070, s32 *, 4);
    arg_sp28 = M2C_FIELD(&lbl_11_rodata_1070, s32 *, 8);
    fn_80011CCC(&arg_sp70, M2C_FIELD(arg0, s32 *, 0x1AC) + 0x1E8, M2C_FIELD(&lbl_11_rodata_1070, s32 *, 0), &lbl_11_rodata_1070);
    fn_8015D214((s32) (arg0 + 0x40));
    fn_8015D974(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */));
    fn_8015EA1C(arg0 + 0x230, &arg_sp20, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), M2C_ERROR(/* Read from unset register $r10 */), M2C_ERROR(/* Unable to find stack arg 0x0 in block */), M2C_ERROR(/* Unable to find stack arg 0x4 in block */), M2C_ERROR(/* Unable to find stack arg 0x8 in block */));
    fn_80011CCC(&arg_sp70, M2C_FIELD(arg0, s32 *, 0x1AC) + 0x2A8);
    fn_8015D214((s32) (arg0 + 0x40));
    fn_8015D974(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */));
    fn_8015EA1C(arg0 + 0x23C, &arg_sp20, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), M2C_ERROR(/* Read from unset register $r10 */), M2C_ERROR(/* Unable to find stack arg 0x0 in block */), M2C_ERROR(/* Unable to find stack arg 0x4 in block */), M2C_ERROR(/* Unable to find stack arg 0x8 in block */));
    fn_80011CCC(&arg_sp70, M2C_FIELD(arg0, s32 *, 0x1AC) + 0xF8);
    fn_8015D214((s32) (arg0 + 0x40));
    temp_ret_2 = fn_8015D974(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */));
    temp_ret_3 = fn_8015D484(0x4000U, (u32) (u64) temp_ret_2, M2C_ERROR(/* Read from unset register $r5 */), (*( f32 *)(void *)&(temp_ret_2)), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    fn_8015D2A4(-0x4000U, (u32) (u64) temp_ret_3, M2C_ERROR(/* Read from unset register $r5 */), (*( f32 *)(void *)&(temp_ret_3)), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    fn_8015D840((s32) &lbl_11_rodata_1100, (s32) &lbl_11_rodata_10FC, (s32) &lbl_11_rodata_109C);
    fn_8015D25C(arg0 + 0x260);
    fn_8015D214((s32) (arg0 + 0x40));
    temp_ret_4 = fn_8015D974(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */));
    temp_ret_5 = fn_8015D484(0x4000U, (u32) (u64) temp_ret_4, M2C_ERROR(/* Read from unset register $r5 */), (*( f32 *)(void *)&(temp_ret_4)), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    temp_ret_6 = fn_8015D2A4(-0x4600U, (u32) (u64) temp_ret_5, M2C_ERROR(/* Read from unset register $r5 */), (*( f32 *)(void *)&(temp_ret_5)), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    fn_8015D660(0x900U, (u32) (u64) temp_ret_6, M2C_ERROR(/* Read from unset register $r5 */), (*( f32 *)(void *)&(temp_ret_6)), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    fn_8015D840((s32) &lbl_11_rodata_1104, (s32) &lbl_11_rodata_10FC, (s32) &lbl_11_rodata_10E4);
    fn_8015D25C(arg0 + 0x2A0);
    fn_8015D214((s32) (arg0 + 0x40));
    temp_ret_7 = fn_8015D974(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */));
    temp_ret_8 = fn_8015D484(0x4000U, (u32) (u64) temp_ret_7, M2C_ERROR(/* Read from unset register $r5 */), (*( f32 *)(void *)&(temp_ret_7)), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    /* add `extern f32 fn_8015D2A4(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_ret_9 = fn_8015D2A4(-0x4600U, (u32) (u64) temp_ret_8, M2C_ERROR(/* Read from unset register $r5 */), (*( f32 *)(void *)&(temp_ret_8)), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    fn_8015D660(-0x900U, (u32) (u64) temp_ret_9, M2C_ERROR(/* Read from unset register $r5 */), (*( f32 *)(void *)&(temp_ret_9)), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    fn_8015D840((s32) &lbl_11_rodata_1104, (s32) &lbl_11_rodata_10FC, (s32) &lbl_11_rodata_1108);
    fn_8015D25C(arg0 + 0x2E0);
    if (M2C_FIELD(arg0, s16 *, 0xDE) > 0) {
        goto block_22;
    }
    fn_11_3607C(M2C_FIELD(arg0, s32 *, 0x10), M2C_FIELD(arg0, s16 *, 0xF4), arg0 + 0x80, arg0 + 0x90, 0);
    M2C_FIELD(arg0, u16 *, 6) = (u16) (M2C_FIELD(arg0, u16 *, 6) & 0xFFFE);
    fn_11_3B74C(arg0, M2C_FIELD(arg0, s32 *, 0x11C));
    fn_8003CE84((u32) &lbl_802B2900, (u32) arg0);
    fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
    return;
block_22:
    if (fn_11_3BD3C(arg0, M2C_FIELD(arg0, s32 *, 0x11C)) >= 0) {
        goto block_24;
    }
    fn_11_3B74C(arg0, M2C_FIELD(arg0, s32 *, 0x11C));
    fn_8003CE84((u32) &lbl_802B2900, (u32) arg0);
    fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
    return;
block_24:
    if (!(M2C_FIELD(arg0, f32 *, 0x84) < lbl_11_rodata_110C)) {
        goto block_26;
    }
    fn_11_3B74C(arg0, M2C_FIELD(arg0, s32 *, 0x11C));
    fn_8003CE84((u32) &lbl_802B2900, (u32) arg0);
    fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
block_26:
    return;
}
