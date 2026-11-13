#include "types.h"

extern u64 memset();              /* extern */
__declspec(section ".data") extern f32 lbl_11_rodata_16D0;
__declspec(section ".data") extern f32 lbl_11_rodata_16D4;
__declspec(section ".data") extern f64 lbl_11_rodata_16E8;
__declspec(section ".data") extern f32 lbl_11_rodata_16F4;
__declspec(section ".data") extern f32 lbl_11_rodata_16F8;
__declspec(section ".data") extern f32 lbl_11_rodata_16FC;
__declspec(section ".data") extern f32 lbl_11_rodata_170C;
__declspec(section ".data") extern f32 lbl_11_rodata_1710;
extern M2C_UNK lbl_802B2900;
extern s32 lbl_80385AF4;
extern f32 lbl_80385B08;

void fn_11_42CB0(u8 *arg0) {
    u8 sp_frame[112] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(M2C_UNK *)(sp_frame - 0x10))
#define arg_sp18 (*(s16 *)(sp_frame - 0x8))
#define arg_sp1C (*(u16 *)(sp_frame - 0x4))
#define arg_sp20 (*(f32 *)(sp_frame + 0x0))
#define arg_sp24 (*(f32 *)(sp_frame + 0x4))
#define arg_sp28 (*(f32 *)(sp_frame + 0x8))
#define arg_sp30 (*(void* *)(sp_frame + 0x10))
#define arg_sp34 (*(f32 *)(sp_frame + 0x14))
#define arg_sp38 (*(f32 *)(sp_frame + 0x18))
#define arg_sp3C (*(f32 *)(sp_frame + 0x1C))
#define arg_sp40 (*(f32 *)(sp_frame + 0x20))
#define arg_sp50 (*(u8 *)(sp_frame + 0x30))
#define arg_sp54 (*(s32 *)(sp_frame + 0x34))
#define arg_sp58 (*(u16 *)(sp_frame + 0x38))
#define arg_sp5C (*(M2C_UNK *)(sp_frame + 0x3C))
#define arg_sp64 (*(M2C_UNK *)(sp_frame + 0x44))
#define arg_sp70 (*(M2C_UNK *)(sp_frame + 0x50))
#define arg_sp90 (*(s32 *)(sp_frame + 0x70))
#define arg_sp94 (*(s32 *)(sp_frame + 0x74))

    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f1_5;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f31;
    f32 temp_f3;
    f32 temp_f4;
    f32 var_f1;
    s16 temp_r3_5;
    u16 temp_r29;
    u32 temp_r31;
    u32 temp_r3;
    u32 temp_r3_3;
    u32 temp_r4;
    u32 temp_ret;
    u32 temp_ret_2;
    u8 *temp_r3_2;
    u8 *temp_r3_4;

    f32 __m2c_bw1;
    f32 __m2c_bw2;
    f32 __m2c_bw3;
    f32 __m2c_bw4;
    temp_ret = fn_8001DB04(0U);
    temp_r3 = temp_ret;
    if (temp_r3 == 0) {
        goto block_15;
    }
    temp_f2 = M2C_FIELD(arg0, f32 *, 0x130);
    if (!(temp_f2 > lbl_11_rodata_16D0)) {
        goto block_4;
    }
    M2C_FIELD(arg0, f32 *, 0x130) = (f32) (temp_f2 - lbl_80385B08);
    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
    if (M2C_FIELD(arg0, f32 *, 0x130) != lbl_11_rodata_16D0) {
        goto block_15;
    }
    M2C_FIELD(arg0, f32 *, 0x130) = (f32) lbl_11_rodata_16D0;
    M2C_FIELD(arg0, u16 *, 6) = (u16) (M2C_FIELD(arg0, u16 *, 6) | 2);
    fn_800D12C0((s32) arg0, (s32) M2C_FIELD(arg0, u16 *, 0x108), (s32) (arg0 + 0x40), 0, 1);
    fn_80026310((u32) arg0, 5U, (u32) (arg0 + 0x80), (u32) M2C_FIELD(arg0, u16 *, 0x108), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */));
    return;
block_4:
    temp_r31 = fn_8001F194((u32) M2C_FIELD(arg0, u16 *, 0x108), (u32) (u64) temp_ret);
    fn_8015E8A8(&arg_sp20, temp_r3 + 0x80, arg0 + 0x80);
    __m2c_bw1 = (fn_8015ECE4(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */)));
    var_f1 = (*( f32 *)(void *)&__m2c_bw1);
    if (!(var_f1 < lbl_11_rodata_16FC)) {
        goto block_6;
    }
    var_f1 = lbl_11_rodata_16FC;
    goto block_8;
block_6:
    if (!(var_f1 > lbl_11_rodata_170C)) {
        goto block_8;
    }
    var_f1 = lbl_11_rodata_170C;
block_8:
    arg_sp20 = M2C_FIELD(temp_r3, f32 *, 0x80);
    temp_f31 = (M2C_FIELD(temp_r31, f32 *, 8) * lbl_80385B08) / var_f1;
    temp_f2_2 = M2C_FIELD(temp_r3, f32 *, 0x84);
    arg_sp24 = temp_f2_2;
    arg_sp28 = M2C_FIELD(temp_r3, f32 *, 0x88);
    arg_sp24 = temp_f2_2 + lbl_11_rodata_16F4;
    fn_8015E8A8(&arg_sp20, &arg_sp20, arg0 + 0x80);
    temp_f1 = M2C_FIELD(arg0, f32 *, 0x110);
    temp_r3_2 = arg0 + 0x110;
    M2C_FIELD(arg0, f32 *, 0x110) = (f32) ((temp_f31 * (arg_sp20 - temp_f1)) + temp_f1);
    temp_f1_2 = M2C_FIELD(arg0, f32 *, 0x114);
    M2C_FIELD(arg0, f32 *, 0x114) = (f32) ((temp_f31 * (arg_sp24 - temp_f1_2)) + temp_f1_2);
    temp_f1_3 = M2C_FIELD(arg0, f32 *, 0x118);
    M2C_FIELD(arg0, f32 *, 0x118) = (f32) ((temp_f31 * (arg_sp28 - temp_f1_3)) + temp_f1_3);
    fn_8015E904(temp_r3_2, temp_r3_2);
    temp_f4 = (f32) M2C_FIELD(temp_r31, s16 *, 0);
    temp_f3 = temp_f4 / lbl_11_rodata_1710;
    __m2c_bw2 = (fn_80061F84((u32) (arg0 + 0x80), (u32) (arg0 + 0x110), (u32) &arg_sp5C, (u32) arg0, 0x30U, lbl_11_rodata_16FC, (temp_f3 * lbl_80385B08) + lbl_11_rodata_16F4, temp_f3, temp_f4, M2C_ERROR(/* Read from unset register $f5 */)));
    temp_f1_4 = (*( f32 *)(void *)&__m2c_bw2);
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if (temp_f1_4 != lbl_11_rodata_16D0) {
        goto block_10;
    }
    temp_r29 = M2C_FIELD(arg0, u16 *, 0x108);
    temp_r4 = (u32) memset(&arg_sp30, 0, 0x2C);
    arg_sp58 = temp_r29;
    temp_r3_3 = fn_8001F194((u32) temp_r29, temp_r4);
    arg_sp30 = arg0;
    arg_sp54 = 0x670;
    arg_sp50 = 1;
    arg_sp34 = M2C_FIELD(arg0, f32 *, 0x80);
    arg_sp38 = M2C_FIELD(arg0, f32 *, 0x84);
    arg_sp3C = M2C_FIELD(arg0, f32 *, 0x88);
    arg_sp58 = 4;
    temp_f2_3 = (f32) M2C_FIELD(temp_r3_3, s16 *, 6);
    arg_sp40 = temp_f2_3 / lbl_11_rodata_16D4;
    fn_800CDEF4(0U, (u32) temp_r29, 0x1EU, (u32) (arg0 + 0x80), 0U, 1U, lbl_11_rodata_16F8, temp_f2_3, (f32) lbl_11_rodata_16E8, M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
    __m2c_bw3 = (fn_8009145C(0x81U, (u32) (arg0 + 0x80), 0U, 0U, M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), lbl_11_rodata_16FC, lbl_11_rodata_16D0));
    fn_80025264((u32) &arg_sp30, (*( f32 *)(void *)&__m2c_bw3));
    fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
    return;
block_10:
    fn_800319F0((u32) (arg0 + 0x90), (u32) (arg0 + 0x94), (u32) (arg0 + 0x110), temp_f1_4, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */));
    M2C_FIELD(arg0, s32 *, 0x98) = (s32) (M2C_FIELD(arg0, s32 *, 0x98) + (0x20000 / (s32) lbl_80385AF4));
    fn_8015E8DC(&arg_sp20, arg0 + 0x110, (s32) &lbl_80385B08);
    temp_r3_4 = arg0 + 0x80;
    fn_8015E874(temp_r3_4, temp_r3_4, &arg_sp20);
    fn_80066520((u32) (arg0 + 0x80), (u32) &arg_sp5C, 0U, 0x20U, M2C_ERROR(/* Read from unset register $f1 */));
    arg_sp18 = (s16) M2C_FIELD(arg0, s32 *, 0x90);
    arg_sp18 = (s16) M2C_FIELD(arg0, s32 *, 0x94);
    arg_sp1C = (s16) M2C_FIELD(arg0, s32 *, 0x98);
    __m2c_bw4 = (fn_8008DFAC(0x2CE, (s32) &arg_sp70, (s32) &arg_sp64, (s32) &arg_sp18, 0));
    temp_f1_5 = (*( f32 *)(void *)&__m2c_bw4);
    M2C_FIELD(arg0, f32 *, 0xE4) = (f32) M2C_FIELD(arg0, f32 *, 0x80);
    M2C_FIELD(arg0, f32 *, 0xE8) = (f32) M2C_FIELD(arg0, f32 *, 0x84);
    M2C_FIELD(arg0, f32 *, 0xEC) = (f32) M2C_FIELD(arg0, f32 *, 0x88);
    /* add `extern f32 fn_80025264(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_ret_2 = fn_80025264((u32) (arg0 + 0xE0), temp_f1_5);
    if (temp_ret_2 == 0) {
        goto block_12;
    }
    fn_8001F194((u32) M2C_FIELD(arg0, u16 *, 0x108), (u32) (u64) temp_ret_2);
    fn_8009145C(0x81U, (u32) (arg0 + 0x80), 0U, 0U, M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), lbl_11_rodata_16FC, lbl_11_rodata_16D0);
    fn_800CDEF4(0U, (u32) M2C_FIELD(arg0, u16 *, 0x108), 0x1EU, (u32) (arg0 + 0x80), 0U, 1U, lbl_11_rodata_16F8, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */));
    fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
    return;
block_12:
    arg_sp90 = 0x43300000;
    M2C_FIELD(arg0, f32 *, 0x12C) = (f32) (M2C_FIELD(arg0, f32 *, 0x12C) + lbl_80385B08);
    temp_r3_5 = M2C_FIELD(temp_r31, s16 *, 2);
    arg_sp94 = temp_r3_5 ^ 0x80000000;
    M2C_ERROR(/* unknown instruction: cror eq, gt, eq */);
    if (M2C_FIELD(arg0, f32 *, 0x12C) == ((f32) temp_r3_5 / ((f32) M2C_FIELD(temp_r31, s16 *, 0) / lbl_11_rodata_1710))) {
        goto block_14;
    }
    if ((s32) M2C_FIELD(arg0, s32 *, 0x134) > 0) {
        goto block_15;
    }
block_14:
    fn_800D335C((u32) &arg_sp10, 0U, 0U, 0x22FU, (u32) (arg0 + 0x80), 0U, 0U, 1U, lbl_11_rodata_16FC);
    fn_8009145C(0x38U, (u32) (arg0 + 0x80), 0U, 0U, M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), lbl_11_rodata_16FC, lbl_11_rodata_16D0);
    fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
block_15:
    return;
}