#include "types.h"

extern f32 lbl_80385B08;
extern const f32 lbl_803871EC;
extern const f32 lbl_803871F8;
extern const f32 lbl_80387200;
extern const f32 lbl_8038726C;
extern const f32 lbl_80387270;
extern const f32 lbl_80387274;
extern const f32 lbl_80387278;

u32 fn_8002D2D0(u32 arg0, u32 arg1, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4) {
    f32 __m2c_bw1;
    f32 __attribute__((aligned(16))) __m2c_bw2;
    f32 __attribute__((aligned(16))) __m2c_bw3;
    u8 sp_frame[32] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(f32 *)(sp_frame - 0x10))
#define arg_sp14 (*(f32 *)(sp_frame - 0xC))
#define arg_sp18 (*(f32 *)(sp_frame - 0x8))
#define arg_sp20 (*(f32 *)(sp_frame + 0x0))
#define arg_sp24 (*(f32 *)(sp_frame + 0x4))
#define arg_sp28 (*(f32 *)(sp_frame + 0x8))
#define arg_sp30 (*(f32 *)(sp_frame + 0x10))
#define arg_sp34 (*(f32 *)(sp_frame + 0x14))
#define arg_sp38 (*(f32 *)(sp_frame + 0x18))

    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f1_3;
    f32 temp_f1_4;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f2_4;
    f32 temp_f31;
    f32 temp_f3;
    f32 temp_f3_2;
    f32 temp_f3_3;
    f32 temp_f3_4;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f5;
    f32 temp_f6;
    f32 var_f1;
    f32 var_f3;
    s32 temp_r31;

    temp_f2 = M2C_FIELD(arg1, f32 *, 0);
    temp_f1 = M2C_FIELD(arg1, f32 *, 8);
    arg_sp30 = temp_f2;
    arg_sp34 = lbl_803871EC;
    temp_f4 = lbl_803871EC * lbl_80387200;
    arg_sp38 = temp_f1;
    temp_f5 = temp_f2 * lbl_80387200;
    temp_f3 = temp_f1 * lbl_80387200;
    arg_sp14 = lbl_803871EC;
    temp_f0 = lbl_8038726C * (M2C_FIELD(arg0, f32 *, 0x2B4) * lbl_80385B08);
    arg_sp10 = temp_f0;
    temp_f6 = M2C_FIELD(arg0, f32 *, 0x2B0);
    arg_sp18 = temp_f6;
    arg_sp30 = temp_f5;
    arg_sp34 = temp_f4;
    arg_sp38 = temp_f3;
    arg_sp10 = temp_f0 - temp_f5;
    arg_sp14 = lbl_803871EC - temp_f4;
    arg_sp18 = temp_f6 - temp_f3;
    fn_8015D214(arg0 + 0x40);
    fn_8015EAE8(&arg_sp10, &arg_sp10);
    __m2c_bw1 = (fn_8015ECE4());
    temp_f1_2 = (*( f32 *)(void *)&__m2c_bw1);
    if (!(temp_f1_2 >= lbl_80387200)) {
        goto block_2;
    }
    temp_f3_2 = lbl_80387200 / temp_f1_2;
    arg_sp10 *= temp_f3_2;
    arg_sp14 *= temp_f3_2;
    arg_sp18 *= temp_f3_2;
block_2:
    temp_f2_2 = M2C_FIELD(arg1, f32 *, 0);
    M2C_FIELD(arg0, f32 *, 0x20C) = (f32) (M2C_FIELD(arg0, f32 *, 0x20C) + arg_sp10);
    M2C_FIELD(arg0, f32 *, 0x210) = (f32) (M2C_FIELD(arg0, f32 *, 0x210) + arg_sp14);
    temp_f4_2 = M2C_FIELD(arg0, f32 *, 0x214);
    temp_f3_3 = temp_f4_2 + arg_sp18;
    M2C_FIELD(arg0, f32 *, 0x214) = temp_f3_3;
    arg_sp30 = temp_f2_2;
    arg_sp34 = lbl_803871EC;
    arg_sp38 = M2C_FIELD(arg1, f32 *, 8);
    __m2c_bw2 = (fn_8015ECE4(lbl_803871EC, temp_f2_2, temp_f3_3, temp_f4_2));
    var_f1 = (*( f32 *)(void *)&__m2c_bw2);
    if (!(var_f1 > lbl_803871F8)) {
        goto block_14;
    }
    temp_r31 = fn_80031F94(arg_sp30, arg_sp38) - M2C_FIELD(arg0, s32 *, 0x2E0);
    /* add `extern f32 fn_8015F068(s32);` at file scope if retail shows a bare `bl` with no conversion */
    temp_f31 = fn_8015F068(temp_r31);
    fn_8015D1C4();
    if (temp_r31 > 0x4000) {
        goto block_6;
    }
    if (temp_r31 < -0x4000) {
        goto block_6;
    }
    fn_8015D484(0x4000U);
    goto block_7;
block_6:
    fn_8015D484(-0x4000U);
block_7:
    fn_8015EAE8(&arg_sp20, &arg_sp30);
    var_f3 = lbl_80387270 * -temp_f31;
    if (!(var_f3 < lbl_80387274)) {
        goto block_9;
    }
    var_f3 = lbl_80387274;
    goto block_11;
block_9:
    if (!(var_f3 > lbl_80387278)) {
        goto block_11;
    }
    var_f3 = lbl_80387278;
block_11:
    temp_f2_3 = arg_sp20 * var_f3;
    temp_f1_3 = arg_sp24 * var_f3;
    arg_sp20 = temp_f2_3;
    arg_sp24 = temp_f1_3;
    arg_sp28 *= var_f3;
    __m2c_bw3 = (fn_8015ECE4(temp_f1_3, temp_f2_3, var_f3));
    temp_f1_4 = (*( f32 *)(void *)&__m2c_bw3);
    if (!(temp_f1_4 > lbl_80387278)) {
        goto block_13;
    }
    temp_f3_4 = lbl_80387278 / temp_f1_4;
    arg_sp20 *= temp_f3_4;
    arg_sp24 *= temp_f3_4;
    arg_sp28 *= temp_f3_4;
block_13:
    fn_8015D214(arg0 + 0x40);
    fn_8015EAE8(&arg_sp30, &arg_sp20);
    temp_f2_4 = arg_sp30 * lbl_80385B08;
    arg_sp30 = temp_f2_4;
    arg_sp34 *= lbl_80385B08;
    arg_sp38 *= lbl_80385B08;
    M2C_FIELD(arg0, f32 *, 0x20C) = (f32) (M2C_FIELD(arg0, f32 *, 0x20C) + temp_f2_4);
    M2C_FIELD(arg0, f32 *, 0x210) = (f32) (M2C_FIELD(arg0, f32 *, 0x210) + arg_sp34);
    var_f1 = M2C_FIELD(arg0, f32 *, 0x214);
    M2C_FIELD(arg0, f32 *, 0x214) = (f32) (var_f1 + arg_sp38);
block_14:
    return (*( u32 *)(void *)&(var_f1));
}
