#include "types.h"

extern f32 fn_16_55B8();                 /* extern */
__declspec(section ".data") extern f32 lbl_16_rodata_340;
__declspec(section ".data") extern f32 lbl_16_rodata_344;
__declspec(section ".data") extern f32 lbl_16_rodata_348;
__declspec(section ".data") extern f32 lbl_16_rodata_34C;
__declspec(section ".data") extern f32 lbl_16_rodata_350;
__declspec(section ".data") extern f32 lbl_16_rodata_354;
extern f32 lbl_80385B08;

void fn_16_4EF4(u8 *arg0, void *arg1, f32 farg0, f32 farg1) {
    u8 sp_frame[64] __attribute__((aligned(16)));
#define arg_sp0 (*(void* *)(sp_frame - 0x20))
#define arg_sp10 (*(s32 *)(sp_frame - 0x10))
#define arg_sp14 (*(M2C_UNK *)(sp_frame - 0xC))
#define arg_sp20 (*(f32 *)(sp_frame + 0x0))
#define arg_sp24 (*(f32 *)(sp_frame + 0x4))
#define arg_sp28 (*(f32 *)(sp_frame + 0x8))
#define arg_sp2C (*(f32 *)(sp_frame + 0xC))
#define arg_sp30 (*(f32 *)(sp_frame + 0x10))
#define arg_sp34 (*(f32 *)(sp_frame + 0x14))
#define arg_sp40 (*(f32 *)(sp_frame + 0x20))
#define arg_sp44 (*(f32 *)(sp_frame + 0x24))
#define arg_sp48 (*(f32 *)(sp_frame + 0x28))
#define arg_sp50 (*(f32 *)(sp_frame + 0x30))
#define arg_sp54 (*(f32 *)(sp_frame + 0x34))
#define arg_sp58 (*(f32 *)(sp_frame + 0x38))
#define arg_sp60 (*(M2C_UNK *)(sp_frame + 0x40))
#define arg_sp64 (*(s16 *)(sp_frame + 0x44))

    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f31;
    f32 temp_f5;
    f32 temp_f6;
    f32 temp_f7;
    s32 temp_r23;
    s32 var_r28;
    s32 var_r31;
    u16 var_r3;
    u16 var_r4;
    u8 temp_r0;
    u8 *temp_r3;
    u8 *temp_r3_2;
    u8 *var_r29;
    u8 *var_r30;

    f32 __m2c_bw1;
    f32 __m2c_bw2;
    temp_r0 = M2C_FIELD(arg0, u8 *, 0x1E4);
    temp_f5 = M2C_FIELD(arg0, f32 *, 0x1D0) + M2C_FIELD(arg0, f32 *, 0x1D4);
    temp_f7 = M2C_FIELD(arg0, f32 *, 0x1D8);
    temp_f6 = M2C_FIELD(arg0, f32 *, 0x1DC);
    temp_f31 = (lbl_16_rodata_340 + ((temp_f6 + (temp_f7 + temp_f5)) / lbl_16_rodata_344)) * farg1;
    if ((s8) temp_r0 == 1) {
        goto block_12;
    }
    if ((s8) temp_r0 >= 1) {
        goto block_4;
    }
    if ((s8) temp_r0 >= 0) {
        goto block_6;
    }
    goto block_16;
block_4:
    if ((s8) temp_r0 >= 3) {
        goto block_16;
    }
    goto block_14;
block_6:
    temp_f0 = temp_f7 + temp_f6;
    if (temp_f5 > farg0) {
        goto block_8;
    }
    if (!(temp_f0 > farg0)) {
        goto block_16;
    }
block_8:
    if (!(temp_f5 > temp_f0)) {
        goto block_10;
    }
    M2C_FIELD(arg0, u8 *, 0x1E5) = 0U;
    goto block_11;
block_10:
    M2C_FIELD(arg0, u8 *, 0x1E5) = 2U;
block_11:
    temp_r3 = arg0 + (((s8) M2C_FIELD(arg0, u8 *, 0x1E5) * 0x70) + 0x10);
    M2C_FIELD(temp_r3, f32 *, 0x34) = (f32) lbl_16_rodata_348;
    M2C_FIELD(temp_r3, f32 *, 0x40) = (f32) M2C_FIELD(temp_r3, f32 *, 0x20);
    M2C_FIELD(temp_r3, f32 *, 0x44) = (f32) M2C_FIELD(temp_r3, f32 *, 0x24);
    M2C_FIELD(temp_r3, f32 *, 0x48) = (f32) M2C_FIELD(temp_r3, f32 *, 0x28);
    M2C_FIELD((arg0 + (s8) M2C_FIELD(arg0, u8 *, 0x1E5)), s8 *, 0x1E0) = 0;
    M2C_FIELD(arg0, f32 *, 0x1E8) = (f32) (lbl_16_rodata_34C * farg1);
    M2C_FIELD(arg0, u8 *, 0x1E4) = (u8) (M2C_FIELD(arg0, u8 *, 0x1E4) + 1);
    goto block_16;
block_12:
    M2C_FIELD(arg0, f32 *, 0x1E8) = (f32) -((lbl_80385B08 * temp_f31) - M2C_FIELD(arg0, f32 *, 0x1E8));
    M2C_ERROR(/* unknown instruction: cror eq, lt, eq */);
    if (M2C_FIELD(arg0, f32 *, 0x1E8) != lbl_16_rodata_348) {
        goto block_16;
    }
    M2C_FIELD(arg0, u8 *, 0x1E5) = (u8) ((M2C_FIELD(arg0, u8 *, 0x1E5) + 1) & 3);
    temp_r3_2 = arg0 + (((s8) M2C_FIELD(arg0, u8 *, 0x1E5) * 0x70) + 0x10);
    M2C_FIELD(temp_r3_2, f32 *, 0x34) = (f32) lbl_16_rodata_348;
    M2C_FIELD(temp_r3_2, f32 *, 0x40) = (f32) M2C_FIELD(temp_r3_2, f32 *, 0x20);
    M2C_FIELD(temp_r3_2, f32 *, 0x44) = (f32) M2C_FIELD(temp_r3_2, f32 *, 0x24);
    M2C_FIELD(temp_r3_2, f32 *, 0x48) = (f32) M2C_FIELD(temp_r3_2, f32 *, 0x28);
    M2C_FIELD((arg0 + (s8) M2C_FIELD(arg0, u8 *, 0x1E5)), s8 *, 0x1E0) = 0;
    M2C_FIELD(arg0, u8 *, 0x1E4) = (u8) (M2C_FIELD(arg0, u8 *, 0x1E4) + 1);
    goto block_16;
block_14:
    if ((s8) M2C_FIELD((arg0 + (s8) M2C_FIELD(arg0, u8 *, 0x1E5)), u8 *, 0x1E0) == 0) {
        goto block_16;
    }
    M2C_FIELD(arg0, u8 *, 0x1E4) = 0U;
block_16:
    fn_8015D214(M2C_FIELD(arg0, s32 *, 0));
    var_r30 = arg0;
    var_r29 = arg0;
    var_r28 = 0;
    var_r31 = 0;
loop_17:
    fn_8015EA1C(var_r30 + 0x20, M2C_FIELD(arg0, s32 *, 4) + var_r31, M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), M2C_ERROR(/* Read from unset register $r10 */), M2C_ERROR(/* Unable to find stack arg 0x0 in block */), M2C_ERROR(/* Unable to find stack arg 0x4 in block */), M2C_ERROR(/* Unable to find stack arg 0x8 in block */));
    fn_8015EA1C(&arg_sp50, M2C_FIELD(arg0, s32 *, 4) + (var_r31 + 0x10), M2C_ERROR(/* Read from unset register $r5 */), M2C_ERROR(/* Read from unset register $r6 */), M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), M2C_ERROR(/* Read from unset register $r10 */), M2C_ERROR(/* Unable to find stack arg 0x0 in block */), M2C_ERROR(/* Unable to find stack arg 0x4 in block */), M2C_ERROR(/* Unable to find stack arg 0x8 in block */));
    fn_8015E8DC(&arg_sp40, arg1, M2C_ERROR(/* Read from unset register $r5 */));
    temp_r23 = var_r28 + 0x1E0;
    temp_f1 = arg_sp58;
    arg_sp50 += arg_sp40;
    arg_sp54 += arg_sp44;
    arg_sp58 = temp_f1 + arg_sp48;
    if ((s8) *(arg0 + temp_r23) != 0) {
        goto block_20;
    }
    *(arg0 + temp_r23) = (s8) fn_16_55B8(var_r30 + 0x10, &arg_sp50, temp_f31);
    if ((s8) *(arg0 + temp_r23) == 0) {
        goto block_21;
    }
    arg_sp2C = M2C_FIELD(var_r30, f32 *, 0x60);
    arg_sp30 = M2C_FIELD(var_r30, f32 *, 0x64) - lbl_16_rodata_350;
    arg_sp34 = M2C_FIELD(var_r30, f32 *, 0x68);
    fn_800CC16C((u32) &arg_sp2C, M2C_FIELD(var_r30, u32 *, 0x7C), 0U, 1U, M2C_ERROR(/* Read from unset register $r7 */), lbl_16_rodata_354);
    fn_8009145C(0x5EU, (u32) (var_r30 + 0x60), 0U, 0U, M2C_ERROR(/* Read from unset register $r7 */), M2C_ERROR(/* Read from unset register $r8 */), M2C_ERROR(/* Read from unset register $r9 */), lbl_16_rodata_340, lbl_16_rodata_348);
    goto block_21;
block_20:
    arg_sp20 = M2C_FIELD(var_r30, f32 *, 0x30);
    arg_sp24 = M2C_FIELD(var_r30, f32 *, 0x34);
    arg_sp28 = M2C_FIELD(var_r30, f32 *, 0x38);
    __m2c_bw1 = (fn_80066520((u32) &arg_sp20, (u32) &arg_sp60, M2C_FIELD(var_r30, u32 *, 0x10), 1U, temp_f1));
    arg_sp24 = lbl_16_rodata_350 + (*( f32 *)(void *)&__m2c_bw1);
    M2C_FIELD(var_r30, f32 *, 0x34) = fn_800317AC(0x2F8, (s32) &lbl_16_rodata_348, (s32) &lbl_16_rodata_350, M2C_ERROR(/* Read from unset register $r6 */));
    M2C_FIELD(var_r30, u32 *, 0x7C) = (u32) arg_sp64;
block_21:
    fn_8015E8A8(&arg_sp14, var_r30 + 0x30, var_r30 + 0x20);
    __m2c_bw2 = (fn_8015ECE4(M2C_ERROR(/* Read from unset register $f1 */), M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */)));
    temp_f1_2 = (*( f32 *)(void *)&__m2c_bw2);
    fn_800319F0((u32) &arg_sp10, (u32) (var_r30 + 0x74), (u32) &arg_sp14, temp_f1_2, M2C_ERROR(/* Read from unset register $f2 */), M2C_ERROR(/* Read from unset register $f3 */), M2C_ERROR(/* Read from unset register $f4 */));
    fn_80031490((u32) (var_r30 + 0x6C), (u32) (var_r30 + 0x70), M2C_FIELD(var_r30, f32 *, 0x3C), M2C_FIELD(var_r30, f32 *, 0x40), temp_f1_2);
    M2C_FIELD(var_r30, s32 *, 0x6C) = (s32) (u16) (arg_sp10 - M2C_FIELD(var_r30, s32 *, 0x6C));
    M2C_FIELD(var_r30, s32 *, 0x70) = (s32) -M2C_FIELD(var_r30, s32 *, 0x70);
    fn_8015E8A8(&arg_sp50, &arg_sp50, var_r30 + 0x20);
    /* add `extern f32 fn_80031F94(s32);` at file scope if retail shows a bare `bl` with no conversion */
    var_r4 = fn_80031F94(arg_sp50, arg_sp58) - M2C_FIELD(var_r30, s32 *, 0x74);
    if ((s32) var_r4 < 0x8000) {
        goto block_23;
    }
    var_r4 = 0x10000 - var_r4;
block_23:
    var_r3 = M2C_FIELD(var_r30, s32 *, 0x70) - 0x4000;
    if ((s32) var_r3 < 0x8000) {
        goto block_25;
    }
    var_r3 = 0x10000 - var_r3;
block_25:
    var_r28 += 1;
    var_r31 += 0x30;
    var_r30 += 0x70;
    M2C_FIELD(var_r29, f32 *, 0x1D0) = (f32) (var_r4 + var_r3);
    var_r29 += 4;
    if (var_r28 < 4) {
        goto loop_17;
    }
    return;
}