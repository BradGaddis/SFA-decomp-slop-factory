#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_12_data_920;
__declspec(section ".data") extern M2C_UNK lbl_12_data_930;
__declspec(section ".data") extern f32 lbl_12_rodata_A78;
__declspec(section ".data") extern const f32 lbl_12_rodata_A80;
__declspec(section ".data") extern const f32 lbl_12_rodata_A98;
extern M2C_UNK lbl_802B2900;
extern f32 lbl_80385B08;

void fn_12_197A0(u8 *arg0) {
    u8 sp_frame[76] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x30))
#define arg_sp10 (*(s32 *)(sp_frame - 0x20))
#define arg_sp14 (*(s32 *)(sp_frame - 0x1C))
#define arg_sp18 (*(s32 *)(sp_frame - 0x18))
#define arg_sp20 (*(f32 *)(sp_frame - 0x10))
#define arg_sp24 (*(f32 *)(sp_frame - 0xC))
#define arg_sp28 (*(f32 *)(sp_frame - 0x8))
#define arg_sp30 (*(s32 *)(sp_frame + 0x0))
#define arg_sp34 (*(s32 *)(sp_frame + 0x4))
#define arg_sp38 (*(s32 *)(sp_frame + 0x8))
#define arg_sp40 (*(M2C_UNK *)(sp_frame + 0x10))
#define arg_sp50 (*(f32 *)(sp_frame + 0x20))
#define arg_sp54 (*(f32 *)(sp_frame + 0x24))
#define arg_sp58 (*(f32 *)(sp_frame + 0x28))
#define arg_sp60 (*(M2C_UNK *)(sp_frame + 0x30))
#define arg_sp70 (*(f32 *)(sp_frame + 0x40))
#define arg_sp74 (*(f32 *)(sp_frame + 0x44))
#define arg_sp78 (*(f32 *)(sp_frame + 0x48))
#define arg_sp80 (*(f32 *)(sp_frame + 0x50))
#define arg_sp84 (*(f32 *)(sp_frame + 0x54))
#define arg_sp88 (*(f32 *)(sp_frame + 0x58))

    f32 temp_f1;
    f32 temp_f31;
    f32 var_f1;
    s32 temp_r3;
    s32 temp_r4;
    s32 var_r0;
    s32 var_r0_2;
    s32 var_r0_3;
    s32 var_r0_4;

    __typeof__(fn_8015ECE4(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */))) __m2c_bw1;
    __typeof__(fn_800CF3D0((u32) arg0, 0x31U, 0U, (u32) &arg_sp20, 1U, lbl_12_rodata_A80)) __m2c_bw2;
    if ((u32) *M2C_FIELD(arg0, u32 **, 0x10) == (u32) M2C_FIELD(arg0, u32 *, 0x15C)) {
        goto block_2;
    }
    fn_8003CFD0((u32) &lbl_802B2900, (u32) arg0);
    return;
block_2:
    fn_801243BC(arg0 + 0x1F8);
    fn_8015D214(M2C_FIELD(arg0, s32 *, 0x150));
    fn_8015EA1C(&arg_sp70, &lbl_12_data_930, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), M2C_ERROR(/* Read from unset register $r10 */), M2C_ERROR(/* Unable to find stack arg 0x0 in block */), M2C_ERROR(/* Unable to find stack arg 0x4 in block */), M2C_ERROR(/* Unable to find stack arg 0x8 in block */));
    fn_8001DA20(0U, (u32) &arg_sp80);
    fn_80106CA8(&arg_sp50);
    arg_sp80 += arg_sp50;
    arg_sp84 += arg_sp54;
    arg_sp88 += arg_sp58;
    fn_8015E904(&arg_sp50, &arg_sp50);
    fn_8015E8A8(&arg_sp60, &arg_sp80, &arg_sp70);
  temp_f31 = (*( f32 *)(void *)&__m2c_bw1);
     __m2c_bw1 = (fn_8015ECE4(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */)));
    fn_8015E904(&arg_sp60, &arg_sp60);
    fn_8015D214(M2C_FIELD(arg0, s32 *, 0x150));
    fn_8015E050(M2C_ERROR(/* Read from unset register $r3 */), M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */), M2C_ERROR(/* Read from unset register $f8 */));
    fn_8015EAE8(&arg_sp60, &arg_sp60);
    fn_80123F20((s32) &arg_sp30, (s32) &arg_sp60);
    arg_sp34 = 0;
    var_r0 = -0x100;
    arg_sp38 = 0;
    temp_r4 = arg_sp30 - M2C_FIELD(arg0, s32 *, 0x1A0);
    if (temp_r4 < -0x100) {
        goto block_4;
    }
    var_r0 = temp_r4;
block_4:
    if (var_r0 <= 0x100) {
        goto block_6;
    }
    var_r0_2 = 0x100;
    goto block_8;
block_6:
    var_r0_2 = -0x100;
    if (temp_r4 < -0x100) {
        goto block_8;
    }
    var_r0_2 = temp_r4;
block_8:
    var_r0_3 = -0x7FFF;
    M2C_FIELD(arg0, s32 *, 0x90) = (s32) (M2C_FIELD(arg0, s32 *, 0x90) + var_r0_2);
    temp_r3 = M2C_FIELD(arg0, s32 *, 0x90);
    if (temp_r3 < -0x7FFF) {
        goto block_10;
    }
    var_r0_3 = temp_r3;
block_10:
    if (var_r0_3 <= 0) {
        goto block_12;
    }
    var_r0_4 = 0;
    goto block_14;
block_12:
    var_r0_4 = -0x7FFF;
    if (temp_r3 < -0x7FFF) {
        goto block_14;
    }
    var_r0_4 = temp_r3;
block_14:
    M2C_FIELD(arg0, s32 *, 0x90) = var_r0_4;
    M2C_FIELD(arg0, f32 *, 0x80) = arg_sp70;
    M2C_FIELD(arg0, f32 *, 0x84) = arg_sp74;
    M2C_FIELD(arg0, f32 *, 0x88) = arg_sp78;
    M2C_FIELD(arg0, s32 *, 0x1A0) = (s32) M2C_FIELD(arg0, s32 *, 0x90);
    M2C_FIELD(arg0, s32 *, 0x1A4) = (s32) M2C_FIELD(arg0, s32 *, 0x94);
    M2C_FIELD(arg0, s32 *, 0x1A8) = (s32) M2C_FIELD(arg0, s32 *, 0x98);
    fn_8015D1C4();
    fn_8015D840((s32) &lbl_12_data_930, M2C_ERROR(/* Read from unset register $r4 */), M2C_ERROR(/* Read from unset register $r5 */));
    arg_sp10 = M2C_FIELD(arg0, s32 *, 0x90);
    arg_sp14 = M2C_FIELD(arg0, s32 *, 0x94);
    arg_sp18 = M2C_FIELD(arg0, s32 *, 0x98);
    fn_800FB880(&arg_sp10);
    fn_8015D25C(arg0 + 0x40);
    fn_8015D214(M2C_FIELD(arg0, s32 *, 0x150));
    fn_8015D974(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */));
    fn_8015D25C(arg0 + 0x40);
    temp_f1 = M2C_FIELD(arg0, f32 *, 0x11C);
    if (!(temp_f1 > lbl_12_rodata_A78)) {
        goto block_16;
    }
    M2C_FIELD(arg0, f32 *, 0x11C) = (f32) (temp_f1 - lbl_80385B08);
block_16:
    fn_8015D214((s32) (arg0 + 0x40));
    fn_8015EAE8(&arg_sp40, &lbl_12_data_920);
    fn_8015E904(&arg_sp40, &arg_sp40);
    /* add `extern f32 fn_8015ECBC(s32);` at file scope if retail shows a bare `bl` with no conversion */
    var_f1 = fn_8015ECBC(&arg_sp40, &arg_sp50);
    if (!(var_f1 < lbl_12_rodata_A78)) {
        goto block_20;
    }
    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
    if (temp_f31 >= lbl_12_rodata_A98) {
        goto block_20;
    }
    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
    if (M2C_FIELD(arg0, f32 *, 0x11C) != lbl_12_rodata_A78) {
        goto block_20;
    }
    fn_8015D214((s32) (arg0 + 0x40));
    fn_8015EAE8(&arg_sp20, &lbl_12_data_920);
    arg_sp20 += arg_sp70;
    arg_sp24 += arg_sp74;
    arg_sp28 += arg_sp78;
    M2C_FIELD(arg0, f32 *, 0x11C) = fn_80028700((s32) arg0, (s32) &arg_sp20, (s32) &arg_sp40, 0x31);
    __m2c_bw2 = (fn_800CF3D0((u32) arg0, 0x31U, 0U, (u32) &arg_sp20, 1U, lbl_12_rodata_A80));
    var_f1 = (*( f32 *)(void *)&__m2c_bw2);
block_20:
    fn_8008C92C((u32) (arg0 + 0x80), (u32) (arg0 + 0x1D0), (u32) (arg0 + 0x1E8), (u32) (arg0 + 0x1C0), 0U, 6U, 0U, var_f1, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */), M2C_ERROR(/* Read from unset register $f5 */), M2C_ERROR(/* Read from unset register $f6 */), M2C_ERROR(/* Read from unset register $f7 */));
    fn_8001DA20(0U, (u32) (arg0 + 0x1B0));
    return;
}
